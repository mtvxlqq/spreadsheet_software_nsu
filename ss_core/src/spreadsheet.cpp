#include "core/spreadsheet.hpp"

#include <algorithm>
#include <set>
#include <utility>

#include "core/cell.hpp"
#include "core/cell_observer.hpp"
#include "core/formula_printer.hpp"
#include "core/recalculator.hpp"
#include "core/ref_collector.hpp"
#include "sheet_eval_context.hpp"

namespace ss::core {

Spreadsheet::Spreadsheet(const FunctionProvider& functions,
                         const ValueParserRegistry& value_parsers)
    : input_parser_(functions, value_parsers) {}

void Spreadsheet::set_input(CellAddress address, std::string_view raw) {
    // Сначала проверяем ввод: ошибка в формуле не должна менять ячейку.
    PreparedCell prepared = prepare(address, raw);
    if (!prepared.cell) {
        clear(address);
        return;
    }
    store(std::move(prepared));
    recalculate({address});
}

Spreadsheet::PreparedCell Spreadsheet::prepare(CellAddress address, std::string_view raw) const {
    address.check_valid();
    PreparedCell prepared{.address = address, .cell = input_parser_.parse(raw), .dependencies = {}};
    if (prepared.cell && prepared.cell->formula) {
        prepared.dependencies = RefCollector::collect(*prepared.cell->formula);
    }
    return prepared;
}

void Spreadsheet::store(PreparedCell prepared) {
    if (!prepared.cell) {
        graph_.remove_cell(prepared.address);
        sheet_.remove(prepared.address);
        return;
    }
    graph_.set_dependencies(prepared.address, std::move(prepared.dependencies));
    try {
        sheet_.set(prepared.address, std::move(*prepared.cell));
    } catch (...) {
        // Не удалось добавить новую ячейку — убираем и её зависимости.
        graph_.remove_cell(prepared.address);
        throw;
    }
}

void Spreadsheet::set_style(CellAddress address, CellStyle style) {
    address.check_valid();
    styles_.set(address, std::move(style));
}

void Spreadsheet::set_column_width(int col, int width) {
    widths_.set(col, width);
}

void Spreadsheet::for_each_style(
    const std::function<void(CellAddress, const CellStyle&)>& fn) const {
    styles_.for_each(fn);
}

const CellStyle& Spreadsheet::style(CellAddress address) const {
    return styles_.get(address);
}

const ColumnWidths& Spreadsheet::column_widths() const {
    return widths_;
}

CellContent Spreadsheet::content(CellAddress address) const {
    return {.raw = raw(address), .style = style(address)};
}

void Spreadsheet::apply(const DocumentEdit& edit) {
    // Проверяем все ячейки до начала правки, чтобы не остановиться на полпути.
    std::vector<PreparedCell> prepared;
    prepared.reserve(edit.cells.size());
    for (const CellChange& change : edit.cells) {
        prepared.push_back(prepare(change.address, change.after.raw));
    }

    std::vector<CellAddress> changed;
    changed.reserve(edit.cells.size());
    std::optional<ColumnWidths> widths = edit.widths_after;
    if (widths) {
        std::swap(widths_, *widths);
    }
    std::size_t done = 0;
    try {
        for (; done < prepared.size(); ++done) {
            const CellChange& change = edit.cells[done];
            styles_.set(change.address, change.after.style);
            store(std::move(prepared[done]));
            changed.push_back(change.address);
        }
        recalculate(changed);
    } catch (...) {
        if (widths) {
            std::swap(widths_, *widths);
        }
        // Возвращаем и текущую ячейку: её оформление могло уже измениться.
        roll_back(edit, std::min(done + 1, edit.cells.size()));
        throw;
    }
}

// При нехватке памяти откат тоже может не завершиться.
// В таком случае часть правок останется в документе.
void Spreadsheet::roll_back(const DocumentEdit& edit, std::size_t count) noexcept {
    try {
        std::vector<CellAddress> restored;
        for (std::size_t i = count; i-- > 0;) {
            const CellChange& change = edit.cells[i];
            store(prepare(change.address, change.before.raw));
            styles_.set(change.address, change.before.style);
            restored.push_back(change.address);
        }
        SheetEvalContext context(sheet_);
        Recalculator::run(graph_.plan(restored), sheet_, context);
    } catch (...) {
    }
}

void Spreadsheet::clear(CellAddress address) {
    if (sheet_.get(address) == nullptr) {
        return;
    }
    graph_.remove_cell(address);
    sheet_.remove(address);
    recalculate({address});
}

ValuePtr Spreadsheet::value(CellAddress address) const {
    const Cell* cell = sheet_.get(address);
    return cell == nullptr ? empty_value() : cell->value;
}

std::string Spreadsheet::raw(CellAddress address) const {
    const Cell* cell = sheet_.get(address);
    return cell == nullptr ? "" : cell->raw;
}

std::string Spreadsheet::formula_text(CellAddress address) const {
    const Cell* cell = sheet_.get(address);
    if (cell == nullptr || !cell->formula) {
        return "";
    }
    return FormulaPrinter::print(*cell->formula);
}

std::optional<Range> Spreadsheet::used_range() const {
    return sheet_.used_range();
}

void Spreadsheet::for_each_cell(const std::function<void(CellAddress)>& fn) const {
    sheet_.for_each([&fn](CellAddress address, const Cell&  ) { fn(address); });
}

// Берём формулы из листа: у формулы вроде =1+2 нет записей в графе зависимостей.
void Spreadsheet::recalculate_all() {
    std::vector<CellAddress> formulas;
    sheet_.for_each([&formulas](CellAddress address, const Cell& cell) {
        if (cell.formula) {
            formulas.push_back(address);
        }
    });
    recalculate(formulas);
}

void Spreadsheet::subscribe(CellObserver* observer) {
    if (observer != nullptr && std::ranges::find(observers_, observer) == observers_.end()) {
        observers_.push_back(observer);
    }
}

void Spreadsheet::unsubscribe(CellObserver* observer) {
    std::erase(observers_, observer);
}

void Spreadsheet::recalculate(const std::vector<CellAddress>& changed) {
    SheetEvalContext context(sheet_);
    notify(Recalculator::run(graph_.plan(changed), sheet_, context));
}

void Spreadsheet::notify(const std::vector<CellAddress>& cells) {
    if (cells.empty()) {
        return;
    }
    // Обработчик может отписать себя или соседа. Обходим копию и проверяем подписку.
    const std::vector<CellObserver*> snapshot = observers_;
    for (CellObserver* observer : snapshot) {
        if (std::ranges::find(observers_, observer) != observers_.end()) {
            observer->on_cells_changed(cells);
        }
    }
}

}

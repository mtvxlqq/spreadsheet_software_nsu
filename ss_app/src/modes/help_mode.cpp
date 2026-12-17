#include "app/modes/help_mode.hpp"

#include <memory>

#include "app/action_registry.hpp"
#include "app/keymap.hpp"
#include "app/modes/normal_mode.hpp"
#include "app/session.hpp"

namespace ss::app {

std::string_view HelpMode::name() const {
    return "help";
}

void HelpMode::handle_key(Session& session, std::string_view key) const {
    const int page = session.viewport().visible_rows();
    if (key == "down") {
        session.set_help_scroll(session.help_scroll() + 1);
    } else if (key == "up") {
        session.set_help_scroll(session.help_scroll() - 1);
    } else if (key == "pagedown") {
        session.set_help_scroll(session.help_scroll() + page);
    } else if (key == "pageup") {
        session.set_help_scroll(session.help_scroll() - page);
    } else {
        session.set_mode(std::make_unique<NormalMode>());
    }
}

std::vector<std::string> HelpMode::lines(const ActionRegistry& actions, const Keymap& keymap) {
    std::vector<std::string> result{
        "КОМАНДЫ: нажмите : в таблице, введите команду и нажмите Enter.",
        "Esc отменяет ввод команды. :help, F1 или ? открывают справку.",
        "",
        "ФАЙЛЫ",
        ":w table.sst       сохранить таблицу, формулы и оформление",
        ":w                 сохранить в текущий файл (также Ctrl+S)",
        ":w copy.sst        сохранить под другим именем",
        ":e table.sst       открыть таблицу",
        ":export table.csv  экспортировать значения в CSV",
        ":import table.csv  загрузить CSV в новую таблицу",
        "CSV хранит значения без формул и оформления.",
        "Экспорт не заменяет сохранение документа через :w.",
        "Перед открытием или импортом сохраните текущую таблицу:",
        "она будет заменена без предупреждения.",
        "Пути считаются от папки запуска. Можно указать полный путь.",
        "Пробелы в пути пока не поддерживаются.",
        "",
        "ВЫХОД",
        ":q                 выйти, если нет несохранённых изменений",
        ":q!                выйти без сохранения",
        "",
        "ПРАВКИ",
        ":undo / :redo      отменить / повторить правку",
        ":copy / :paste     копировать / вставить ячейку или диапазон",
        ":clear-cell        очистить ячейку или выделенный диапазон",
        "F3 начинает выделение, стрелки расширяют его, Esc снимает.",
        ":ir 2 / :dr 2      вставить выше / удалить две строки",
        ":ic 2 / :dc 2      вставить левее / удалить два столбца",
        "",
        "ОФОРМЛЕНИЕ",
        ":format fixed 2    два знака после десятичной точки",
        ":format percent 1  проценты с одним знаком после точки",
        ":format general    обычный формат чисел",
        ":align left        выравнивание: left, right, center или auto",
        ":width 15          ширина столбца",
        "",
        "ВСЕ ДЕЙСТВИЯ И КЛАВИШИ",
        "Любое имя ниже можно ввести после : как команду.",
    };
    for (const std::string& name : actions.names()) {
        std::string line = name;
        const std::vector<std::string> keys = keymap.keys_for(name);
        if (!keys.empty()) {
            line += " [";
            for (std::size_t i = 0; i < keys.size(); ++i) {
                line += (i == 0 ? "" : ", ") + keys[i];
            }
            line += "]";
        }
        line += ": ";
        line += actions.create(name)->description();
        result.push_back(std::move(line));
    }
    return result;
}

}

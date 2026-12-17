#include "core/dependency_graph.hpp"

#include <utility>

namespace ss::core {

namespace {

using Edges = std::map<CellAddress, std::set<CellAddress>>;

const std::set<CellAddress>& edges_of(const Edges& edges, CellAddress cell) {
    static const std::set<CellAddress> none;
    const auto it = edges.find(cell);
    return it == edges.end() ? none : it->second;
}

void erase_edge(Edges& edges, CellAddress from, CellAddress to) noexcept {
    const auto it = edges.find(from);
    if (it == edges.end()) {
        return;
    }
    it->second.erase(to);
    if (it->second.empty()) {
        edges.erase(it);
    }
}

}

void DependencyGraph::set_dependencies(CellAddress cell, std::set<CellAddress> dependencies) {
    if (dependencies.empty()) {
        remove_cell(cell);
        return;
    }
    const std::set<CellAddress>& old_dependencies = edges_of(dependencies_, cell);

    // Запоминаем новые связи, чтобы убрать их, если не хватит памяти.
    std::vector<CellAddress> added;
    std::set<CellAddress>* current = nullptr;
    try {
        added.reserve(dependencies.size());
        for (const CellAddress dependency : dependencies) {
            if (!old_dependencies.contains(dependency)) {
                dependents_[dependency].insert(cell);
                added.push_back(dependency);
            }
        }
        current = &dependencies_[cell];
    } catch (...) {
        for (const CellAddress dependency : added) {
            erase_edge(dependents_, dependency, cell);
        }
        throw;
    }

    current->swap(dependencies);
    // После swap здесь остались прежние зависимости; лишние связи нужно удалить.
    for (const CellAddress old_dependency : dependencies) {
        if (!current->contains(old_dependency)) {
            erase_edge(dependents_, old_dependency, cell);
        }
    }
}

void DependencyGraph::remove_cell(CellAddress cell) noexcept {
    const auto it = dependencies_.find(cell);
    if (it == dependencies_.end()) {
        return;
    }
    for (const CellAddress dependency : it->second) {
        erase_edge(dependents_, dependency, cell);
    }
    dependencies_.erase(it);
}

std::set<CellAddress> DependencyGraph::collect_affected(
    const std::vector<CellAddress>& changed) const {
    std::set<CellAddress> affected(changed.begin(), changed.end());
    // Обходим без рекурсии: длинная цепочка формул не должна переполнить стек.
    std::vector<CellAddress> to_visit(changed.begin(), changed.end());
    while (!to_visit.empty()) {
        const CellAddress cell = to_visit.back();
        to_visit.pop_back();
        for (const CellAddress dependent : edges_of(dependents_, cell)) {
            if (affected.insert(dependent).second) {
                to_visit.push_back(dependent);
            }
        }
    }
    return affected;
}

RecalcPlan DependencyGraph::plan(const std::vector<CellAddress>& changed) const {
    const std::set<CellAddress> affected = collect_affected(changed);

    std::map<CellAddress, int> waiting;
    for (const CellAddress cell : affected) {
        int count = 0;
        for (const CellAddress dependency : edges_of(dependencies_, cell)) {
            if (affected.contains(dependency)) {
                ++count;
            }
        }
        waiting[cell] = count;
    }

    // Упорядоченное множество даёт одинаковый порядок пересчёта при каждом запуске.
    std::set<CellAddress> ready;
    for (const auto& [cell, count] : waiting) {
        if (count == 0) {
            ready.insert(cell);
        }
    }

    RecalcPlan result;
    while (!ready.empty()) {
        const CellAddress cell = *ready.begin();
        ready.erase(ready.begin());
        result.order.push_back(cell);
        for (const CellAddress dependent : edges_of(dependents_, cell)) {
            if (--waiting[dependent] == 0) {
                ready.insert(dependent);
            }
        }
    }

    // Оставшиеся ячейки входят в цикл или зависят от него.
    for (const auto& [cell, count] : waiting) {
        if (count > 0) {
            result.cyclic.insert(cell);
        }
    }
    return result;
}

std::set<CellAddress> DependencyGraph::dependencies_of(CellAddress cell) const {
    return edges_of(dependencies_, cell);
}

std::set<CellAddress> DependencyGraph::dependents_of(CellAddress cell) const {
    return edges_of(dependents_, cell);
}

}

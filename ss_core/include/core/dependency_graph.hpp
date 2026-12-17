#pragma once

#include <map>
#include <set>
#include <vector>

#include "core/address.hpp"

namespace ss::core {

struct RecalcPlan {
    std::vector<CellAddress> order;
    std::set<CellAddress> cyclic;
};

class DependencyGraph {
public:
    void set_dependencies(CellAddress cell, std::set<CellAddress> dependencies);

    void remove_cell(CellAddress cell) noexcept;

    RecalcPlan plan(const std::vector<CellAddress>& changed) const;

    std::set<CellAddress> dependencies_of(CellAddress cell) const;
    std::set<CellAddress> dependents_of(CellAddress cell) const;

private:
    std::set<CellAddress> collect_affected(const std::vector<CellAddress>& changed) const;

    std::map<CellAddress, std::set<CellAddress>> dependencies_;
    std::map<CellAddress, std::set<CellAddress>> dependents_;
};

}

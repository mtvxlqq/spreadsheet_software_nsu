#pragma once

#include "core/document_edit.hpp"
#include "core/ref_mapping.hpp"

namespace ss::core {

class FunctionProvider;
class Spreadsheet;

DocumentEdit plan_structure_edit(const Spreadsheet& document, const FunctionProvider& functions,
                                 StructureEdit edit);

}

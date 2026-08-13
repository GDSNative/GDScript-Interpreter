#pragma once

#include <memory>
#include "runtime/Environment.h"

namespace gds {

// Populates a global environment with GDScript's built-in functions and
// mathematical constants (PI, TAU, INF, NAN).
void registerBuiltins(std::shared_ptr<Environment> global);

} // namespace gds

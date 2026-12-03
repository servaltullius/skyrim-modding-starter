#pragma once

// SKSE.h pulls in windows.h (through xbyak). NOMINMAX and the #undefs below keep its macros from breaking
// std::min, std::max and CommonLibSSE-NG functions of the same name.
#define NOMINMAX

#include "SKSE/Impl/PCH.h"

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

#undef GetFileAttributes
#undef GetObject
#undef LoadIcon
#undef LoadImage

using namespace std::literals::string_view_literals;

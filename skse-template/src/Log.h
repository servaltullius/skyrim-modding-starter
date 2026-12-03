#pragma once

#include <string_view>

// Opens <pluginName>.log next to skse64.log. Safe to call before SKSE::Init.
void InitializeLogging(std::string_view pluginName);

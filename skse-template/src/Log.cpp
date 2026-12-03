// Opens the plugin's log file. You should not need to change this file.
//
// It is separate from main.cpp because the Windows headers define macros such as GetObject, which break
// CommonLibSSE-NG functions of the same name.

#include "Log.h"

#include <spdlog/sinks/ostream_sink.h>
#include <spdlog/spdlog.h>

#include <Windows.h>
#include <ShlObj.h>

#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <memory>
#include <string>
#include <system_error>

namespace
{
    // The logger writes here for as long as the game runs.
    std::ofstream g_logFile;

    // The folder skse64.log is in. Not SKSE::log::log_directory(): that one reads the Address Library, which
    // closes the game on 1.7, and since game 1.6.1130 it returns My Games\Skyrim.INI\SKSE.
    [[nodiscard]] std::filesystem::path LogDirectory()
    {
        std::filesystem::path directory;
        wchar_t* documents = nullptr;
        if (SUCCEEDED(::SHGetKnownFolderPath(FOLDERID_Documents, KF_FLAG_DEFAULT, nullptr, &documents))) {
            // Only the Steam game loads steam_api64.dll.
            const bool steam = ::GetModuleHandleW(L"steam_api64.dll") != nullptr;
            directory = documents;
            directory /= L"My Games";
            directory /= steam ? L"Skyrim Special Edition" : L"Skyrim Special Edition GOG";
            directory /= L"SKSE";
        }
        ::CoTaskMemFree(documents);
        return directory;
    }
}

void InitializeLogging(std::string_view pluginName)
{
    try {
        const auto directory = LogDirectory();
        if (directory.empty()) {
            return;
        }
        std::error_code error;
        std::filesystem::create_directories(directory, error);

        // Keep this a path. Turning it into a std::string fails when the Documents path has characters the
        // Windows language setting lacks (a Korean account name on an English Windows).
        const auto logPath = directory / std::format("{}.log", pluginName);
        g_logFile.open(logPath, std::ios::binary | std::ios::trunc);
        if (!g_logFile) {
            return;
        }

        auto sink = std::make_shared<spdlog::sinks::ostream_sink_mt>(g_logFile);
        spdlog::set_default_logger(std::make_shared<spdlog::logger>(std::string(pluginName), std::move(sink)));
        spdlog::set_level(spdlog::level::info);
        spdlog::flush_on(spdlog::level::info);
    } catch (const std::exception&) {
        // No log file. The plugin still runs; there is nowhere to report this.
    }
}

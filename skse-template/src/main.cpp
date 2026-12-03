// Starter SKSE plugin.
//
// What it does, so you can tell it is loaded:
//   - writes <PluginName>.log next to skse64.log, in Documents\My Games\Skyrim Special Edition\SKSE
//     (GOG: Skyrim Special Edition GOG\SKSE)
//   - shows "<PluginName> <version> loaded" in the top-left corner when you start a new game or load a save,
//     once the loading screen has closed (a notification shown while it is still up is gone before you see it)
//
// Replace OnDataLoaded / OnGameStarted with your own code. Keep the logging: it is the first thing to read
// when something does not work.

#include <spdlog/sinks/ostream_sink.h>

#include <atomic>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <memory>
#include <string>
#include <string_view>
#include <system_error>

namespace
{
    // Set when a game starts or a save finishes loading; cleared when the notification is requested.
    std::atomic_bool g_notifyAfterLoading{ false };
    bool             g_watcherRegistered{ false };

    [[nodiscard]] std::string PluginTitle()
    {
        const auto* plugin = SKSE::PluginDeclaration::GetSingleton();
        return std::format("{} {}", plugin->GetName(), plugin->GetVersion().string("."sv));
    }

    // The logger writes here for as long as the game runs.
    std::ofstream g_logFile;

    void InitializeLogging()
    {
        try {
            const auto directory = SKSE::log::log_directory();
            if (!directory) {
                return;
            }
            std::error_code error;
            std::filesystem::create_directories(*directory, error);

            // Keep this a path. Turning it into a std::string fails when the Documents path has characters the
            // Windows language setting lacks (a Korean account name on an English Windows).
            const std::string name(SKSE::PluginDeclaration::GetSingleton()->GetName());
            const auto logPath = *directory / std::format("{}.log", name);
            g_logFile.open(logPath, std::ios::binary | std::ios::trunc);
            if (!g_logFile) {
                return;
            }

            auto sink = std::make_shared<spdlog::sinks::ostream_sink_mt>(g_logFile);
            spdlog::set_default_logger(std::make_shared<spdlog::logger>(name, std::move(sink)));
            spdlog::set_level(spdlog::level::info);
            spdlog::flush_on(spdlog::level::info);
        } catch (const std::exception&) {
            // No log file. The plugin still runs; there is nowhere to report this.
        }
    }

    void RequestLoadedNotification()
    {
        RE::SendHUDMessage::ShowHUDMessage(std::format("{} loaded", PluginTitle()).c_str());
        SKSE::log::info("Notification requested");
    }

    // Shows the pending notification when the loading screen closes.
    class LoadingMenuWatcher final : public RE::BSTEventSink<RE::MenuOpenCloseEvent>
    {
    public:
        [[nodiscard]] static LoadingMenuWatcher* GetSingleton()
        {
            static LoadingMenuWatcher singleton;
            return &singleton;
        }

        RE::BSEventNotifyControl ProcessEvent(
            const RE::MenuOpenCloseEvent* a_event,
            RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override
        {
            if (a_event && !a_event->opening &&
                std::string_view(a_event->menuName) == RE::LoadingMenu::MENU_NAME &&
                g_notifyAfterLoading.exchange(false)) {
                RequestLoadedNotification();
            }
            return RE::BSEventNotifyControl::kContinue;
        }

    private:
        LoadingMenuWatcher() = default;
    };

    // Registers the loading-screen watcher once the UI exists. Safe to call more than once.
    bool EnsureLoadingMenuWatcher()
    {
        if (g_watcherRegistered) {
            return true;
        }
        auto* ui = RE::UI::GetSingleton();
        if (!ui) {
            return false;
        }
        ui->AddEventSink<RE::MenuOpenCloseEvent>(LoadingMenuWatcher::GetSingleton());
        g_watcherRegistered = true;
        return true;
    }

    // All game data (every plugin's records) is loaded. No save is loaded yet.
    void OnDataLoaded()
    {
        SKSE::log::info("Game data loaded");
        if (!EnsureLoadingMenuWatcher()) {
            SKSE::log::warn("UI is not available yet; will try again when a game starts");
        }
    }

    // A new game was created (SKSE sends this before that game loads, so its loading screen is still to
    // come) or a save finished loading (its loading screen may still be up). Either way the notification
    // waits for the loading screen to close; if it is already closed after a save load, it shows now.
    // Do not touch the player or the world in the new-game case here: the game has not loaded yet.
    void OnGameStarted(bool a_newGame)
    {
        if (!EnsureLoadingMenuWatcher()) {
            g_notifyAfterLoading = false;
            SKSE::log::warn("UI is not available; no notification");
            return;
        }

        auto* ui = RE::UI::GetSingleton();
        if (a_newGame || (ui && ui->IsMenuOpen(RE::LoadingMenu::MENU_NAME))) {
            g_notifyAfterLoading = true;
            SKSE::log::info("{}; notification waits for the loading screen to close",
                a_newGame ? "New game" : "Game loaded");
        } else {
            g_notifyAfterLoading = false;
            SKSE::log::info("Game loaded");
            RequestLoadedNotification();
        }
    }

    void OnSKSEMessage(SKSE::MessagingInterface::Message* message)
    {
        if (!message) {
            return;
        }

        switch (message->type) {
        case SKSE::MessagingInterface::kDataLoaded:
            OnDataLoaded();
            break;
        case SKSE::MessagingInterface::kNewGame:
            OnGameStarted(true);
            break;
        case SKSE::MessagingInterface::kPostLoadGame:
            // For this message SKSE passes the load result itself in `data`: non-null means the save loaded.
            if (message->data) {
                OnGameStarted(false);
            } else {
                g_notifyAfterLoading = false;
                SKSE::log::warn("Loading the save failed; no notification");
            }
            break;
        default:
            break;
        }
    }
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse)
{
    InitializeLogging();
    SKSE::log::info("{} starting", PluginTitle());

    // Check the game version before anything can read the Address Library.
    if (const auto runtime = skse->RuntimeVersion(); runtime < REL::Version(1, 5, 97) || runtime >= REL::Version(1, 8)) {
        SKSE::log::warn("Game version {} is not supported (only 1.5.97, 1.6 and 1.7 are); the plugin will do nothing",
            runtime.string("."sv));
        return true;
    }
    SKSE::Init(skse, { .log = false });

    auto* messaging = SKSE::GetMessagingInterface();
    if (!messaging || !messaging->RegisterListener(OnSKSEMessage)) {
        SKSE::log::error("Could not register for SKSE messages; the plugin will do nothing");
        return false;
    }

    return true;
}

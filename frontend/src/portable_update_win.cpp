#include "portable_update_win.hpp"
#include "windows_command_line.hpp"
#include "yt_resolver.hpp"

#include <SDL.h>
#include <nlohmann/json.hpp>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace freenamp::frontend {
namespace {

constexpr auto last_update_file = L".freenamp-last-update.json";

HANDLE launch_updater(const std::filesystem::path& install, const std::wstring& action,
                       const std::filesystem::path& status, const std::wstring& release_tag, DWORD parent = 0) {
    const auto script = install / L"freenamp-update.ps1";
    if (!std::filesystem::is_regular_file(script)) {
        throw std::runtime_error("Copie o pacote Windows completo para habilitar as atualizacoes.");
    }

    wchar_t system_dir[MAX_PATH]{};
    const auto length = GetSystemDirectoryW(system_dir, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) throw std::runtime_error("PowerShell do Windows nao encontrado.");
    const auto powershell = std::filesystem::path(system_dir) / L"WindowsPowerShell/v1.0/powershell.exe";
    std::vector<std::wstring> options{
        powershell.wstring(), L"-NoProfile", L"-NonInteractive", L"-ExecutionPolicy", L"Bypass",
        L"-File", script.wstring(), L"-Action", action, L"-InstallDir", install.wstring(),
        L"-StatusFile", status.wstring(), L"-RunningVersion", L"" FREENAMP_VERSION
    };
    if (!release_tag.empty()) {
        options.emplace_back(L"-ReleaseTag");
        options.push_back(release_tag);
    }
    std::wstring command;
    for (const auto& option : options) {
        if (!command.empty()) command += L' ';
        command += quote_windows_argument(option);
    }
    if (parent) command += L" -ParentPid " + std::to_wstring(parent);

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(powershell.c_str(), command.data(), nullptr, nullptr, FALSE,
                       CREATE_NO_WINDOW, nullptr, install.c_str(), &startup, &process)) {
        throw std::runtime_error("Nao foi possivel iniciar o atualizador PowerShell.");
    }
    CloseHandle(process.hThread);
    return process.hProcess;
}

} // namespace

PortableUpdate::Result PortableUpdate::read_result(const std::filesystem::path& file) {
    try {
        std::ifstream input(file, std::ios::binary);
        auto data = nlohmann::json::parse(input);
        auto status = [](const nlohmann::json& value) -> Status {
            return {value.value("state", "error"), value.value("message", ""), value.value("version", "")};
        };
        Result result{status(data)};
        if (result.state == "checked") {
            result.app = status(data.at("app"));
            result.extractor = status(data.at("extractor"));
        }
        return result;
    } catch (...) {
        return {"error", "O atualizador terminou sem informar o resultado.", {}};
    }
}

PortableUpdate::Result PortableUpdate::run(const std::filesystem::path& install, const std::wstring& action,
                                           const std::atomic<bool>* cancelled, const std::wstring& release_tag) {
    wchar_t temp[MAX_PATH]{}, result_file[MAX_PATH]{};
    const auto length = GetTempPathW(MAX_PATH, temp);
    if (length == 0 || length >= MAX_PATH || !GetTempFileNameW(temp, L"frn", 0, result_file)) {
        return {"error", "Nao foi possivel criar o arquivo de status da atualizacao.", {}};
    }
    const std::filesystem::path status(result_file);
    Result result;
    try {
        HANDLE process = launch_updater(install, action, status, release_tag);
        DWORD wait;
        for (;;) {
            wait = WaitForSingleObject(process, 100);
            if (wait != WAIT_TIMEOUT) break;
            try {
                std::ifstream input(status, std::ios::binary);
                auto state = nlohmann::json::parse(input);
                if (state.value("state", "") == "progress") {
                    m_progress.store(std::clamp(state.value("progress", 0), m_progress.load(), 99));
                }
            } catch (...) {}
            if (cancelled && cancelled->load()) {
                TerminateProcess(process, 1);
                WaitForSingleObject(process, 2000);
                break;
            }
        }
        DWORD code = 1;
        GetExitCodeProcess(process, &code);
        CloseHandle(process);
        result = read_result(status);
        if ((wait != WAIT_OBJECT_0 || code != 0) && result.state != "error") {
            result = {"error", "O processo do atualizador falhou.", {}};
        }
    } catch (const std::exception& error) {
        result = {"error", error.what(), {}};
    }
    std::error_code ignored;
    std::filesystem::remove(status, ignored);
    return result;
}

void PortableUpdate::show_message(SDL_Window* window, const std::string& message, bool error) {
    SDL_ShowSimpleMessageBox(error ? SDL_MESSAGEBOX_ERROR : SDL_MESSAGEBOX_INFORMATION,
                             "Atualizacoes do Freenamp", message.c_str(), window);
}

void PortableUpdate::open_menu() {
    if (m_pending.valid()) return;
    m_progress.store(0);
    m_progress_message = "Verificando atualizacoes...";
    m_pending = std::async(std::launch::async, [this] {
        return run(m_install_dir, L"CheckUpdates", &m_cancelled);
    });
}

void PortableUpdate::confirm_update(SDL_Window* window, backend::YtResolver& resolver, const Result& result) {
    const auto& app = result.app;
    const bool update_app = app.state == "available" || app.state == "ready";
    const bool update_extractor = result.extractor.state == "available";
    if (!update_app && !update_extractor) {
        if (app.state == "error") show_message(window, app.message, true);
        else if (result.extractor.state == "error") show_message(window, result.extractor.message, true);
        else show_message(window, "Freenamp já está atualizado.");
        return;
    }

    const std::string version = update_app ? app.version : FREENAMP_VERSION;
    const std::string description = "Quer atualizar para a versão " + version + "?";
    const SDL_MessageBoxButtonData buttons[]{
        {0, 1, "Sim"},
        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT | SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, "Não"},
    };
    const SDL_MessageBoxData dialog{
        SDL_MESSAGEBOX_INFORMATION | SDL_MESSAGEBOX_BUTTONS_LEFT_TO_RIGHT,
        window, "Atualizações", description.c_str(), 2, buttons, nullptr
    };
    int clicked = 0;
    if (SDL_ShowMessageBox(&dialog, &clicked) != 0 || clicked != 1) return;

    m_progress.store(0);
    m_progress_message = "Atualizando Freenamp...";
    SDL_SetWindowTitle(window, "Freenamp - Atualizando...");
    m_pending = std::async(std::launch::async, [this, app, update_extractor, &resolver] {
        Result application{app};
        if (app.state == "available") {
            const auto tag = L"v" + std::wstring(app.version.begin(), app.version.end());
            application = run(m_install_dir, L"StageApp", &m_cancelled, tag);
            if (application.state == "error") return application;
        }
        if (update_extractor && !m_cancelled.load()) {
            auto extractor = run(m_install_dir, L"StageExtractor", &m_cancelled);
            if (extractor.state == "ready") {
                m_progress.store(90);
                resolver.run_while_idle([&] {
                    if (m_cancelled.load()) extractor = {"error", "Atualizacao cancelada.", {}};
                    else extractor = run(m_install_dir, L"ApplyExtractor");
                });
            }
            if (application.state != "ready") return extractor;
            application.extractor = extractor;
        }
        return application;
    });
}

bool PortableUpdate::update(SDL_Window* window, backend::YtResolver& resolver) {
    if (!m_pending.valid() ||
        m_pending.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return false;
    try {
        auto result = m_pending.get();
        SDL_SetWindowTitle(window, "Freenamp");
        if (result.state == "checked") {
            confirm_update(window, resolver, result);
        } else if (result.state == "ready") {
            if (result.extractor.state == "error") {
                show_message(window, "O Freenamp será atualizado. O resolvedor do YouTube poderá ser atualizado em outra tentativa.\n"
                                     + result.extractor.message, true);
            }
            const auto tag = L"v" + std::wstring(result.version.begin(), result.version.end());
            HANDLE process = launch_updater(m_install_dir, L"ApplyApp", m_install_dir / last_update_file,
                                            tag, GetCurrentProcessId());
            CloseHandle(process);
            return true;
        } else if (result.state == "error") {
            show_message(window, result.message, true);
        }
    } catch (const std::exception& error) {
        SDL_SetWindowTitle(window, "Freenamp");
        show_message(window, error.what(), true);
    }
    return false;
}

void PortableUpdate::restore_result(SDL_Window* window) {
    const auto file = m_install_dir / last_update_file;
    std::error_code ignored;
    if (!std::filesystem::is_regular_file(file, ignored)) return;
    const auto result = read_result(file);
    if (result.state != "success" && result.state != "error") return;
    std::filesystem::remove(file, ignored);
    if (result.state == "success" && result.version != FREENAMP_VERSION) {
        show_message(window, "O atualizador esperava a versao " + result.version +
                             ", mas o Freenamp iniciou na versao " FREENAMP_VERSION ".", true);
    } else if (result.state == "error") {
        show_message(window, result.message, true);
    }
}

} // namespace freenamp::frontend

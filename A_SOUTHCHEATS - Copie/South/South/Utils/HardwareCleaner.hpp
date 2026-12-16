#pragma once
#include <Windows.h>
#include <string>
#include <vector>
#include <filesystem>
#include <thread>
#include <functional>
#include <iostream>

#include "../branding.h"
#include "../UI/LoaderNotification.hpp"

namespace fs = std::filesystem;

class HardwareCleaner {
public:
    static int CleanDirectory(const fs::path& dirPath, bool recursive = true) {
        int count = 0;
        try {
            if (!fs::exists(dirPath)) return 0;
            for (const auto& entry : fs::directory_iterator(dirPath)) {
                try {
                    if (fs::is_directory(entry.status()) && recursive) {
                        count += CleanDirectory(entry.path(), true);
                        fs::remove(entry.path());
                        count++;
                    } else if (fs::is_regular_file(entry.status())) {
                        if (fs::remove(entry.path())) {
                            count++;
                        }
                    }
                } catch (...) {
                    // Ignore les fichiers verrouilles en cours d'utilisation
                }
            }
        } catch (...) {}
        return count;
    }

    static void FlushNetworkCache() {
        // 1. Vide le cache du resolveur DNS
        HMODULE hDns = LoadLibraryA("dnsapi.dll");
        if (hDns) {
            typedef BOOL(WINAPI* PDnsFlushResolverCache)();
            PDnsFlushResolverCache pfnFlush = (PDnsFlushResolverCache)GetProcAddress(hDns, "DnsFlushResolverCache");
            if (pfnFlush) {
                pfnFlush();
            }
            FreeLibrary(hDns);
        }

        // 2. Lance ipconfig /flushdns et arp -d en fenetre masquee
        STARTUPINFOA si = { sizeof(si) };
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        PROCESS_INFORMATION pi = { 0 };

        char cmd1[] = "cmd.exe /c ipconfig /flushdns";
        if (CreateProcessA(NULL, cmd1, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
            WaitForSingleObject(pi.hProcess, 2000);
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        }

        char cmd2[] = "cmd.exe /c arp -d *";
        if (CreateProcessA(NULL, cmd2, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
            WaitForSingleObject(pi.hProcess, 1500);
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        }
    }

    static bool ExecuteClean(int& outFilesCleaned) {
        int files = 0;

        // Phase 1 : purge reseau
        FlushNetworkCache();

        // Phase 2 : temp Windows et dumps de crash
        char tempPath[MAX_PATH] = { 0 };
        if (GetTempPathA(MAX_PATH, tempPath)) {
            files += CleanDirectory(fs::path(tempPath), false);
        }

        char* localAppData = nullptr;
        size_t len = 0;
        if (_dupenv_s(&localAppData, &len, "LOCALAPPDATA") == 0 && localAppData) {
            fs::path localPath(localAppData);
            free(localAppData);

            // Dumps WER
            fs::path crashDumps = localPath / "CrashDumps";
            files += CleanDirectory(crashDumps, true);

            // Caches FiveM / CFX
            fs::path fivemPath = localPath / "FiveM" / "FiveM.app";
            if (fs::exists(fivemPath)) {
                files += CleanDirectory(fivemPath / "data" / "cache", true);
                files += CleanDirectory(fivemPath / "data" / "server-cache", true);
                files += CleanDirectory(fivemPath / "data" / "server-cache-priv", true);
                files += CleanDirectory(fivemPath / "data" / "nui-storage", true);
                files += CleanDirectory(fivemPath / "crashes", true);
                files += CleanDirectory(fivemPath / "logs", true);
            }
        }

        char* appData = nullptr;
        if (_dupenv_s(&appData, &len, "APPDATA") == 0 && appData) {
            fs::path ropPath(appData);
            free(appData);

            fs::path cfxPath = ropPath / "CitizenFX";
            if (fs::exists(cfxPath)) {
                files += CleanDirectory(cfxPath, false);
            }
        }

        outFilesCleaned = files;
        return true;
    }

    static void ExecuteAsync(std::function<void(bool success, int filesRemoved)> onComplete = nullptr) {
        std::thread([onComplete]() {
            LoaderNotification::Show(ARD_TITLE_CLEANER, ARD_TXT_CLEAN_RUN, 2.5f);
            std::this_thread::sleep_for(std::chrono::milliseconds(1200));

            int cleaned = 0;
            bool ok = ExecuteClean(cleaned);

            std::this_thread::sleep_for(std::chrono::milliseconds(800));
            if (onComplete) {
                onComplete(ok, cleaned);
            }
        }).detach();
    }
};
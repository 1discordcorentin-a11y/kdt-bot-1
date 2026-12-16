#pragma once
#include <Windows.h>
#include <vector>
#include <iostream>
#include <thread>
#include <chrono>
#include <sddl.h>
#include <string>

#include "../branding.h"
#include "../../Mapper/Mapper/include/intel_driver.hpp"
#include "../../Mapper/Mapper/include/kdmapper.hpp"
#include "../../Mapper/DriverBytes/Driver-Bytes.hpp"

// Verifie que le processus tourne en administrateur
inline bool IsUserAdmin() {
    BOOL isAdmin = FALSE;
    PSID adminGroup = nullptr;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
    if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
        CheckTokenMembership(nullptr, adminGroup, &isAdmin);
        FreeSid(adminGroup);
    }
    return isAdmin == TRUE;
}

// Point d'entree du mappage : charge le driver Intel vulnerable, mappe le driver Ardium, puis decharge Intel
inline auto MapDriver(bool showMsgBox = false) -> int {
    if (!intel_driver::Load()) {
        if (showMsgBox) {
            MessageBoxA(nullptr, "Echec du chargement du driver Intel (Erreur 8).\n\nLance le loader en administrateur.", ARD_TITLE_SPOOFER, MB_OK | MB_ICONERROR);
        }
        return 1;
    }

    // Prepare les octets du driver pour kdmapper
    std::vector<uint8_t> driver_data(driver_bytes, driver_bytes + sizeof(driver_bytes));

    if (!kdmapper::MapDriver(driver_data.data())) {
        intel_driver::Unload();
        if (showMsgBox) {
            MessageBoxA(nullptr, "Echec du mappage du driver (Erreur 9).\n\nLance le loader en administrateur.", ARD_TITLE_SPOOFER, MB_OK | MB_ICONERROR);
        }
        return 2;
    }

    intel_driver::Unload();
    return 0;
}

// Recupere le SID (identifiant unique) du PC client
inline std::string get_client_sid() {
    HANDLE tokenHandle = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tokenHandle)) {
        return "Echec de recuperation du token";
    }

    DWORD tokenInfoLength = 0;
    GetTokenInformation(tokenHandle, TokenUser, nullptr, 0, &tokenInfoLength);

    TOKEN_USER* tokenUser = (TOKEN_USER*)malloc(tokenInfoLength);
    if (GetTokenInformation(tokenHandle, TokenUser, tokenUser, tokenInfoLength, &tokenInfoLength)) {
        LPSTR sidString = nullptr;
        ConvertSidToStringSidA(tokenUser->User.Sid, &sidString);

        std::string sidResult(sidString);

        LocalFree(sidString);
        free(tokenUser);
        CloseHandle(tokenHandle);

        return sidResult;
    }

    free(tokenUser);
    CloseHandle(tokenHandle);
    return "SID introuvable";
}
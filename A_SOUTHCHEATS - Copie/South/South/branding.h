#pragma once
// Identite de marque Ardium. Toute chaine visible et toute couleur passent par ici.
//
// REGLE D'USAGE :
//   Les #define de ce fichier s'utilisent SANS prefixe de namespace.
//     Correct   : ARD_KEY_FILE
//     Incorrect : Ardium::ARD_KEY_FILE   -> devient Ardium::L"key.txt", invalide
//   Seules les constantes constexpr se qualifient : Ardium::kAccentSoft
//
#include "Utils/xorstr.hpp"

namespace Ardium
{
    // --- Noms ---
    #define ARD_NAME              xs("Ardium")
    #define ARD_EXECUTOR          xs("ardiumexe")
    #define ARD_MENU              xs("ardiumMENU")
    #define ARD_CLEANER           xs("Ardium Cleaner")
    #define ARD_SPOOFER           xs("Ardium Spoofer")

    // --- Palette : cristal rose-violet ---
    #define ARD_COL(r, g, b, a)   ((unsigned int)(((a) << 24) | ((b) << 16) | ((g) << 8) | (r)))

    #define ARD_BG(a)             ARD_COL(0x0B, 0x0A, 0x0F, (a))
    #define ARD_SURFACE(a)        ARD_COL(0x14, 0x12, 0x1C, (a))
    #define ARD_SURFACE_HI(a)     ARD_COL(0x1B, 0x18, 0x26, (a))
    #define ARD_BORDER(a)         ARD_COL(0x2A, 0x24, 0x38, (a))
    #define ARD_BORDER_ACT(a)     ARD_COL(0x4A, 0x3E, 0x63, (a))
    #define ARD_ACCENT(a)         ARD_COL(0xFF, 0x4F, 0xA3, (a))
    #define ARD_ACCENT_HOVER(a)   ARD_COL(0xFF, 0x7A, 0xBF, (a))
    #define ARD_ACCENT_PRESSED(a) ARD_COL(0xD9, 0x3A, 0x87, (a))
    #define ARD_VIOLET(a)         ARD_COL(0x8B, 0x5C, 0xF6, (a))
    #define ARD_VIOLET_DEEP(a)    ARD_COL(0x4C, 0x1D, 0x95, (a))
    #define ARD_TEXT(a)           ARD_COL(0xE8, 0xE6, 0xF0, (a))
    #define ARD_TEXT_MUTED(a)     ARD_COL(0x8A, 0x84, 0x96, (a))
    #define ARD_SUCCESS(a)        ARD_COL(0x34, 0xD3, 0x99, (a))
    #define ARD_ERROR(a)          ARD_COL(0xFB, 0x71, 0x85, (a))

    constexpr unsigned int kAccentSoft = ARD_ACCENT(100);
    constexpr unsigned int kAccentFull = ARD_ACCENT(255);
    constexpr unsigned int kTextFull   = ARD_TEXT(255);

    // --- Fenetre ---
    #define ARD_WNDCLASS          xs("Ardium_Loader_")
    #define ARD_WNDTITLE          xs("Ardium - ")

    // --- Chemins ---
    #define ARD_DUMP_DIR          "C:\\Ardium\\dump\\"
    #define ARD_CONFIG_SIG        "ARDI"
    #define ARD_APPDATA_FOLDER    L"Ardium"
    #define ARD_KEY_FILE          L"key.txt"
    #define ARD_CONFIG_FILE       L"config.dat"

    // --- Commandes injectees ---
    #define ARD_CMD_INJECT_RES    "ArdiumInjectResource"
    #define ARD_CMD_HOOK_NATIVE   "ArdiumHookNative"
    #define ARD_CMD_ISOLATED      "ArdiumIsolatedInject"
    #define ARD_CMD_INJECT_RES2   "ArdiumInjectResource2"
    #define ARD_CMD_INJECT_THREAD "ArdiumInjectThread"
    #define ARD_CMD_NOTIFY        "ArdiumMenuNotification"

    // --- Textes ---
    #define ARD_TXT_WELCOME       xs("Welcome to Ardium")
    #define ARD_TXT_LOADING_MENU  xs("Loading ardiumMENU...")
    #define ARD_TXT_MENU_LOADED   xs("ardiumMENU loaded!")
    #define ARD_TXT_SPOOF_MAP     xs("Mapping Ardium Spoofer driver...")
    #define ARD_TXT_SPOOF_OK      xs("Crystal spoofer active!")
    #define ARD_TXT_SPOOF_FAIL    xs("Failed to map spoofer driver.")
    #define ARD_TXT_CLEAN_RUN     xs("Ardium Cleaner in progress...")
    #define ARD_TXT_CLEAN_DONE    xs("Cleaner finished!")
    #define ARD_TXT_CLEAN_FAIL    xs("Ardium Cleaner encountered an error.")
    #define ARD_TXT_LOGGED_OUT    xs("Logged out.")
    #define ARD_TXT_KEY_OK        xs("Key redeemed successfully!")
    #define ARD_TXT_KEY_MISSING   xs("Please enter a key.")
    #define ARD_TXT_USER_MISSING  xs("Please enter your username.")
    #define ARD_TXT_LOGIN_FAIL    xs("Failed to initialize Ardium Loader.")
    #define ARD_TXT_NO_NETWORK    xs("No connection to the auth server.")
    #define ARD_TXT_ADMIN_NEEDED  xs("Run as Administrator to map driver.")

    #define ARD_TITLE_SUCCESS     xs("Success")
    #define ARD_TITLE_ERROR       xs("Error")
    #define ARD_TITLE_NOTICE      xs("Notice")
    #define ARD_TITLE_LOADING     xs("Loading")
    #define ARD_TITLE_CLEANER     xs("Cleaner")
    #define ARD_TITLE_SPOOFER     xs("Spoofer")

    // --- Libelles UI ---
    #define ARD_LBL_PRODUCTS      xs("Products")
    #define ARD_LBL_PRODUCTS_BC   xs("> Products")
    #define ARD_LBL_CONFIG_BC     xs("> Config")
    #define ARD_LBL_CONFIG        xs("Config")
    #define ARD_LBL_LOADER_CFG    xs("Loader Configuration")
    #define ARD_LBL_REDEEM_KEY    xs("Redeem Key")
    #define ARD_LBL_ENTER_KEY     xs("Enter license key...")
    #define ARD_LBL_REDEEM        xs("Redeem")
    #define ARD_LBL_CANCEL        xs("Cancel")
    #define ARD_LBL_LOGIN         xs("Login")
    #define ARD_LBL_USERNAME      xs("Username")
    #define ARD_LBL_PASSWORD      xs("Password")
    #define ARD_LBL_REMEMBER      xs("Remember Me")
    #define ARD_LBL_EXPIRATION    xs("Expiration:")
    #define ARD_LBL_STATUS        xs("Status:")
    #define ARD_LBL_LIFETIME      xs("Lifetime")
    #define ARD_LBL_WORKING       xs("Working")
    #define ARD_LBL_LOADED        xs("Loaded")
    #define ARD_LBL_READY         xs("Ready")
    #define ARD_LBL_UNDETECTED    xs("Undetected")
    #define ARD_LBL_LIFETIME_ACT  xs("Lifetime Active")
    #define ARD_LBL_BUILD_VER     xs("Build Version")
    #define ARD_LBL_HW_CLEANER    xs("Hardware Cleaner")
    #define ARD_LBL_SPOOF_DRV     xs("Spoofer Driver")
    #define ARD_LBL_SEC_STATUS    xs("Security Status")
    #define ARD_LBL_LIC_STATUS    xs("License Status")

    inline const char* ProductName(int index)
    {
        switch (index)
        {
        case 0:  return ARD_MENU;
        case 1:  return ARD_CLEANER;
        case 2:  return ARD_SPOOFER;
        default: return ARD_MENU;
        }
    }
}
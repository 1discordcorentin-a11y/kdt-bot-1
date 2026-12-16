#pragma once
// Identite de marque Ardium pour le module injecte.
//
// REGLE : les macros s'utilisent SANS prefixe. Seules les constexpr se qualifient.
#include "Hook/include/xorstr/xorstr.hpp"

#define ARD_NAME              xorstr_("Ardium")
#define ARD_MENU              xorstr_("ardiumMENU")
#define ARD_EXECUTOR          xorstr_("ardiumexe")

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

// --- Chemins et identifiants ---
#define ARD_DUMP_DIR          "C:\\Ardium\\dump\\"
#define ARD_CONFIG_SIG        "ARDI"
#define ARD_APPDATA_FOLDER    L"Ardium"
#define ARD_CONFIG_FILE       L"config.dat"

// --- Commandes injectees ---
#define ARD_CMD_INJECT_RES    "ArdiumInjectResource"
#define ARD_CMD_HOOK_NATIVE   "ArdiumHookNative"
#define ARD_CMD_ISOLATED      "ArdiumIsolatedInject"
#define ARD_CMD_INJECT_RES2   "ArdiumInjectResource2"
#define ARD_CMD_INJECT_THREAD "ArdiumInjectThread"
#define ARD_CMD_NOTIFY        "ArdiumMenuNotification"

// --- Textes ---
#define ARD_ERR_HOOK_INIT     xorstr_("Error initializing hook")
#define ARD_TXT_LOADED        xorstr_("ardiumMENU loaded")
#define ARD_TITLE_NOTICE      xorstr_("Notice")
#define ARD_TITLE_ERROR       xorstr_("Error")
#define ARD_TITLE_SUCCESS     xorstr_("Success")
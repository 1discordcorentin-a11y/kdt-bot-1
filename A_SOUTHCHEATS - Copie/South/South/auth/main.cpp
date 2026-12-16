#define Debug 0
#include <Windows.h>

#if Debug == 0
#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")
#endif

#include <string>
#include "settings.h"
#include "../branding.h"
#include "../UI/overlay.h"
#include "../UI/menu.h"
#include "../UI/LoaderNotification.hpp"

Settings g_Settings;

int main() {
    // Etat initial du loader
    g_Settings.b_IsLoggedIn = false;
    g_Settings.b_MenuVisible = true;
    g_Settings.i_LoginStage = 0;

    // Cree la fenetre native du loader
    if (!Overlay::GetInstance().CreateLoaderWindow()) {
        MessageBoxA(NULL, ARD_TXT_LOGIN_FAIL, ARD_TITLE_ERROR, MB_OK | MB_ICONERROR);
        return 1;
    }

    LoaderNotification::Show(ARD_NAME, ARD_TXT_WELCOME, 3.5f);

    // Boucle d'evenements et de rendu
    Overlay::GetInstance().StartRenderLoop();

    return 0;
}
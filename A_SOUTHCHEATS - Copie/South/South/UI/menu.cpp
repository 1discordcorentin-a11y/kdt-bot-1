#define IMGUI_DEFINE_MATH_OPERATORS
#include "menu.h"
#include "overlay.h"
#include "LoaderArtwork.hpp"
#include "LoaderNotification.hpp"
#include "../auth/settings.h"
#include "../auth/auth.h"
#include "../Utils/HardwareCleaner.hpp"
#include "../Utils/Mapper.hpp"
#include "../Utils/xorstr.hpp"
#include "../branding.h"
#include "../../ImGui/imgui_internal.h"
#include "../../ImGui/Fonts/FontAwesome.hpp"
#include "../../ImGui/Fonts/FontAwesome6.hpp"

#include <string>
#include <cmath>
#include <cstring>
#include <vector>

using InterfaceScale::Px;

namespace {
    static void DrawCenteredText(ImDrawList* dl, const ImVec2& center, const char* text, ImU32 color,
        ImFont* font = nullptr, float fontSize = 0.0f) {
        if (!dl || !text) return;
        fontSize = Px(fontSize);
        ImVec2 size = font ? font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, text)
                           : ImGui::CalcTextSize(text);
        ImVec2 pos(center.x - size.x * 0.5f, center.y - size.y * 0.5f);
        if (font && fontSize > 0.0f)
            dl->AddText(font, fontSize, pos, color, text);
        else
            dl->AddText(pos, color, text);
    }

    static void DrawFontText(ImDrawList* dl, ImFont* font, float fontSize, const ImVec2& pos, ImU32 color, const char* text) {
        if (!dl || !text) return;
        fontSize = Px(fontSize);
        if (font && fontSize > 0.0f)
            dl->AddText(font, fontSize, pos, color, text);
        else
            dl->AddText(pos, color, text);
    }

    // Gemme vectorielle : nette a toute taille, sans fond
    static void DrawLogo(ImDrawList* dl, const ImVec2& center, const ImVec2& size, int alpha)
    {
        auto q = [&](float x, float y) {
            return center - size * 0.5f + ImVec2(size.x * x, size.y * y);
        };

        const ImU32 body = ARD_ACCENT(alpha);
        const ImU32 deep = ARD_VIOLET_DEEP((int)(alpha * 0.65f));
        const ImU32 dark = ARD_VIOLET_DEEP((int)(alpha * 0.35f));
        const ImU32 edge = ARD_TEXT((int)(alpha * 0.75f));

        // Silhouette exterieure de la gemme
        const ImVec2 outline[] = {
            q(0.27f, 0.04f),
            q(0.73f, 0.04f),
            q(0.96f, 0.31f),
            q(0.50f, 0.97f),
            q(0.04f, 0.31f)
        };

        dl->AddConvexPolyFilled(outline, 5, body);

        // Couronne superieure
        dl->AddTriangleFilled(
            q(0.27f, 0.04f),
            q(0.50f, 0.04f),
            q(0.50f, 0.31f), deep);

        dl->AddTriangleFilled(
            q(0.50f, 0.04f),
            q(0.73f, 0.04f),
            q(0.50f, 0.31f), deep);

        // Facettes laterales
        dl->AddTriangleFilled(
            q(0.04f, 0.31f),
            q(0.27f, 0.04f),
            q(0.27f, 0.31f), dark);

        dl->AddTriangleFilled(
            q(0.96f, 0.31f),
            q(0.73f, 0.04f),
            q(0.73f, 0.31f), deep);

        // Grandes facettes centrales
        dl->AddTriangleFilled(
            q(0.27f, 0.31f),
            q(0.50f, 0.31f),
            q(0.50f, 0.97f), deep);

        dl->AddTriangleFilled(
            q(0.73f, 0.31f),
            q(0.50f, 0.31f),
            q(0.50f, 0.97f), dark);

        dl->AddTriangleFilled(
            q(0.04f, 0.31f),
            q(0.27f, 0.31f),
            q(0.50f, 0.97f), dark);

        dl->AddTriangleFilled(
            q(0.96f, 0.31f),
            q(0.73f, 0.31f),
            q(0.50f, 0.97f), deep);

        // Arets interieures discretes
        dl->AddLine(q(0.27f, 0.31f), q(0.50f, 0.04f), edge, 1.0f);
        dl->AddLine(q(0.73f, 0.31f), q(0.50f, 0.04f), edge, 1.0f);
        dl->AddLine(q(0.27f, 0.31f), q(0.50f, 0.97f), edge, 1.0f);
        dl->AddLine(q(0.73f, 0.31f), q(0.50f, 0.97f), edge, 1.0f);
        dl->AddLine(q(0.27f, 0.31f), q(0.73f, 0.31f), edge, 1.0f);

        // Contour final
        dl->AddPolyline(
            outline,
            5,
            ARD_TEXT((int)(alpha * 0.65f)),
            ImDrawFlags_Closed,
            1.0f
        );
    }

    static void DrawWindowBackground(ImDrawList* dl, const ImVec2& pos, const ImVec2& size, float cornerRadius, int alpha) {
        // Fond sombre mat
        dl->AddRectFilled(pos, pos + size, ARD_BG((int)(alpha * 0.98f)), cornerRadius);
    }

    static void DrawWindowBorderAndCorners(ImDrawList* dl, const ImVec2& pos, const ImVec2& size, float cornerRadius, int alpha, float alphaFloat) {
        // Bordure externe fine
        dl->AddRect(pos + ImVec2(0.5f, 0.5f), pos + size - ImVec2(0.5f, 0.5f), ARD_BORDER((int)(alphaFloat * 175.0f)), cornerRadius, 0, 1.0f);

        // Reflet interne subtil
        dl->AddRect(pos + ImVec2(1.5f, 1.5f), pos + size - ImVec2(1.5f, 1.5f), ARD_TEXT((int)(alphaFloat * 12.0f)), cornerRadius - 1.0f, 0, 1.0f);
    }

    static void DrawWindowControls(ImDrawList* dl, const ImVec2& pos, const ImVec2& size, int panelAlpha) {
        const float btnW = Px(18.0f);
        const float btnH = Px(18.0f);
        const float topY = pos.y + Px(6.0f);
        const float closeX = pos.x + size.x - Px(26.0f);
        const float minX = closeX - Px(22.0f);

        // Bouton reduire
        ImGui::SetCursorScreenPos(ImVec2(minX, topY));
        ImGui::InvisibleButton(xs("##win_minimize"), ImVec2(btnW, btnH));
        const bool minHover = ImGui::IsItemHovered();
        if (ImGui::IsItemClicked()) {
            ShowWindow(Overlay::GetInstance().GetOverlayHwnd(), SW_MINIMIZE);
        }
        dl->AddRectFilled(ImVec2(minX, topY), ImVec2(minX + btnW, topY + btnH),
            minHover ? ARD_SURFACE_HI(panelAlpha) : ARD_SURFACE((int)(panelAlpha * 0.75f)), Px(3.0f));
        dl->AddLine(ImVec2(minX + Px(4.0f), topY + Px(9.0f)), ImVec2(minX + btnW - Px(4.0f), topY + Px(9.0f)),
            ARD_TEXT(panelAlpha), Px(1.6f));

        // Bouton fermer
        ImGui::SetCursorScreenPos(ImVec2(closeX, topY));
        ImGui::InvisibleButton(xs("##win_close"), ImVec2(btnW, btnH));
        const bool closeHover = ImGui::IsItemHovered();
        if (ImGui::IsItemClicked()) {
            PostQuitMessage(0);
        }
        dl->AddRectFilled(ImVec2(closeX, topY), ImVec2(closeX + btnW, topY + btnH),
            closeHover ? ARD_ACCENT(panelAlpha) : ARD_SURFACE((int)(panelAlpha * 0.75f)), Px(3.0f));
        dl->AddLine(ImVec2(closeX + Px(5.0f), topY + Px(5.0f)), ImVec2(closeX + btnW - Px(5.0f), topY + btnH - Px(5.0f)),
            ARD_TEXT(panelAlpha), Px(1.6f));
        dl->AddLine(ImVec2(closeX + btnW - Px(5.0f), topY + Px(5.0f)), ImVec2(closeX + Px(5.0f), topY + btnH - Px(5.0f)),
            ARD_TEXT(panelAlpha), Px(1.6f));

        // Deplace la fenetre native par la barre superieure, hors boutons
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 mouse = io.MousePos;
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) &&
            mouse.y >= pos.y && mouse.y <= pos.y + Px(28.0f) &&
            mouse.x >= pos.x && mouse.x < minX - Px(4.0f)) {
            HWND hWnd = Overlay::GetInstance().GetOverlayHwnd();
            if (hWnd) {
                ReleaseCapture();
                SendMessageA(hWnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
            }
        }
    }

    static int DrawInjectDashboard(ImDrawList* dl, const ImVec2& wndPos, const ImVec2& wndSize, float alphaFloat, bool busy = false) {
        const int alpha = (int)(ImClamp(alphaFloat, 0.0f, 1.0f) * 255.0f + 0.5f);
        auto p = [&](float x, float y) { return wndPos + ImVec2(Px(x), Px(y)); };

        const float cornerRadius = Px(10.0f);

        const float sidebarW = 56.0f;
        dl->AddRectFilled(wndPos, wndPos + ImVec2(Px(sidebarW), wndSize.y), ARD_BG((int)(alpha * 0.58f)), cornerRadius, ImDrawFlags_RoundCornersLeft);
        dl->AddLine(wndPos + ImVec2(Px(sidebarW), 0), wndPos + ImVec2(Px(sidebarW), wndSize.y), ARD_BORDER((int)(alpha * 0.40f)), 1.0f);
        DrawLogo(dl, p(28.0f, 31.0f), ImVec2(Px(30.0f), Px(34.0f)), alpha);

        auto sidebarIcon = [&](float y, const char* icon, bool active, const char* id) -> bool {
            const ImVec2 iconPos = p(28.0f, y);
            const ImVec2 btnMin = iconPos - ImVec2(Px(16.0f), Px(16.0f));
            const ImVec2 btnSize(Px(32.0f), Px(32.0f));
            ImGui::SetCursorScreenPos(btnMin);
            ImGui::InvisibleButton(id, btnSize);
            const bool clicked = ImGui::IsItemClicked();
            const bool hovered = ImGui::IsItemHovered();

            if (active || hovered)
                dl->AddRectFilled(btnMin, btnMin + btnSize, ARD_SURFACE(alpha), Px(2.0f));
            DrawCenteredText(dl, iconPos, icon,
                active ? ARD_ACCENT(alpha) : (hovered ? ARD_TEXT(alpha) : ARD_TEXT_MUTED(alpha)),
                FontAwesomeSolid14, 12.0f);
            return clicked;
        };

        static int s_ActiveSidebarTab = 0; // 0 = Produits, 1 = Config, 2 = Cle
        static bool s_ShowRedeemModal = false;
        static char s_RedeemKeyBuf[64] = "";

        if (sidebarIcon(70.0f, ICON_FA_FOLDER, s_ActiveSidebarTab == 0 && !s_ShowRedeemModal, xs("##sb_folder"))) {
            s_ActiveSidebarTab = 0;
            s_ShowRedeemModal = false;
        }
        if (sidebarIcon(113.0f, ICON_FA_GEAR, s_ActiveSidebarTab == 1 && !s_ShowRedeemModal, xs("##sb_gear"))) {
            s_ActiveSidebarTab = 1;
            s_ShowRedeemModal = false;
        }
        if (sidebarIcon(155.0f, ICON_FA_GIFT, s_ActiveSidebarTab == 2 || s_ShowRedeemModal, xs("##sb_gift"))) {
            s_ActiveSidebarTab = 2;
            s_ShowRedeemModal = true;
        }
        if (sidebarIcon(228.0f, ICON_FA_RIGHT_FROM_BRACKET, false, xs("##sb_logout"))) {
            g_Settings.i_LoginStage = 0;
            g_Settings.b_IsLoggedIn = false;
            s_ShowRedeemModal = false;
            s_ActiveSidebarTab = 0;
            LoaderNotification::Show(ARD_TITLE_NOTICE, ARD_TXT_LOGGED_OUT, 2.0f);
        }

        // Branding de la barre superieure
        DrawFontText(dl, InterSemiBold, 12.0f, p(64.0f, 8.0f), ARD_ACCENT(alpha), ARD_NAME);
        const char* breadcrumb = (s_ActiveSidebarTab == 1 || s_ActiveSidebarTab == 2 || s_ShowRedeemModal) ? ARD_LBL_CONFIG_BC : ARD_LBL_PRODUCTS_BC;
        DrawFontText(dl, InterSemiBold, 12.0f, p(103.0f, 8.0f), ARD_TEXT(alpha), breadcrumb);

        int selectedProduct = -1;

        // Onglet 0 : Produits
        if (s_ActiveSidebarTab == 0 && !s_ShowRedeemModal) {
            for (int i = 0; i < 3; ++i) {
                const float y = 32.0f + i * 65.0f;
                dl->AddRectFilled(p(64.0f, y), p(408.0f, y + 59.0f), ARD_SURFACE((int)(alpha * 0.42f)), Px(4.0f));
                dl->AddRect(p(64.0f, y), p(408.0f, y + 59.0f), ARD_BORDER((int)(alpha * 0.40f)), Px(4.0f));

                dl->AddRectFilled(p(72.0f, y + 5.0f), p(118.0f, y + 51.0f), ARD_SURFACE_HI((int)(alpha * 0.52f)), Px(3.0f));
                LoaderArtwork::ProductMark(dl, p(81.0f, y + 11.0f), p(109.0f, y + 46.0f), alpha);

                DrawFontText(dl, InterSemiBold, 11.0f, p(126.0f, y + 4.0f), ARD_TEXT(alpha), Ardium::ProductName(i));
                DrawFontText(dl, InterMedium, 10.5f, p(126.0f, y + 19.0f), ARD_TEXT_MUTED(alpha), ARD_LBL_EXPIRATION);
                DrawFontText(dl, InterSemiBold, 10.5f, p(181.0f, y + 19.0f), ARD_ACCENT(alpha), ARD_LBL_LIFETIME);
                DrawFontText(dl, InterMedium, 10.5f, p(126.0f, y + 30.0f), ARD_TEXT_MUTED(alpha), ARD_LBL_STATUS);
                DrawFontText(dl, InterSemiBold, 10.5f, p(164.0f, y + 30.0f), ARD_ACCENT(alpha), ARD_LBL_WORKING);

                const ImVec2 btnMin = p(360.0f, y + 12.0f);
                const ImVec2 btnSize(Px(38.0f), Px(38.0f));
                ImGui::SetCursorScreenPos(btnMin);
                ImGui::PushID(i);
                ImGui::BeginDisabled(busy);
                ImGui::InvisibleButton(xs("##product_download"), btnSize);
                const bool clicked = ImGui::IsItemClicked();
                const bool hovered = ImGui::IsItemHovered();
                const bool held = ImGui::IsItemActive();
                dl->AddRectFilled(btnMin, btnMin + btnSize,
                    held ? ARD_ACCENT_PRESSED(alpha) : hovered ? ARD_ACCENT_HOVER(alpha) : ARD_ACCENT(alpha),
                    Px(3.0f));
                dl->AddRect(btnMin, btnMin + btnSize, ARD_TEXT((int)(alpha * (hovered ? 0.16f : 0.08f))), Px(3.0f));
                DrawCenteredText(dl, btnMin + btnSize * 0.5f, ICON_FA_DOWNLOAD,
                    ARD_TEXT(alpha), FontAwesomeSolid14, 12.0f);
                ImGui::EndDisabled();
                ImGui::PopID();

                if (clicked)
                    selectedProduct = i;
            }

            DrawFontText(dl, InterMedium, 10.0f, p(64.0f, 238.0f), ARD_TEXT_MUTED(alpha), (std::string(ARD_LBL_BUILD_VER) + ": " + g_BuildName).c_str());
        }
        // Onglet 1 : Configuration
        else if (s_ActiveSidebarTab == 1 && !s_ShowRedeemModal) {
            const ImVec2 cfgMin = p(64.0f, 32.0f);
            const ImVec2 cfgMax = p(408.0f, 226.0f);
            dl->AddRectFilled(cfgMin, cfgMax, ARD_SURFACE((int)(alpha * 0.52f)), Px(4.0f));
            dl->AddRect(cfgMin, cfgMax, ARD_BORDER((int)(alpha * 0.45f)), Px(4.0f));

            DrawFontText(dl, InterSemiBold, 12.0f, cfgMin + ImVec2(Px(14.0f), Px(14.0f)), ARD_TEXT(alpha), ARD_LBL_LOADER_CFG);

            auto drawConfigRow = [&](float yOff, const char* label, const char* val, bool isAccent = false) {
                const ImVec2 rowPos = cfgMin + ImVec2(Px(14.0f), Px(yOff));
                DrawFontText(dl, InterMedium, 11.0f, rowPos, ARD_TEXT_MUTED(alpha), label);
                DrawFontText(dl, InterSemiBold, 11.0f, cfgMin + ImVec2(Px(220.0f), Px(yOff)),
                    isAccent ? ARD_ACCENT(alpha) : ARD_TEXT(alpha), val);
                dl->AddLine(cfgMin + ImVec2(Px(14.0f), Px(yOff + 20.0f)), cfgMin + ImVec2(Px(330.0f), Px(yOff + 20.0f)),
                    ARD_BORDER((int)(alpha * 0.40f)), 1.0f);
            };

            drawConfigRow(40.0f, ARD_LBL_BUILD_VER, g_BuildName.c_str(), true);
            drawConfigRow(68.0f, ARD_LBL_HW_CLEANER, ARD_LBL_READY, false);
            drawConfigRow(96.0f, ARD_LBL_SPOOF_DRV, ARD_LBL_LOADED, true);
            drawConfigRow(124.0f, ARD_LBL_SEC_STATUS, ARD_LBL_UNDETECTED, false);
            drawConfigRow(152.0f, ARD_LBL_LIC_STATUS, ARD_LBL_LIFETIME_ACT, true);
        }
        // Onglet 2 : Fenetre de cle
        else if (s_ActiveSidebarTab == 2 || s_ShowRedeemModal) {
            const float modalW = Px(230.0f);
            const float modalH = Px(116.0f);
            const ImVec2 modalPos = wndPos + ImVec2(Px(sidebarW) + (wndSize.x - Px(sidebarW) - modalW) * 0.5f,
                                                   (wndSize.y - modalH) * 0.5f - Px(4.0f));

            dl->AddRectFilled(modalPos, modalPos + ImVec2(modalW, modalH), ARD_SURFACE((int)(alpha * 0.96f)), Px(6.0f));
            dl->AddRect(modalPos, modalPos + ImVec2(modalW, modalH), ARD_BORDER((int)(alpha * 0.85f)), Px(6.0f), 0, 1.0f);

            DrawFontText(dl, InterSemiBold, 12.5f, modalPos + ImVec2(Px(14.0f), Px(11.0f)),
                ARD_TEXT(alpha), ARD_LBL_REDEEM_KEY);

            const ImVec2 inputPos = modalPos + ImVec2(Px(14.0f), Px(33.0f));
            const ImVec2 inputSize(modalW - Px(28.0f), Px(27.0f));
            ImGui::SetCursorScreenPos(inputPos);
            ImGui::PushFont(LoginInputFont ? LoginInputFont : ImGui::GetFont());
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(Px(8.0f), (inputSize.y - ImGui::GetFontSize()) * 0.5f));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, Px(3.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
            ImGui::PushStyleColor(ImGuiCol_FrameBg, ARD_BG((int)(alpha * 0.95f)));
            ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ARD_BG((int)(alpha * 0.98f)));
            ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ARD_SURFACE_HI(255));
            ImGui::PushStyleColor(ImGuiCol_Text, ARD_TEXT(255));
            ImGui::PushStyleColor(ImGuiCol_TextDisabled, ARD_TEXT_MUTED(255));
            ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, Ardium::kAccentSoft);
            ImGui::PushStyleColor(ImGuiCol_Border, ARD_BORDER((int)(alpha * 0.85f)));
            ImGui::PushStyleColor(ImGuiCol_NavHighlight, ImVec4(0, 0, 0, 0));

            ImGui::InputTextEx(xs("##redeem_key_input"), ARD_LBL_ENTER_KEY, s_RedeemKeyBuf, sizeof(s_RedeemKeyBuf), inputSize,
                ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_UseStyle);

            ImGui::PopStyleColor(8);
            ImGui::PopStyleVar(3);
            ImGui::PopFont();

            const float btnY = modalPos.y + Px(69.0f);
            const float btnW = (modalW - Px(28.0f) - Px(8.0f)) * 0.5f;
            const float btnH = Px(28.0f);

            // Bouton valider
            const ImVec2 redeemBtnMin(modalPos.x + Px(14.0f), btnY);
            const ImVec2 redeemBtnSize(btnW, btnH);
            ImGui::SetCursorScreenPos(redeemBtnMin);
            ImGui::InvisibleButton(xs("##btn_redeem_confirm"), redeemBtnSize);
            const bool redeemClicked = ImGui::IsItemClicked();
            const bool redeemHover = ImGui::IsItemHovered();
            const bool redeemHeld = ImGui::IsItemActive();

            dl->AddRectFilled(redeemBtnMin, redeemBtnMin + redeemBtnSize,
                redeemHeld ? ARD_ACCENT_PRESSED(alpha) : redeemHover ? ARD_ACCENT_HOVER(alpha) : ARD_ACCENT(alpha),
                Px(4.0f));
            DrawCenteredText(dl, redeemBtnMin + redeemBtnSize * 0.5f, ARD_LBL_REDEEM,
                ARD_TEXT(alpha), InterSemiBold, 11.5f);

            // Bouton annuler
            const ImVec2 cancelBtnMin(modalPos.x + Px(14.0f) + btnW + Px(8.0f), btnY);
            const ImVec2 cancelBtnSize(btnW, btnH);
            ImGui::SetCursorScreenPos(cancelBtnMin);
            ImGui::InvisibleButton(xs("##btn_redeem_cancel"), cancelBtnSize);
            const bool cancelClicked = ImGui::IsItemClicked();
            const bool cancelHover = ImGui::IsItemHovered();
            const bool cancelHeld = ImGui::IsItemActive();

            dl->AddRectFilled(cancelBtnMin, cancelBtnMin + cancelBtnSize,
                cancelHeld ? ARD_ACCENT_PRESSED(alpha) : cancelHover ? ARD_ACCENT_HOVER(alpha) : ARD_ACCENT(alpha),
                Px(4.0f));
            DrawCenteredText(dl, cancelBtnMin + cancelBtnSize * 0.5f, ARD_LBL_CANCEL,
                ARD_TEXT(alpha), InterSemiBold, 11.5f);

            if (redeemClicked) {
                if (std::strlen(s_RedeemKeyBuf) > 0) {
                    AuthSystem::SaveKey(s_RedeemKeyBuf);
                    LoaderNotification::Show(ARD_TITLE_SUCCESS, ARD_TXT_KEY_OK, 3.0f);
                    s_ShowRedeemModal = false;
                    s_ActiveSidebarTab = 0;
                    s_RedeemKeyBuf[0] = '\0';
                } else {
                    LoaderNotification::Show(ARD_TITLE_ERROR, ARD_TXT_KEY_MISSING, 2.5f);
                }
            }

            if (cancelClicked) {
                s_ShowRedeemModal = false;
                s_ActiveSidebarTab = 0;
            }
        }

        return selectedProduct;
    }

    static bool RenderLoginFlow() {
        ImGuiIO& io = ImGui::GetIO();
        const float dt = io.DeltaTime;
        static double s_StageReadyAt = 0.0;
        static float s_FormAlpha = 0.0f;
        static float s_DashboardAlpha = 0.0f;
        static float s_ErrorAlpha = 0.0f;

        const ImVec2 loginPos(0.0f, 0.0f);
        const ImVec2 loginSize = io.DisplaySize;

        ImGui::SetNextWindowPos(loginPos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(loginSize, ImGuiCond_Always);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, Px(10.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));

        ImGui::Begin(xs("##ardium_loader_main"), nullptr,
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoScrollWithMouse |
            ImGuiWindowFlags_NoSavedSettings);

        ImDrawList* dl = ImGui::GetWindowDrawList();
        const float cornerRadius = Px(10.0f);
        const ImVec2 pos(0.0f, 0.0f);
        const ImVec2 size = loginSize;
        const int panelAlpha = (int)(ImGui::GetStyle().Alpha * 255.0f);
        const int stage = g_Settings.i_LoginStage;

        // Fond de la fenetre, dessine avant toute la composition
        DrawWindowBackground(dl, pos, size, cornerRadius, panelAlpha);

        if (stage <= 1) {
            s_DashboardAlpha = 0.0f;
            s_FormAlpha = ImLerp(s_FormAlpha, 1.0f, dt * 8.0f);
            const int alpha = (int)(s_FormAlpha * panelAlpha);

            static bool s_RememberMe = true;
            static char s_AccessKey[64] = "";

            ID3D11ShaderResourceView* hero = Overlay::GetInstance().GetLoginHeroTexture();
            if (hero) {
                LoaderArtwork::Login(dl, hero, pos, size, alpha);
            }

            // Branding principal
            const float southX = Px(28.0f);
            DrawFontText(dl, InterSemiBold, 26.0f, pos + ImVec2(southX, Px(14.0f)),
                ARD_ACCENT(alpha), ARD_NAME);
            const float southW = InterSemiBold ? InterSemiBold->CalcTextSizeA(Px(26.0f), FLT_MAX, -1.0f, ARD_NAME).x : Px(67.0f);
            DrawFontText(dl, InterSemiBold, 26.0f, pos + ImVec2(southX + southW + Px(5.0f), Px(14.0f)),
                ARD_TEXT(alpha), xs("MENU"));

            auto drawTab = [&](const char* label, const char* id, const ImVec2& tabPos, bool active) {
                const ImVec2 tabMin = pos + tabPos;
                const ImVec2 tabMax = tabMin + ImVec2(Px(62.0f), Px(25.0f));
                ImGui::SetCursorScreenPos(tabMin);
                ImGui::InvisibleButton(id, ImVec2(Px(62.0f), Px(25.0f)));
                const bool hovered = ImGui::IsItemHovered();
                dl->AddRectFilled(tabMin, tabMax,
                    hovered ? ARD_SURFACE((int)(alpha * 0.60f)) : ARD_BG((int)(alpha * 0.48f)),
                    Px(2.0f));
                DrawCenteredText(dl, tabMin + ImVec2(Px(31.0f), Px(12.0f)), label,
                    ARD_TEXT(alpha), InterSemiBold, 11.0f);
                if (active)
                    dl->AddRectFilled(tabMin + ImVec2(Px(16.0f), Px(23.0f)), tabMin + ImVec2(Px(46.0f), Px(25.0f)),
                        ARD_ACCENT(alpha), 1.0f);
                return ImGui::IsItemClicked();
            };

            drawTab(ARD_LBL_LOGIN, xs("##login_tab_login"), ImVec2(Px(73.0f), Px(54.0f)), true);
            g_Settings.b_IsRegistering = false;

            auto inputField = [&](const char* id, const char* icon, const char* hint, char* buffer, size_t bufferSize,
                const ImVec2& fieldPos, bool password) {
                const ImVec2 fieldMin = pos + fieldPos;
                const ImVec2 fieldSize(Px(174.0f), Px(30.0f));
                ImGui::SetCursorScreenPos(fieldMin);
                ImGui::PushFont(LoginInputFont ? LoginInputFont : ImGui::GetFont());
                ImGui::PushStyleVar(ImGuiStyleVar_Alpha, s_FormAlpha * ImGui::GetStyle().Alpha);
                ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(Px(21.0f), (fieldSize.y - ImGui::GetFontSize()) * 0.5f));
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, Px(3.0f));
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
                ImGui::PushStyleColor(ImGuiCol_FrameBg, ARD_SURFACE((int)(alpha * 0.48f)));
                ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ARD_SURFACE_HI((int)(alpha * 0.62f)));
                ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ARD_SURFACE_HI((int)(alpha * 0.72f)));
                ImGui::PushStyleColor(ImGuiCol_Text, ARD_TEXT(255));
                ImGui::PushStyleColor(ImGuiCol_TextDisabled, ARD_TEXT_MUTED(255));
                ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, Ardium::kAccentSoft);
                ImGui::PushStyleColor(ImGuiCol_Border, ARD_BORDER((int)(alpha * 0.42f)));
                ImGui::PushStyleColor(ImGuiCol_NavHighlight, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
                ImGuiInputTextFlags flags = ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_UseStyle;
                if (password)
                    flags |= ImGuiInputTextFlags_Password;
                const bool enter = ImGui::InputTextEx(id, hint, buffer, (int)bufferSize, fieldSize, flags);
                ImGui::PopStyleColor(8);
                ImGui::PopStyleVar(4);
                ImGui::PopFont();
                DrawCenteredText(dl, fieldMin + ImVec2(Px(11.0f), Px(15.0f)), icon,
                    ARD_TEXT_MUTED(alpha), FontAwesomeSolid14, 11.0f);
                return enter;
            };

            bool enter = false;
            enter |= inputField(xs("##login_username"), ICON_FA_USER, ARD_LBL_USERNAME,
                g_Settings.sz_Username, sizeof(g_Settings.sz_Username), ImVec2(Px(17.0f), Px(94.0f)), false);
            enter |= inputField(xs("##login_password"), ICON_FA_LOCK, ARD_LBL_PASSWORD,
                g_Settings.sz_Password, sizeof(g_Settings.sz_Password), ImVec2(Px(17.0f), Px(129.0f)), true);

            const ImVec2 rememberPos = pos + ImVec2(Px(17.0f), Px(164.0f));
            ImGui::SetCursorScreenPos(rememberPos);
            ImGui::InvisibleButton(xs("##remember_me"), ImVec2(Px(122.0f), Px(16.0f)));
            if (ImGui::IsItemClicked())
                s_RememberMe = !s_RememberMe;

            dl->AddRectFilled(rememberPos, rememberPos + ImVec2(Px(14.0f), Px(14.0f)),
                s_RememberMe ? ARD_ACCENT(alpha) : ARD_BG(alpha), Px(2.0f));
            dl->AddRect(rememberPos, rememberPos + ImVec2(Px(14.0f), Px(14.0f)),
                ARD_BORDER_ACT(alpha), Px(2.0f));
            if (s_RememberMe) {
                dl->AddLine(rememberPos + ImVec2(Px(3.5f), Px(7.0f)), rememberPos + ImVec2(Px(6.0f), Px(9.5f)),
                    ARD_TEXT(alpha), Px(1.6f));
                dl->AddLine(rememberPos + ImVec2(Px(6.0f), Px(9.5f)), rememberPos + ImVec2(Px(10.5f), Px(4.0f)),
                    ARD_TEXT(alpha), Px(1.6f));
            }
            DrawFontText(dl, InterSemiBold, 11.0f, rememberPos + ImVec2(Px(21.0f), 1.0f),
                ARD_TEXT(alpha), ARD_LBL_REMEMBER);

            const float buttonY = Px(209.0f);
            const ImVec2 loginBtnMin = pos + ImVec2(Px(17.0f), buttonY);
            const ImVec2 loginBtnSize(Px(174.0f), Px(31.0f));
            ImGui::SetCursorScreenPos(loginBtnMin);
            ImGui::InvisibleButton(xs("##login_access_button"), loginBtnSize);
            const bool access = ImGui::IsItemClicked();
            const bool loginBtnHovered = ImGui::IsItemHovered();
            const bool loginBtnHeld = ImGui::IsItemActive();
            dl->AddRectFilled(loginBtnMin, loginBtnMin + loginBtnSize,
                loginBtnHeld ? ARD_ACCENT_PRESSED(alpha) : loginBtnHovered ? ARD_ACCENT_HOVER(alpha) : ARD_ACCENT(alpha),
                Px(3.0f));
            DrawCenteredText(dl, loginBtnMin + loginBtnSize * 0.5f,
                ARD_LBL_LOGIN,
                ARD_TEXT(alpha), InterSemiBold, 12.0f);

            // Identifiant de build en pied de page
            DrawFontText(dl, InterMedium, 10.0f, pos + ImVec2(Px(17.0f), Px(243.0f)),
                ARD_TEXT_MUTED(alpha), (std::string(ARD_LBL_BUILD_VER) + ": " + g_BuildName).c_str());

            if (access || enter) {
                if (std::strlen(g_Settings.sz_Username) > 0) {
                    std::string key = g_Settings.sz_Username;
                    std::string msg;
                    bool ok = AuthSystem::Authenticate(key, msg);
                    if (ok) {
                        AuthSystem::SaveKey(key);
                        g_Settings.i_LoginStage = 2;
                        s_StageReadyAt = ImGui::GetTime() + 1.0;
                        LoaderNotification::Show(ARD_TITLE_SUCCESS, ARD_TXT_WELCOME, 1.5f);
                        s_FormAlpha = 0.0f;
                        s_ErrorAlpha = 0.0f;
                    }
                } else {
                    LoaderNotification::Show(ARD_TITLE_ERROR, ARD_TXT_USER_MISSING, 2.5f);
                }
            }
        } else {
            // Tableau de bord produits
            s_FormAlpha = 0.0f;
            s_DashboardAlpha = ImLerp(s_DashboardAlpha, 1.0f, ImMin(1.0f, dt * 7.5f));
            const bool busy = stage == 2 || stage == 4;
            const int selectedProduct = DrawInjectDashboard(dl, pos, size, s_DashboardAlpha, busy);

            if (selectedProduct == 0) {
                g_Settings.i_LoginStage = 4;
                s_StageReadyAt = ImGui::GetTime() + 3.0;
                LoaderNotification::Show(ARD_TITLE_LOADING, ARD_TXT_LOADING_MENU, 3.0f);
            } else if (selectedProduct == 1) {
                // Ardium Cleaner
                HardwareCleaner::ExecuteAsync([](bool success, int filesRemoved) {
                    if (success) {
                        std::string msg = std::string(ARD_TXT_CLEAN_DONE) + " " + std::to_string(filesRemoved) + " files purged.";
                        LoaderNotification::Show(ARD_TITLE_SUCCESS, msg.c_str(), 4.0f);
                    } else {
                        LoaderNotification::Show(ARD_TITLE_ERROR, ARD_TXT_CLEAN_FAIL, 3.0f);
                    }
                });
            } else if (selectedProduct == 2) {
                // Ardium Spoofer
                std::thread([]() {
                    LoaderNotification::Show(ARD_TITLE_SPOOFER, ARD_TXT_SPOOF_MAP, 3.0f);
                    if (!IsUserAdmin()) {
                        LoaderNotification::Show(ARD_TITLE_ERROR, ARD_TXT_ADMIN_NEEDED, 4.0f);
                        return;
                    }
                    int res = MapDriver(false);
                    if (res == 0) {
                        LoaderNotification::Show(ARD_TITLE_SUCCESS, ARD_TXT_SPOOF_OK, 4.0f);
                    } else {
                        LoaderNotification::Show(ARD_TITLE_ERROR, ARD_TXT_SPOOF_FAIL, 4.0f);
                    }
                }).detach();
            }

            if (busy && ImGui::GetTime() >= s_StageReadyAt) {
                if (stage == 2) {
                    g_Settings.i_LoginStage = 3;
                } else if (stage == 4) {
                    g_Settings.i_LoginStage = 3;
                    LoaderNotification::Show(ARD_TITLE_SUCCESS, ARD_TXT_MENU_LOADED, 4.0f);
                }
            }
        }

        // Bordure et coins par-dessus toute la composition
        DrawWindowBorderAndCorners(dl, pos, size, cornerRadius, panelAlpha, (stage <= 1 ? s_FormAlpha : s_DashboardAlpha));

        // Boutons reduire et fermer par-dessus tout
        DrawWindowControls(dl, pos, size, panelAlpha);

        LoaderNotification::Draw(pos, size);
        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar(3);

        return true;
    }
}

namespace Menu {
    bool IsAnyWindowOpen() {
        return true;
    }

    void Render() {
        static bool s_StyleApplied = false;
        if (!s_StyleApplied) {
            s_StyleApplied = true;
            ImGuiStyle* Style = &ImGui::GetStyle();
            Style->WindowRounding   = 5.0f;
            Style->WindowBorderSize = 0.0f;
            Style->WindowPadding    = ImVec2(0, 0);
            Style->WindowShadowSize = 0;
            Style->ScrollbarSize    = 4.0f;

            Style->Colors[ImGuiCol_WindowBg]        = ImColor(ARD_BG(120));
            Style->Colors[ImGuiCol_Border]          = ImColor(ARD_BORDER(140));
            Style->Colors[ImGuiCol_Text]            = ImColor(ARD_TEXT(217));
            Style->Colors[ImGuiCol_TextDisabled]    = ImColor(ARD_TEXT_MUTED(190));
            Style->Colors[ImGuiCol_TextSelectedBg]  = ImColor(Ardium::kAccentSoft);
            Style->Colors[ImGuiCol_FrameBg]         = ImColor(ARD_SURFACE(130));
            Style->Colors[ImGuiCol_FrameBgHovered]  = ImColor(ARD_SURFACE_HI(160));
            Style->Colors[ImGuiCol_FrameBgActive]   = ImColor(ARD_SURFACE_HI(180));
            Style->Colors[ImGuiCol_CheckMark]       = ImColor(Ardium::kAccentFull);
        }

        RenderLoginFlow();
    }
}
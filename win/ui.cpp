#include "ui.h"
#include "utils.h"
#include <string>
#include <windows.h>

static ImFont* fontLarge = nullptr;
static ImFont* fontMedium = nullptr;
static ImFont* fontNormal = nullptr;
static ImFont* fontSmall = nullptr;

void SetupImGuiStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    colors[ImGuiCol_WindowBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.98f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    colors[ImGuiCol_Border] = ImVec4(0.30f, 0.30f, 0.30f, 0.50f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.35f, 0.35f, 0.35f, 1.00f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(1.00f, 0.27f, 0.35f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(1.00f, 0.27f, 0.35f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(1.00f, 0.40f, 0.50f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);
    colors[ImGuiCol_Header] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.35f, 0.35f, 0.35f, 1.00f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.45f, 0.45f, 0.45f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.30f, 0.30f, 0.30f, 0.50f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.50f, 0.50f, 0.50f, 0.50f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.70f, 0.70f, 0.70f, 0.50f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.30f, 0.30f, 0.30f, 0.50f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.50f, 0.50f, 0.50f, 0.50f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.70f, 0.70f, 0.70f, 0.50f);
    colors[ImGuiCol_Tab] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
    colors[ImGuiCol_TabActive] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    colors[ImGuiCol_Text] = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);

    style.WindowRounding = 12.0f;
    style.ChildRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.GrabRounding = 4.0f;
    style.PopupRounding = 8.0f;
    style.ScrollbarRounding = 6.0f;
    style.TabRounding = 6.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;
    style.PopupBorderSize = 1.0f;
    style.WindowPadding = ImVec2(20.0f, 20.0f);
    style.FramePadding = ImVec2(12.0f, 8.0f);
    style.ItemSpacing = ImVec2(12.0f, 8.0f);
    style.ItemInnerSpacing = ImVec2(8.0f, 6.0f);
    style.TouchExtraPadding = ImVec2(0.0f, 0.0f);
    style.IndentSpacing = 25.0f;
    style.ScrollbarSize = 14.0f;
    style.GrabMinSize = 12.0f;
    style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
    style.SelectableTextAlign = ImVec2(0.0f, 0.0f);
}

void LoadFonts() {
    ImGuiIO& io = ImGui::GetIO();
    
    ImFontConfig config;
    config.OversampleH = 3;
    config.OversampleV = 1;
    config.PixelSnapH = false;
    
    const ImWchar* ranges = io.Fonts->GetGlyphRangesCyrillic();
    
    wchar_t winPath[MAX_PATH];
    UINT result = GetWindowsDirectoryW(winPath, MAX_PATH);
    if (result == 0 || result >= MAX_PATH) {
        wcscpy_s(winPath, MAX_PATH, L"C:\\Windows");
    }
    
    std::wstring arialPathW = std::wstring(winPath) + L"\\Fonts\\arial.ttf";
    std::wstring calibriPathW = std::wstring(winPath) + L"\\Fonts\\calibri.ttf";
    std::wstring segoeuiPathW = std::wstring(winPath) + L"\\Fonts\\segoeui.ttf";
    
    char arialPath[MAX_PATH * 2];
    char calibriPath[MAX_PATH * 2];
    char segoeuiPath[MAX_PATH * 2];
    WideCharToMultiByte(CP_ACP, 0, arialPathW.c_str(), -1, arialPath, MAX_PATH * 2, nullptr, nullptr);
    WideCharToMultiByte(CP_ACP, 0, calibriPathW.c_str(), -1, calibriPath, MAX_PATH * 2, nullptr, nullptr);
    WideCharToMultiByte(CP_ACP, 0, segoeuiPathW.c_str(), -1, segoeuiPath, MAX_PATH * 2, nullptr, nullptr);
    
    fontLarge = io.Fonts->AddFontFromFileTTF(arialPath, 48.0f, &config, ranges);
    fontMedium = io.Fonts->AddFontFromFileTTF(arialPath, 32.0f, &config, ranges);
    fontNormal = io.Fonts->AddFontFromFileTTF(arialPath, 24.0f, &config, ranges);
    fontSmall = io.Fonts->AddFontFromFileTTF(arialPath, 20.0f, &config, ranges);
    
    if (!fontLarge) fontLarge = io.Fonts->AddFontFromFileTTF(calibriPath, 48.0f, &config, ranges);
    if (!fontMedium) fontMedium = io.Fonts->AddFontFromFileTTF(calibriPath, 32.0f, &config, ranges);
    if (!fontNormal) fontNormal = io.Fonts->AddFontFromFileTTF(calibriPath, 24.0f, &config, ranges);
    if (!fontSmall) fontSmall = io.Fonts->AddFontFromFileTTF(calibriPath, 20.0f, &config, ranges);
    
    if (!fontLarge) fontLarge = io.Fonts->AddFontFromFileTTF(segoeuiPath, 48.0f, &config, ranges);
    if (!fontMedium) fontMedium = io.Fonts->AddFontFromFileTTF(segoeuiPath, 32.0f, &config, ranges);
    if (!fontNormal) fontNormal = io.Fonts->AddFontFromFileTTF(segoeuiPath, 24.0f, &config, ranges);
    if (!fontSmall) fontSmall = io.Fonts->AddFontFromFileTTF(segoeuiPath, 20.0f, &config, ranges);
    
    if (!fontLarge) fontLarge = fontMedium;
    if (!fontMedium) fontMedium = fontLarge;
    if (!fontNormal) fontNormal = fontMedium;
    if (!fontSmall) fontSmall = fontNormal;
    
    if (!fontLarge && !fontMedium && !fontNormal && !fontSmall) {
        ImFontConfig defaultConfig;
        defaultConfig.OversampleH = 3;
        defaultConfig.OversampleV = 1;
        ImFont* defaultFont = io.Fonts->AddFontDefault(&defaultConfig);
        fontLarge = fontMedium = fontNormal = fontSmall = defaultFont;
    }
}

void RenderUI(int screenWidth, int screenHeight) {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2((float)screenWidth, (float)screenHeight));
    ImGui::SetNextWindowBgAlpha(1.0f);
    
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | 
                                   ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | 
                                   ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoCollapse |
                                   ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNav;

    ImGui::Begin("LockScreen", nullptr, window_flags);

    float panelWidth = screenWidth * 0.7f;
    float panelHeight = screenHeight * 0.55f;
    ImVec2 panelPos((screenWidth - panelWidth) * 0.5f, (screenHeight - panelHeight) * 0.35f);
    
    ImGui::SetCursorPos(panelPos);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.12f, 0.12f, 0.12f, 0.95f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 20.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 2.0f);
    ImGui::BeginChild("MainPanel", ImVec2(panelWidth, panelHeight), true, ImGuiWindowFlags_NoScrollbar);
    
    float contentWidth = ImGui::GetContentRegionAvail().x;
    
    ImGui::PushFont(fontLarge);
    const char* titleUTF8 = u8"ДОСТУП ЗАБЛОКИРОВАН";
    ImVec2 titleSize = ImGui::CalcTextSize(titleUTF8);
    ImGui::SetCursorPosX((contentWidth - titleSize.x) * 0.5f);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.27f, 0.35f, 1.0f));
    ImGui::TextUnformatted(titleUTF8);
    ImGui::PopStyleColor();
    ImGui::PopFont();
    
    ImGui::Spacing();
    ImGui::Spacing();
    
    ImGui::PushFont(fontMedium);
    const char* subtitleUTF8 = u8"[!] СИСТЕМА ЗАЩИЩЕНА [!]";
    ImVec2 subtitleSize = ImGui::CalcTextSize(subtitleUTF8);
    ImGui::SetCursorPosX((contentWidth - subtitleSize.x) * 0.5f);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.84f, 0.24f, 1.0f));
    ImGui::TextUnformatted(subtitleUTF8);
    ImGui::PopStyleColor();
    ImGui::PopFont();
    
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();
    
    ImGui::Separator();
    ImGui::Spacing();
    ImGui::Spacing();
    
    ImGui::PushFont(fontNormal);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.95f, 0.98f, 1.0f));
    ImGui::PushTextWrapPos(contentWidth - 40.0f);
    ImGui::SetCursorPosX(20.0f);
    const char* descUTF8 = u8"Все функции клавиатуры и мыши временно отключены.\nРабочий стол недоступен.";
    ImGui::TextWrapped("%s", descUTF8);
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
    ImGui::PopFont();
    
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();
    
    ImGui::PushFont(fontSmall);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.96f, 0.51f, 1.0f));
    ImGui::PushTextWrapPos(contentWidth - 40.0f);
    ImGui::SetCursorPosX(20.0f);
    const char* infoUTF8 = u8"Для восстановления доступа обратитесь к преподавателю или введите соответствующий код разблокировки.";
    ImGui::TextWrapped("%s", infoUTF8);
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
    ImGui::PopFont();
    
    ImGui::EndChild();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor();

    ImGui::End();
}


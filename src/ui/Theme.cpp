#include "Theme.h"
#include <algorithm>
#include <filesystem>

static ImVec4 g_Bar;

static ImVec4 Solid(Color c, float a = 1.0f) { return ImVec4(c.r, c.g, c.b, a); }
static float  Brightness(Color c)            { return (c.r + c.g + c.b) / 3.0f; }

// factor < 1 = darker, > 1 = lighter. Weaker on bright colors, so light themes don't get dirty.
static ImVec4 Shade(Color c, float factor)
{
    if (Brightness(c) > 0.5f) factor = 1.0f + (factor - 1.0f) * 0.3f;
    return ImVec4(std::min(c.r * factor, 1.0f), std::min(c.g * factor, 1.0f), std::min(c.b * factor, 1.0f), 1.0f);
}

void Theme::LoadFont()
{
    ImGuiIO& io = ImGui::GetIO();
    const char* path = "Resources/fonts/Inter-Regular.ttf";   // the font Blender uses. Any .ttf works.
    std::error_code error;
    if (std::filesystem::exists(path, error)) io.Fonts->AddFontFromFileTTF(path);
    else                                      io.Fonts->AddFontDefault();
}

void Theme::Apply(const UiStyle& u, float dpi)
{
    ImGuiStyle& s = ImGui::GetStyle();
    s = ImGuiStyle();

    //Sizes 
    s.WindowPadding     = ImVec2(u.spacing * 2.0f, u.spacing * 2.0f);
    s.FramePadding      = ImVec2(u.spacing * 2.0f, u.spacing);
    s.ItemSpacing       = ImVec2(u.spacing * 1.5f, u.spacing);
    s.ItemInnerSpacing  = ImVec2(5, 4);
    s.IndentSpacing     = 16;
    s.ScrollbarSize     = 11;
    s.GrabMinSize       = 8;
    s.WindowRounding    = u.rounding;
    s.ChildRounding     = u.rounding;
    s.FrameRounding     = u.rounding;
    s.PopupRounding     = u.rounding;
    s.TabRounding       = u.rounding;
    s.GrabRounding      = u.rounding;
    s.ScrollbarRounding = 6;
    s.WindowBorderSize  = 0;
    s.ChildBorderSize   = 0;
    s.PopupBorderSize   = 1;
    s.TabBarBorderSize  = 0;
    s.DockingSeparatorSize = 3;
    s.WindowMenuButtonPosition = ImGuiDir_None;

    //  Colors: everything is made from the four in UiStyle 
    const ImVec4 none(0, 0, 0, 0);
    const ImVec4 accent = Solid(u.accent), panel = Solid(u.panel), field = Solid(u.field), text = Solid(u.text);
    ImVec4 faded = text;
    faded.w = 0.55f;
    g_Bar = Shade(u.panel, 0.5f);

    ImVec4* c = s.Colors;
    c[ImGuiCol_Text]                      = text;
    c[ImGuiCol_TextDisabled]              = faded;
    c[ImGuiCol_WindowBg]                  = panel;
    c[ImGuiCol_ChildBg]                   = none;
    c[ImGuiCol_PopupBg]                   = g_Bar;
    c[ImGuiCol_MenuBarBg]                 = g_Bar;
    c[ImGuiCol_Border]                    = Shade(u.panel, 1.35f);
    c[ImGuiCol_FrameBg]                   = field;
    c[ImGuiCol_FrameBgHovered]            = Shade(u.field, 1.2f);
    c[ImGuiCol_FrameBgActive]             = Shade(u.field, 0.4f);
    c[ImGuiCol_Button]                    = field;
    c[ImGuiCol_ButtonHovered]             = Shade(u.field, 1.2f);
    c[ImGuiCol_ButtonActive]              = accent;
    c[ImGuiCol_CheckMark]                 = text;
    c[ImGuiCol_SliderGrab]                = accent;
    c[ImGuiCol_SliderGrabActive]          = Shade(u.accent, 1.35f);
    c[ImGuiCol_Header]                    = Shade(u.panel, 1.27f);
    c[ImGuiCol_HeaderHovered]             = Solid(u.accent, 0.75f);
    c[ImGuiCol_HeaderActive]              = accent;
    c[ImGuiCol_TitleBg]                   = Shade(u.panel, 0.6f);
    c[ImGuiCol_TitleBgActive]             = Shade(u.panel, 0.6f);
    c[ImGuiCol_TitleBgCollapsed]          = Shade(u.panel, 0.6f);
    c[ImGuiCol_Tab]                       = Shade(u.panel, 0.6f);
    c[ImGuiCol_TabHovered]                = Shade(u.panel, 1.48f);
    c[ImGuiCol_TabSelected]               = panel;
    c[ImGuiCol_TabSelectedOverline]       = none;
    c[ImGuiCol_TabDimmed]                 = Shade(u.panel, 0.6f);
    c[ImGuiCol_TabDimmedSelected]         = panel;
    c[ImGuiCol_TabDimmedSelectedOverline] = none;
    c[ImGuiCol_ScrollbarBg]               = none;
    c[ImGuiCol_ScrollbarGrab]             = field;
    c[ImGuiCol_ScrollbarGrabHovered]      = Shade(u.field, 1.3f);
    c[ImGuiCol_ScrollbarGrabActive]       = Shade(u.field, 1.55f);
    c[ImGuiCol_Separator]                 = Shade(u.panel, 0.45f);
    c[ImGuiCol_SeparatorHovered]          = accent;
    c[ImGuiCol_SeparatorActive]           = accent;
    c[ImGuiCol_ResizeGrip]                = none;
    c[ImGuiCol_ResizeGripHovered]         = Solid(u.accent, 0.6f);
    c[ImGuiCol_ResizeGripActive]          = accent;
    c[ImGuiCol_DockingPreview]            = Solid(u.accent, 0.6f);
    c[ImGuiCol_DockingEmptyBg]            = none;
    c[ImGuiCol_TableRowBg]                = none;
    c[ImGuiCol_TableRowBgAlt]             = ImVec4(1, 1, 1, 0.025f);
    c[ImGuiCol_TextSelectedBg]            = accent;
    c[ImGuiCol_NavCursor]                 = accent;

    s.ScaleAllSizes(dpi);
    s.FontSizeBase = u.fontSize;
    s.FontScaleDpi = dpi;
}

ImU32 Theme::Accent()  { return ImGui::ColorConvertFloat4ToU32(ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]); }
ImU32 Theme::Bar()     { return ImGui::ColorConvertFloat4ToU32(g_Bar); }
ImU32 Theme::Panel()   { return ImGui::ColorConvertFloat4ToU32(ImGui::GetStyle().Colors[ImGuiCol_TabSelected]); }
ImU32 Theme::Field()   { return ImGui::ColorConvertFloat4ToU32(ImGui::GetStyle().Colors[ImGuiCol_Button]); }
ImU32 Theme::Text()    { return ImGui::ColorConvertFloat4ToU32(ImGui::GetStyle().Colors[ImGuiCol_Text]); }
ImU32 Theme::TextDim() { return ImGui::ColorConvertFloat4ToU32(ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]); }

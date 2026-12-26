#include "cpp_client_de.h"
#include "shogo_enemy_menu.h"
#include "shogo_enemy_ai.h"
#include "TextHelper.h"
#include "ClientRes.h"
#include "RiotMenu.h"
#include <cstdio>

namespace {
using namespace shogo::enemy;
int readSetting(CClientDE *client, shogo::enemy::Setting key)
{
    const auto &c = controls[key];
    auto v = client->GetConsoleVar(const_cast<char *>(c.key));
    return v ? value(key, client->GetVarValueFloat(v)) : c.initial;
}

void saveSetting(CClientDE *client, shogo::enemy::Setting key, int n)
{
    char command[64];
    snprintf(command, sizeof command, "+%s %d", controls[key].key, n);
    client->RunConsoleString(command);
}
}

// Presets show their values for comparison. Only Mode and Back take input.
void CEnemyMenu::Up()
{
    if (!editable && m_nSelection == m_nGenericItems - 1) Home();
    else CBaseMenu::Up();
}

void CEnemyMenu::Down()
{
    if (!editable && m_nSelection == shogo::enemy::Preset) End();
    else CBaseMenu::Down();
}

void CEnemyMenu::Return()
{
    if (m_nSelection == m_nGenericItems - 1) Esc();
    else change(m_nSelection == shogo::enemy::Count ? 0 : 1);
}

void CEnemyMenu::change(int delta)
{
    using namespace shogo::enemy;
    if (m_nSelection == m_nGenericItems - 1) return;
    if (!editable && m_nSelection != Preset) return;
    if (m_nSelection == Count) {
        if (delta != 0) return;  // Only Enter resets the saved controls.
        for (int i = Earliest; i < Count; ++i)
            saveSetting(m_pClientDE, shogo::enemy::Setting(i), controls[i].initial);
    } else {
        shogo::enemy::Setting key = shogo::enemy::Setting(m_nSelection);
        const auto &c = controls[key];
        int n = readSetting(m_pClientDE, key) + delta * c.step;
        bool wrap = key == Preset || key == Critical;
        if (n < c.low) n = wrap ? c.high : c.low;
        if (n > c.high) n = wrap ? c.low : c.high;
        saveSetting(m_pClientDE, key, n);
        if (key == Earliest && n > readSetting(m_pClientDE, Latest)) saveSetting(m_pClientDE, Latest, n);
        if (key == Latest && n < readSetting(m_pClientDE, Earliest)) saveSetting(m_pClientDE, Earliest, n);
    }
    UnloadSurfaces();
    LoadSurfaces();
    CheckSelectionOffMenuBottom();
    if (!delta) PlayReturnSound();
    else if (delta > 0) PlayRightSound();
    else PlayLeftSound();
}

DBOOL CEnemyMenu::LoadSurfaces()
{
    using namespace shogo::enemy;
    auto s = settings([&](shogo::enemy::Setting k) { return readSetting(m_pClientDE, k); });
    const char *names[] = {"classic", "balanced", "custom"};
    char lines[Count + 2][64] = {};
    int rows = 0;
    snprintf(lines[rows++], 64, "mode   %s", names[s.mode]);
    editable = s.mode == Custom;
    snprintf(lines[rows++], 64, "min reaction   %d ms", s.earliest);
    snprintf(lines[rows++], 64, "max reaction   %d ms", s.latest);
    snprintf(lines[rows++], 64, "aim spread   %d%%", s.spread);
    snprintf(lines[rows++], 64, "damage   %d%%", s.damage);
    snprintf(lines[rows++], 64, "critical hits   %s", s.critical ? "on" : "off");
    if (editable) snprintf(lines[rows++], 64, "reset custom");
    snprintf(lines[rows++], 64, "back");
    bool small = m_szScreen.cx < 512 || m_szScreen.cy < 320;
    CBitmapFont* normal = small ? static_cast<CBitmapFont*>(m_pRiotMenu->GetFont12n()) : m_pRiotMenu->GetFont18n();
    CBitmapFont* selected = small ? static_cast<CBitmapFont*>(m_pRiotMenu->GetFont12s()) : m_pRiotMenu->GetFont18s();
    m_hMenuTitle = CTextHelper::CreateSurfaceFromString(m_pClientDE, normal, "enemy ai", IDS_MENUREPLACEMENTFONT);
    for (int i = 0; i < rows; ++i) {
        auto &row = m_GenericItem[i];
        row.hMenuItem = CTextHelper::CreateSurfaceFromString(m_pClientDE, normal, lines[i], IDS_MENUREPLACEMENTFONT);
        row.hMenuItemSelected = CTextHelper::CreateSurfaceFromString(m_pClientDE, selected, lines[i], IDS_MENUREPLACEMENTFONT);
        if (!row.hMenuItem || !row.hMenuItemSelected) {
            UnloadSurfaces();
            return DFALSE;
        }
        m_pClientDE->GetSurfaceDims(row.hMenuItem, &row.szMenuItem.cx, &row.szMenuItem.cy);
        if (!editable && i >= Earliest && i <= Critical) {
            // Tint once when building the row, retaining the bitmap font's soft edges.
            for (DDWORD y = 0; y < row.szMenuItem.cy; ++y) {
                for (DDWORD x = 0; x < row.szMenuItem.cx; ++x) {
                    HDECOLOR pixel = 0;
                    m_pClientDE->GetPixel(row.hMenuItem, x, y, &pixel);
                    if (!pixel) continue;
                    auto dim = SETRGB(GETR(pixel) * 2 / 3, GETG(pixel) * 2 / 3, GETB(pixel) * 2 / 3);
                    m_pClientDE->SetPixel(row.hMenuItem, x, y, dim);
                }
            }
        }
    }
    // Reserve room for four-digit delays so cycling presets keeps labels aligned.
    m_GenericItem[Latest].szMenuItem.cx = small ? 220 : 340;
    return CBaseMenu::LoadSurfaces();
}

void CEnemyMenu::PostCalculateMenuDims()
{
    // Keep Mode and the values stationary when Reset Custom appears.
    if (!editable) {
        int offset = (int(m_GenericItem[0].szMenuItem.cy) + m_nMenuSpacing) / 2;
        if (m_nMenuY - offset >= GetMenuAreaTop()) m_nMenuY -= offset;
    }
}

void CEnemyMenu::UnloadSurfaces()
{
    for (auto &row : m_GenericItem) {
        if (row.hMenuItem) m_pClientDE->DeleteSurface(row.hMenuItem);
        if (row.hMenuItemSelected) m_pClientDE->DeleteSurface(row.hMenuItemSelected);
        row = GENERIC_ITEM();
    }
    if (m_hMenuTitle) m_pClientDE->DeleteSurface(m_hMenuTitle);
    m_hMenuTitle = DNULL;
    CBaseMenu::UnloadSurfaces();
}

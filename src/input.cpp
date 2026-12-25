// The mouse and keys: the tile under the mouse from our camera, zoom, the menu, screenshots.
#include "gfx.h"
#include <algorithm>
#include <cmath>

static WNDPROC s_game;

// ---------------------------------------------------------------- the tile under the mouse
// The game takes the tile from the mouse's place in the view: the first tile in sight + x / 32, and keeps that x / 32 (at
// +0xec, +0xf0) for the click to add again. So it gets a place whose tile is ours, and the right numbers afterwards.
typedef int(__thiscall* mouse_t)(char*, int, int);
static mouse_t o_mouse, o_mouse2;
static int pick(mouse_t orig, char* adv, int x, int y)
{
	static bool inside;
	const auto w = scene_latest();
	const char* dlg = *(char**)(adv + 0x44);
	float px, py;
	if (inside || !cfg.on || !g_map_shown || !w || !dlg || x < w->rx || y < w->ry || x >= w->rx + w->rw || y >= w->ry + w->rh ||
	    !(scene_hit(*w, hd_camera(), (x - w->rx + .5f) / w->rw, (y - w->ry + .5f) / w->rh, px, py) || // a thing: the tile that pixel is on in the game's own picture
	      camera_pick(hd_camera(), w->map->land[w->z], (x - w->rx + .5f) / w->rw, (y - w->ry + .5f) / w->rh, px, py))) return orig(adv, x, y);
	uint16_t &ex = *(uint16_t*)(adv + 0xe4), &ey = *(uint16_t*)(adv + 0xe6);
	const uint16_t ox = ex, oy = ey;
	const int X = (int16_t)(ox << 6) >> 6, Y = (int16_t)(oy << 6) >> 6;
	const int tx = std::clamp((int)floorf(px / 32), -20, w->map->w + 20), ty = std::clamp((int)floorf(py / 32), -20, w->map->h + 20);
	const int dx = tx - X, dy = ty - Y, k = std::clamp(dx, 1, w->rw / 32 - 1), m = std::clamp(dy, 1, w->rh / 32 - 1);
	int &cx = *(int*)(adv + 0xec), &cy = *(int*)(adv + 0xf0);
	const bool same = cx == dx && cy == dy;
	cx = same ? k : -1, cy = same ? m : -1;
	ex = (ox & ~0x3ff) | ((X + dx - k) & 0x3ff), ey = (oy & ~0x3ff) | ((Y + dy - m) & 0x3ff);
	inside = true;
	const int r = orig(adv, k * 32 + 16, m * 32 + 16);
	inside = false;
	ex = ox, ey = oy, cx = dx, cy = dy;
	return r;
}
static int __fastcall h_mouse(char* adv, int, int x, int y) { return pick(o_mouse, adv, x, y); }   // the player's turn
static int __fastcall h_mouse2(char* adv, int, int x, int y) { return pick(o_mouse2, adv, x, y); } // another's

// ---------------------------------------------------------------- messages
static void screenshot()
{
	CreateDirectoryA((g_dir + "Screenshots").c_str(), nullptr);
	char p[MAX_PATH];
	for (int i = 0; i < 10000; i++) {
		sprintf_s(p, "%sScreenshots\\hd%04d.png", g_dir.c_str(), i);
		if (GetFileAttributesA(p) == INVALID_FILE_ATTRIBUTES) { gfx_dump(p, 0, false); return; }
	}
}
static bool over_map(HWND h, LPARAM l, bool screen)
{
	POINT p = { (short)LOWORD(l), (short)HIWORD(l) };
	RECT r;
	if (screen && !g_test) ScreenToClient(h, &p);
	const auto w = scene_latest();
	if (!g_map_shown || !w || !GetClientRect(h, &r) || r.right < 1 || r.bottom < 1) return false;
	const float x = (float)p.x / r.right, y = (float)p.y / r.bottom;
	return picture_is_map(x, y);
}
static LRESULT CALLBACK message(HWND h, UINT m, WPARAM w, LPARAM l)
{
	if (m == WM_KEYDOWN && w == 'O' && GetKeyState(VK_CONTROL) < 0 && !(l >> 30 & 1)) {
		if (GetKeyState(VK_SHIFT) < 0) cfg.on = !cfg.on, config_save(); // (the map changes when the game next draws it)
		else menu_open(!g_menu);
		return 0;
	}
	if (m == WM_KEYDOWN && w == VK_F11) { if (!(l >> 30 & 1)) screenshot(); return 0; }
	if (g_menu) {
		LPARAM q = l;
		if (RECT r; m >= WM_MOUSEFIRST && m <= WM_MOUSELAST && m != WM_MOUSEWHEEL && GetClientRect(h, &r) && r.right > 0 && r.bottom > 0)
			q = MAKELPARAM((short)LOWORD(l) * g_out_w / r.right, (short)HIWORD(l) * g_out_h / r.bottom);
		if (menu_message(m, w, q)) return 0;
	}
	if (RECT r; m == WM_MOUSEMOVE && GetClientRect(h, &r) && r.right > 0 && r.bottom > 0) g_mouse_u = (float)(short)LOWORD(l) / r.right, g_mouse_v = (float)(short)HIWORD(l) / r.bottom;
	if (RECT r; g_town_shown && m >= WM_MOUSEFIRST && m <= WM_MOUSELAST && m != WM_MOUSEWHEEL && GetClientRect(h, &r) && r.right > 0 && r.bottom > 0) {
		const auto f = scene_latest();
		if (f && f->rw > 0 && f->rh > 0) {
			int x = (short)LOWORD(l) * f->rw / r.right, y = (short)HIWORD(l) * f->rh / r.bottom;
			if (town_mouse(x, y)) l = MAKELPARAM((x * r.right + f->rw / 2) / f->rw, (y * r.bottom + f->rh / 2) / f->rh);
		}
	}
	if (RECT r; g_battle_shown && m >= WM_MOUSEFIRST && m <= WM_MOUSELAST && GetClientRect(h, &r) && r.right > 0 && r.bottom > 0) {
		const auto f = scene_latest();
		if (f && f->rw > 0 && f->rh > 0) {
			int x = (short)LOWORD(l) * f->rw / r.right, y = (short)HIWORD(l) * f->rh / r.bottom;
			if (battle_drag(m, w, x, y)) return 0;
			if (m != WM_MOUSEWHEEL && battle_mouse(x, y)) l = MAKELPARAM((x * r.right + f->rw / 2) / f->rw, (y * r.bottom + f->rh / 2) / f->rh);
		}
	}
	if (m == WM_MOUSEWHEEL && cfg.on && over_map(h, l, true)) { // over the map: zoom
		cfg.zoom = std::clamp(cfg.zoom * powf(1.12f, (short)HIWORD(w) / 120.f), .6f, 3.f);
		return 0;
	}
	if (m == WM_ERASEBKGND) return 1;
	return CallWindowProcA(s_game, h, m, w, l);
}

void input_init(bool known) // (the game's thread, with its window and the other mods' hooks there)
{
	s_game = (WNDPROC)SetWindowLongA(g_hwnd, GWL_WNDPROC, (LONG)message);
	if (!known) return;
	if (!(o_mouse = (mouse_t)hook_over(0x40e2c0, h_mouse)) || !(o_mouse2 = (mouse_t)hook_over(0x40de10, h_mouse2))) logf("the mouse functions are not the ones I know");
}

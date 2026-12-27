// The settings menu (Ctrl+O): Dear ImGui over the finished picture, made from the table OPTS. The game's thread feeds it
// the window's messages, the renderer's draws it: one lock around both.
#include "gfx.h"
#include "rt.h"
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include <algorithm>
#include <mutex>

bool g_menu;
static std::mutex s_mx;
static bool s_ready;
static float s_ui = 1;
static POINT s_mouse;

static ImGuiKey key_of(WPARAM w)
{
	switch (w) {
	case VK_TAB: return ImGuiKey_Tab; case VK_LEFT: return ImGuiKey_LeftArrow; case VK_RIGHT: return ImGuiKey_RightArrow;
	case VK_UP: return ImGuiKey_UpArrow; case VK_DOWN: return ImGuiKey_DownArrow; case VK_RETURN: return ImGuiKey_Enter;
	case VK_BACK: return ImGuiKey_Backspace; case VK_DELETE: return ImGuiKey_Delete; case VK_HOME: return ImGuiKey_Home;
	case VK_END: return ImGuiKey_End; case VK_SPACE: return ImGuiKey_Space;
	}
	return ImGuiKey_None;
}

bool menu_message(UINT m, WPARAM w, LPARAM l) // (the game's thread) true: it was ours
{
	if (!g_menu) return false;
	std::lock_guard<std::mutex> k(s_mx);
	if (!s_ready) return m >= WM_KEYFIRST && m <= WM_MOUSELAST;
	ImGuiIO& io = ImGui::GetIO();
	switch (m) {
	case WM_MOUSEMOVE: s_mouse = { (short)LOWORD(l), (short)HIWORD(l) }; return true;
	case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK: s_mouse = { (short)LOWORD(l), (short)HIWORD(l) }; io.AddMousePosEvent((float)s_mouse.x, (float)s_mouse.y); io.AddMouseButtonEvent(0, true); return true;
	case WM_LBUTTONUP: io.AddMouseButtonEvent(0, false); return true;
	case WM_MOUSEWHEEL: io.AddMouseWheelEvent(0, (short)HIWORD(w) / 120.f); return true;
	case WM_KEYDOWN: case WM_KEYUP:
		if (m == WM_KEYDOWN && w == VK_ESCAPE) { menu_open(false); return true; }
		if (w == VK_CONTROL) io.AddKeyEvent(ImGuiMod_Ctrl, m == WM_KEYDOWN);
		if (ImGuiKey i = key_of(w)) io.AddKeyEvent(i, m == WM_KEYDOWN);
		return true;
	case WM_CHAR: io.AddInputCharacter((unsigned)w); return true;
	}
	return m >= WM_KEYFIRST && m <= WM_MOUSELAST;
}

void menu_open(bool on)
{
	if (g_menu && !on) config_save();
	g_menu = on;
}

static void init(int h)
{
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.IniFilename = nullptr;
	io.BackendFlags |= ImGuiBackendFlags_HasMouseCursors;
	s_ui = std::clamp(h / 1080.f, 1.f, 4.f);
	char font[MAX_PATH];
	GetWindowsDirectoryA(font, MAX_PATH);
	strcat_s(font, "\\Fonts\\segoeui.ttf");
	if (GetFileAttributesA(font) == INVALID_FILE_ATTRIBUTES || !io.Fonts->AddFontFromFileTTF(font, 18 * s_ui)) {
		ImFontConfig fc;
		fc.SizePixels = 13 * s_ui;
		io.Fonts->AddFontDefault(&fc);
	}
	ImGui::StyleColorsDark();
	ImGuiStyle& st = ImGui::GetStyle();
	st.WindowRounding = st.FrameRounding = st.GrabRounding = st.TabRounding = 4;
	st.Colors[ImGuiCol_WindowBg].w = .94f;
	st.ScaleAllSizes(s_ui);
	ImGui_ImplOpenGL3_Init("#version 460 core");
}

static void labels(const World& f, int w, int h)
{
	ImDrawList* d = ImGui::GetBackgroundDrawList();
	const Camera& c = hd_camera();
	for (const Label& l : f.battle->labels) {
		float u, v, far_;
		if (!camera_project(c, l.x, l.y, 0, u, v, far_)) continue;
		const float size = std::clamp(15.f * h / 996 * c.dist / far_, 11.f, 60.f), X = floorf(u * w), Y = floorf(v * h);
		char t[16];
		sprintf_s(t, "%d", l.n);
		const ImVec2 e = ImGui::GetFont()->CalcTextSizeA(size, 1e9f, 0, t);
		const float a = std::max(floorf(e.x / 2 + size * .4f), size * .95f), b = floorf(size * .56f), k = std::max(size / 14, 1.f);
		bool seen = true;
		for (int i = 0; i < 4 && seen; i++) seen = picture_is_map((X + (i & 1 ? a : -a)) / w, (Y + (i & 2 ? b : -b)) / h);
		if (!seen) continue;
		const ImU32 col = (l.col & 0xffffff) | 0xe0000000;
		d->AddRectFilled(ImVec2(X - a - k, Y - b - k), ImVec2(X + a + k, Y + b + 4 * k), IM_COL32(0, 0, 0, 150), 4 * k);
		d->AddRectFilledMultiColor(ImVec2(X - a, Y - b), ImVec2(X + a, Y + b), col, col, (col >> 1 & 0x7f7f7f) | 0xe0000000, (col >> 1 & 0x7f7f7f) | 0xe0000000);
		d->AddRect(ImVec2(X - a, Y - b), ImVec2(X + a, Y + b), IM_COL32(236, 214, 140, 230), 2 * k, 0, k);
		d->AddRectFilled(ImVec2(X - a, Y + b + k), ImVec2(X - a + 2 * a * l.hp, Y + b + 3 * k), l.hp > .5f ? IM_COL32(110, 220, 70, 255) : l.hp > .25f ? IM_COL32(235, 190, 50, 255) : IM_COL32(230, 70, 50, 255));
		d->AddText(nullptr, size, ImVec2(floorf(X - e.x / 2) + k, floorf(Y - e.y / 2) + k), IM_COL32(0, 0, 0, 200), t);
		d->AddText(nullptr, size, ImVec2(floorf(X - e.x / 2), floorf(Y - e.y / 2)), IM_COL32(255, 252, 240, 255), t);
	}
}

void menu_frame(int w, int h, float fps, const World* fight) // (the renderer's thread) into the bound framebuffer
{
	const int oldMode = cfg.window_mode;
	if (!g_menu && !(fight && !fight->battle->labels.empty())) return;
	std::lock_guard<std::mutex> k(s_mx);
	if (!s_ready) init(h), s_ready = true;
	ImGuiIO& io = ImGui::GetIO();
	io.DisplaySize = ImVec2((float)w, (float)h);
	static LARGE_INTEGER last;
	LARGE_INTEGER q, hz;
	QueryPerformanceCounter(&q), QueryPerformanceFrequency(&hz);
	io.DeltaTime = std::clamp(float(q.QuadPart - last.QuadPart) / hz.QuadPart, 1e-4f, .2f);
	last = q;
	if (!g_test && g_hwnd) GetCursorPos(&s_mouse), ScreenToClient(g_hwnd, &s_mouse), s_mouse.x -= g_out_x, s_mouse.y -= g_out_y; // (the game looks at its messages 16 times a second)
	io.AddMousePosEvent((float)s_mouse.x, (float)s_mouse.y);
	ImGui_ImplOpenGL3_NewFrame();
	ImGui::NewFrame();
	if (fight) labels(*fight, w, h);
	if (!g_menu) { ImGui::Render(), ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); return; }
	ImGui::SetNextWindowPos(ImVec2(w * .5f, h * .5f), ImGuiCond_Appearing, ImVec2(.5f, .5f));
	bool open = true;
	if (ImGui::Begin("Heroes III HD-2D", &open, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize)) {
		ImGui::TextDisabled("%.0f fps   Ctrl+O or Esc closes   Ctrl+Shift+O: HD on/off   Ctrl+Shift+F: smoke over the unexplored on/off   F4: full screen", fps);
		ImGui::TextDisabled("%s", rt_status());
		ImGui::PushItemWidth(320 * s_ui);
		if (ImGui::BeginTabBar("tabs")) {
			bool tab = false;
			for (int i = 0; i < N_OPTS; i++) {
				const Opt& o = OPTS[i];
				if (!o.key) {
					if (tab) ImGui::EndTabItem();
					tab = ImGui::BeginTabItem(o.label);
					continue;
				}
				if (!tab) continue;
				ImGui::PushID(i); // (some labels are there twice)
				if (o.items) ImGui::Combo(o.label, &(cfg.*o.i), o.items);
				else if (o.i && o.lo == 0 && o.hi == 1) {
					bool b = cfg.*o.i != 0;
					if (ImGui::Checkbox(o.label, &b)) cfg.*o.i = b;
				} else if (o.i) ImGui::SliderInt(o.label, &(cfg.*o.i), (int)o.lo, (int)o.hi, "%d", ImGuiSliderFlags_AlwaysClamp);
				else ImGui::SliderFloat(o.label, &(cfg.*o.f), o.lo, o.hi, o.hi >= 20 ? "%.0f" : "%.2f", ImGuiSliderFlags_AlwaysClamp);
				if (o.help && ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort)) ImGui::SetTooltip("%s", o.help);
				ImGui::PopID();
			}
			if (tab) ImGui::EndTabItem();
			ImGui::EndTabBar();
		}
		ImGui::PopItemWidth();
		ImGui::Separator();
		if (ImGui::Button("Defaults")) {
			cfg = Config();
		}
		ImGui::SameLine();
		if (ImGui::Button("Close")) open = false;
		ImGui::SameLine();
		ImGui::TextDisabled("Saved when closed");
	}
	ImGui::End();
	if (cfg.window_mode != oldMode) request_window_mode();
	if (!open) menu_open(false);
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

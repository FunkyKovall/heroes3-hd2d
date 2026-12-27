// Files from the web, checked and saved whole or not at all: the installer and h3rt.exe get DLSS and FSR with it, from
// their makers' own pages (nobody else may hand them out), when the player asks.
#pragma once
#include <windows.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "bcrypt.lib")

struct WebFile { const wchar_t *name, *url; const char* sha; }; // these very files are what was tested
static const WebFile DLSS = { L"nvngx_dlss.dll", L"https://raw.githubusercontent.com/NVIDIA/DLSS/v310.9.1/lib/Windows_x86_64/rel/nvngx_dlss.dll", "3975567b8943c53acce397f2b72380092f84f162d00b0d2c7d08a1025c563983" };
#define AMD_AT L"https://raw.githubusercontent.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/v2.4.0/Kits/FidelityFX/signedbin/"
static const WebFile FSR[] = {
	{ L"amd_fidelityfx_loader_dx12.dll", AMD_AT L"amd_fidelityfx_loader_dx12.dll", "e2191d3c0828be45eb8affd4e3ec0378f2293adc345b772a7170edcf3b021ecb" },
	{ L"amd_fidelityfx_upscaler_dx12.dll", AMD_AT L"amd_fidelityfx_upscaler_dx12.dll", "aad4fccccb29084a655f9a4f9f613bd22c8c03fb4a0f8840148cc6543b4ccace" },
};

static bool read(const std::wstring& p, std::string& o)
{
	FILE* f = _wfopen(p.c_str(), L"rb");
	if (!f) return false;
	o.clear();
	char b[1 << 16];
	for (size_t n; (n = fread(b, 1, sizeof b, f)) > 0;) o.append(b, n);
	fclose(f);
	return true;
}
static bool write(const std::wstring& p, const void* d, size_t n) // whole or not at all
{
	const std::wstring t = p + L".new";
	HANDLE h = CreateFileW(t.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
	if (h == INVALID_HANDLE_VALUE) return false;
	DWORD k = 0;
	bool ok = WriteFile(h, d, (DWORD)n, &k, nullptr) && k == n;
	DWORD e = GetLastError();
	CloseHandle(h);
	if (ok && !(ok = MoveFileExW(t.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING) != 0)) e = GetLastError();
	if (!ok) DeleteFileW(t.c_str()), SetLastError(e);
	return ok;
}
static std::string sha(const std::string& d)
{
	uint8_t h[32];
	std::string o;
	char x[3];
	if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0, (PUCHAR)d.data(), (ULONG)d.size(), h, 32)) return o;
	for (uint8_t v : h) sprintf_s(x, "%02x", v), o += x;
	return o;
}
static volatile LONG s_stop, s_part = -1; // cancelled; how much of the download, 0 .. 100
static bool fetch(const std::wstring& url, std::string& o) // all of it, or false
{
	wchar_t host[256], path[2048];
	URL_COMPONENTS u = { sizeof u };
	u.lpszHostName = host, u.dwHostNameLength = 256, u.lpszUrlPath = path, u.dwUrlPathLength = 2048;
	if (!WinHttpCrackUrl(url.c_str(), 0, 0, &u)) return false;
	HINTERNET s = WinHttpOpen(L"Heroes3D", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0), c = s ? WinHttpConnect(s, host, u.nPort, 0) : nullptr;
	HINTERNET r = c ? WinHttpOpenRequest(c, nullptr, path, nullptr, nullptr, nullptr, u.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0) : nullptr;
	DWORD code = 0, all = 0, k = 0, n = sizeof code;
	bool ok = r && WinHttpSendRequest(r, nullptr, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse(r, nullptr) && WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &code, &n, nullptr) && code == 200;
	if (ok) WinHttpQueryHeaders(r, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &all, &(n = sizeof all), nullptr);
	std::vector<char> b(1 << 16);
	while (ok && (ok = !s_stop && WinHttpReadData(r, b.data(), (DWORD)b.size(), &k)) && k) {
		o.append(b.data(), k);
		if (all) s_part = (LONG)(100. * o.size() / all);
	}
	for (HINTERNET h : { r, c, s }) if (h) WinHttpCloseHandle(h);
	return ok && (!all || o.size() == all);
}

#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "comdlg32.lib")

namespace {
constexpr COLORREF BG = RGB(13, 11, 18);
constexpr COLORREF PANEL = RGB(23, 19, 31);
constexpr COLORREF PANEL2 = RGB(34, 26, 45);
constexpr COLORREF PURPLE = RGB(181, 119, 239);
constexpr COLORREF TEXT = RGB(237, 230, 245);
constexpr COLORREF MUTED = RGB(143, 128, 157);

HWND g_editor{}, g_console{}, g_tabs{}, g_status{};
HFONT g_font{}, g_uiFont{};
HBRUSH g_bgBrush{}, g_panelBrush{}, g_editBrush{};
std::vector<std::wstring> g_documents{L"-- Welcome to Potassium 2.0\n-- Native C++ desktop interface\n\nprint(\"Hello, world!\")"};
int g_activeTab = 0;

void Console(const std::wstring& line) {
    if (!g_console) return;
    int len = GetWindowTextLengthW(g_console);
    SendMessageW(g_console, EM_SETSEL, len, len);
    std::wstring entry = L"> " + line + L"\r\n";
    SendMessageW(g_console, EM_REPLACESEL, FALSE, (LPARAM)entry.c_str());
}

void SetStatus(const std::wstring& text) {
    if (g_status) SetWindowTextW(g_status, text.c_str());
}

void LoadTab() {
    if (!g_editor || g_activeTab < 0 || g_activeTab >= (int)g_documents.size()) return;
    SetWindowTextW(g_editor, g_documents[g_activeTab].c_str());
    wchar_t label[64];
    swprintf_s(label, L"  Script %d  ", g_activeTab + 1);
    if (g_tabs) SetWindowTextW(g_tabs, label);
}

void SaveCurrentText() {
    if (!g_editor || g_activeTab >= (int)g_documents.size()) return;
    int n = GetWindowTextLengthW(g_editor);
    std::wstring text(n + 1, L'\0');
    GetWindowTextW(g_editor, text.data(), n + 1);
    text.resize(n);
    g_documents[g_activeTab] = std::move(text);
}

void SaveFile(HWND owner) {
    SaveCurrentText();
    wchar_t file[MAX_PATH] = L"script.lua";
    OPENFILENAMEW ofn{ sizeof(ofn) };
    ofn.hwndOwner = owner;
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = L"Lua scripts (*.lua)\0*.lua\0Text files (*.txt)\0*.txt\0All files (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    ofn.lpstrDefExt = L"lua";
    if (GetSaveFileNameW(&ofn)) {
        std::wofstream out(file);
        out << g_documents[g_activeTab];
        Console(L"Saved " + std::wstring(file));
        SetStatus(L"Saved successfully");
    }
}

void NewTab() {
    SaveCurrentText();
    g_documents.emplace_back(L"-- New script\n");
    g_activeTab = (int)g_documents.size() - 1;
    LoadTab();
    Console(L"Created a new tab.");
}

void ClearEditor() {
    SetWindowTextW(g_editor, L"");
    SaveCurrentText();
    Console(L"Editor cleared.");
}

void ExecuteDemo() {
    Console(L"Demo mode: script execution is intentionally disabled.");
    SetStatus(L"Visual demo mode");
}

void AttachDemo() {
    Console(L"Attach is a visual simulation; no Roblox process is accessed.");
    SetStatus(L"Not connected to Roblox");
}

void ApplyFont(HWND h, HFONT f) {
    SendMessageW(h, WM_SETFONT, (WPARAM)f, TRUE);
}

HWND MakeButton(HWND parent, const wchar_t* label, int id, int x, int y, int w) {
    HWND h = CreateWindowExW(0, L"BUTTON", label, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        x, y, w, 34, parent, (HMENU)(INT_PTR)id, GetModuleHandleW(nullptr), nullptr);
    ApplyFont(h, g_uiFont);
    return h;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        INITCOMMONCONTROLSEX icc{ sizeof(icc), ICC_STANDARD_CLASSES };
        InitCommonControlsEx(&icc);

        g_font = CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");
        g_uiFont = CreateFontW(16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

        CreateWindowExW(0, L"STATIC", L"◈  POTASSIUM", WS_CHILD | WS_VISIBLE,
            22, 14, 250, 35, hwnd, nullptr, nullptr, nullptr);
        g_tabs = CreateWindowExW(0, L"STATIC", L"  Script 1  ", WS_CHILD | WS_VISIBLE | SS_CENTER,
            22, 60, 112, 30, hwnd, nullptr, nullptr, nullptr);
        MakeButton(hwnd, L"+", 5, 142, 58, 38);

        g_editor = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE |
            WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL,
            22, 100, 850, 360, hwnd, (HMENU)10, nullptr, nullptr);
        ApplyFont(g_editor, g_font);

        MakeButton(hwnd, L"Execute", 1, 22, 472, 112);
        MakeButton(hwnd, L"Clear", 2, 144, 472, 90);
        MakeButton(hwnd, L"Attach", 3, 244, 472, 90);
        MakeButton(hwnd, L"Save", 4, 344, 472, 90);

        CreateWindowExW(0, L"STATIC", L"CONSOLE OUTPUT", WS_CHILD | WS_VISIBLE,
            22, 520, 220, 22, hwnd, nullptr, nullptr, nullptr);
        g_console = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE |
            WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
            22, 545, 850, 105, hwnd, (HMENU)11, nullptr, nullptr);
        ApplyFont(g_console, g_font);
        g_status = CreateWindowExW(0, L"STATIC", L"Potassium 2.0  |  Visual demo only",
            WS_CHILD | WS_VISIBLE | SS_RIGHT, 500, 660, 372, 20, hwnd, nullptr, nullptr, nullptr);
        ApplyFont(g_status, g_uiFont);
        LoadTab();
        Console(L"Welcome to Potassium 2.0.");
        Console(L"Native C++ build ready. Roblox integration is disabled.");
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 1: ExecuteDemo(); return 0;
        case 2: ClearEditor(); return 0;
        case 3: AttachDemo(); return 0;
        case 4: SaveFile(hwnd); return 0;
        case 5: NewTab(); return 0;
        }
        break;
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)wp;
        HWND control = (HWND)lp;
        SetTextColor(dc, TEXT);
        SetBkColor(dc, (control == g_editor || control == g_console) ? RGB(11, 9, 15) : PANEL);
        return (INT_PTR)((control == g_editor || control == g_console) ? g_editBrush : g_panelBrush);
    }
    case WM_CTLCOLORBTN: {
        HDC dc = (HDC)wp;
        SetTextColor(dc, TEXT);
        SetBkColor(dc, PANEL2);
        return (INT_PTR)g_panelBrush;
    }
    case WM_ERASEBKGND: {
        RECT r; GetClientRect(hwnd, &r);
        FillRect((HDC)wp, &r, g_bgBrush);
        return 1;
    }
    case WM_DESTROY:
        SaveCurrentText();
        DeleteObject(g_font); DeleteObject(g_uiFont);
        DeleteObject(g_bgBrush); DeleteObject(g_panelBrush); DeleteObject(g_editBrush);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    g_bgBrush = CreateSolidBrush(BG);
    g_panelBrush = CreateSolidBrush(PANEL2);
    g_editBrush = CreateSolidBrush(RGB(11, 9, 15));

    WNDCLASSEXW wc{ sizeof(wc) };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = L"PotassiumNativeWindow";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = g_bgBrush;
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hIconSm = wc.hIcon;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"Potassium 2.0",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 920, 740,
        nullptr, nullptr, instance, nullptr);
    if (!hwnd) return 1;
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}

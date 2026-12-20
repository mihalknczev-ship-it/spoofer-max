#include <windows.h>
#include <commctrl.h>
#include <string>
#include <fstream>

#pragma comment(lib, "comctl32.lib")

#define ID_MOD_DMA        1001
#define ID_MOD_HYPERVISOR 1002
#define ID_MOD_KERNEL     1003
#define ID_MOD_UEFI       1004
#define ID_MOD_TPM        1005
#define ID_MOD_BIOS       1006
#define ID_MOD_KVM        1007
#define ID_MOD_REGISTRY   1008

#define ID_PAR_SMBIOS     1101
#define ID_PAR_DISK       1102
#define ID_PAR_VOLUME     1103
#define ID_PAR_MAC        1104
#define ID_PAR_TPM        1105
#define ID_PAR_GPU        1106
#define ID_PAR_IOMMU      1107
#define ID_PAR_REGISTRY   1108
#define ID_PAR_HYPERVISOR 1109
#define ID_PAR_DMA        1110

#define ID_BTN_RUN        2001
#define ID_BTN_SAVE       2002
#define ID_BTN_LOAD       2003
#define ID_BTN_EXIT       2004
#define ID_BTN_SELECT_ALL 2005
#define ID_BTN_CLEAR      2006

#define ID_LOG            3001

HWND g_hLog = NULL;
HFONT g_hFont = NULL;

void Log(const std::wstring& msg) {
if (!g_hLog) return;
int len = GetWindowTextLengthW(g_hLog);
SendMessageW(g_hLog, EM_SETSEL, (WPARAM)len, (LPARAM)len);
SendMessageW(g_hLog, EM_REPLACESEL, 0, (LPARAM)(msg + L"\r\n").c_str());
}

bool IsChecked(HWND hDlg, int id) {
return SendDlgItemMessageW(hDlg, id, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

void SetChecked(HWND hDlg, int id, bool v) {
SendDlgItemMessageW(hDlg, id, BM_SETCHECK, v ? BST_CHECKED : BST_UNCHECKED, 0);
}

void RunCommand(const std::wstring& cmd, const std::wstring& name) {
Log(L"[*] " + name + L": " + cmd);
int ret = _wsystem(cmd.c_str());
if (ret == 0) Log(L"[+] " + name + L": OK");
else Log(L"[-] " + name + L": FAIL");
}

void RunAll(HWND hDlg) {
Log(L"========================================");
Log(L"[*] Запуск выбранных модулей...");
Log(L"========================================");

if (IsChecked(hDlg, ID_MOD_REGISTRY) && IsChecked(hDlg, ID_PAR_REGISTRY))
RunCommand(L"modules\\dma\\host\\registry.exe", L"Registry Spoofer");

if (IsChecked(hDlg, ID_MOD_KERNEL))
RunCommand(L"loader\\loader.exe modules\\kernel\\spoofer.sys", L"Kernel Spoofer");

if (IsChecked(hDlg, ID_MOD_HYPERVISOR))
RunCommand(L"loader\\loader.exe modules\\hypervisor\\hypervisor.sys", L"Hypervisor");

if (IsChecked(hDlg, ID_MOD_DMA) && IsChecked(hDlg, ID_PAR_DMA))
RunCommand(L"modules\\dma\\host\\spoofer.exe", L"DMA Spoofer");

Log(L"[+] Готово.");
}

HWND CreateCheckbox(HWND parent, int id, const wchar_t* text, int x, int y, int w, int h) {
HWND hwnd = CreateWindowEx(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX, x, y, w, h, parent, (HMENU)(INT_PTR)id, (HINSTANCE)NULL, (LPVOID)NULL);
SendMessageW(hwnd, WM_SETFONT, (WPARAM)g_hFont, TRUE);
return hwnd;
}

HWND CreateButton(HWND parent, int id, const wchar_t* text, int x, int y, int w, int h) {
HWND hwnd = CreateWindowEx(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, x, y, w, h, parent, (HMENU)(INT_PTR)id, (HINSTANCE)NULL, (LPVOID)NULL);
SendMessageW(hwnd, WM_SETFONT, (WPARAM)g_hFont, TRUE);
return hwnd;
}

void CreateControls(HWND hDlg) {
HWND grp1 = CreateWindowEx(0, L"BUTTON", L"Модули", WS_CHILD | WS_VISIBLE | BS_GROUPBOX, 10, 10, 380, 240, hDlg, (HMENU)NULL, (HINSTANCE)NULL, (LPVOID)NULL);
SendMessageW(grp1, WM_SETFONT, (WPARAM)g_hFont, TRUE);

CreateCheckbox(hDlg, ID_MOD_DMA, L"1. DMA Spoofer", 25, 35, 350, 22);
CreateCheckbox(hDlg, ID_MOD_HYPERVISOR, L"2. Hypervisor", 25, 60, 350, 22);
CreateCheckbox(hDlg, ID_MOD_KERNEL, L"3. Kernel Spoofer", 25, 85, 350, 22);
CreateCheckbox(hDlg, ID_MOD_UEFI, L"4. UEFI Loader", 25, 110, 350, 22);
CreateCheckbox(hDlg, ID_MOD_TPM, L"5. TPM Emulator", 25, 135, 350, 22);
CreateCheckbox(hDlg, ID_MOD_BIOS, L"6. BIOS Guide", 25, 160, 350, 22);
CreateCheckbox(hDlg, ID_MOD_KVM, L"7. KVM", 25, 185, 350, 22);
CreateCheckbox(hDlg, ID_MOD_REGISTRY, L"8. Registry", 25, 210, 350, 22);

HWND grp2 = CreateWindowEx(0, L"BUTTON", L"Параметры", WS_CHILD | WS_VISIBLE | BS_GROUPBOX, 10, 260, 380, 280, hDlg, (HMENU)NULL, (HINSTANCE)NULL, (LPVOID)NULL);
SendMessageW(grp2, WM_SETFONT, (WPARAM)g_hFont, TRUE);

CreateCheckbox(hDlg, ID_PAR_SMBIOS, L"A. SMBIOS", 25, 285, 350, 22);
CreateCheckbox(hDlg, ID_PAR_DISK, L"B. Disk", 25, 310, 350, 22);
CreateCheckbox(hDlg, ID_PAR_VOLUME, L"C. Volume", 25, 335, 350, 22);
CreateCheckbox(hDlg, ID_PAR_MAC, L"D. MAC", 25, 360, 350, 22);
CreateCheckbox(hDlg, ID_PAR_TPM, L"E. TPM", 25, 385, 350, 22);
CreateCheckbox(hDlg, ID_PAR_GPU, L"F. GPU", 25, 410, 350, 22);
CreateCheckbox(hDlg, ID_PAR_IOMMU, L"G. IOMMU", 25, 435, 350, 22);
CreateCheckbox(hDlg, ID_PAR_REGISTRY, L"H. Registry", 25, 460, 350, 22);
CreateCheckbox(hDlg, ID_PAR_HYPERVISOR, L"I. Hypervisor", 25, 485, 350, 22);
CreateCheckbox(hDlg, ID_PAR_DMA, L"J. DMA", 25, 510, 350, 22);

CreateButton(hDlg, ID_BTN_RUN, L"Запустить", 400, 35, 150, 32);
CreateButton(hDlg, ID_BTN_SELECT_ALL, L"Выбрать всё", 400, 75, 150, 32);
CreateButton(hDlg, ID_BTN_CLEAR, L"Сбросить", 400, 115, 150, 32);
CreateButton(hDlg, ID_BTN_EXIT, L"Выход", 400, 155, 150, 32);

g_hLog = CreateWindowEx(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY, 400, 205, 380, 335, hDlg, (HMENU)ID_LOG, (HINSTANCE)NULL, (LPVOID)NULL);
SendMessageW(g_hLog, WM_SETFONT, (WPARAM)g_hFont, TRUE);
}

LRESULT CALLBACK WndProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
switch (msg) {
case WM_CREATE:
CreateControls(hDlg);
return 0;
case WM_COMMAND:
switch (LOWORD(wParam)) {
case ID_BTN_RUN: RunAll(hDlg); break;
case ID_BTN_EXIT: PostQuitMessage(0); break;
}
return 0;
case WM_DESTROY:
PostQuitMessage(0);
return 0;
}
return DefWindowProcW(hDlg, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int nCmdShow) {
g_hFont = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
WNDCLASSW wc = {};
wc.lpfnWndProc = WndProc;
wc.hInstance = hInst;
wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
wc.lpszClassName = L"SpooferMaxWindow";
wc.hCursor = LoadCursor(NULL, IDC_ARROW);
RegisterClassW(&wc);
HWND hWnd = CreateWindowEx(0, L"SpooferMaxWindow", L"SPOOFER MAX", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 820, 600, (HWND)NULL, (HMENU)NULL, hInst, (LPVOID)NULL);
if (!hWnd) return 1;
ShowWindow(hWnd, nCmdShow);
UpdateWindow(hWnd);
MSG msg = {};
while (GetMessageW(&msg, NULL, 0, 0)) {
TranslateMessage(&msg);
DispatchMessageW(&msg);
}
return (int)msg.wParam;
}

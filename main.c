/* index.html را در خود exe نگه می‌دارد، روی دیسک می‌نویسد و با مرورگر پیش‌فرض باز می‌کند */
#include <windows.h>
#include <shellapi.h>
#include <wchar.h>
#include "page.h"

static int fail(void) {
    MessageBoxW(NULL, L"برنامه باز نشد.", L"سهم منفی", MB_ICONERROR);
    return 1;
}

int WINAPI wWinMain(HINSTANCE h, HINSTANCE p, PWSTR cmd, int show) {
    wchar_t dir[MAX_PATH], file[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", dir, MAX_PATH);
    if (!n || n > MAX_PATH - 40) return fail();
    wcscat(dir, L"\\SahmManfi");
    CreateDirectoryW(dir, NULL);
    swprintf(file, MAX_PATH, L"%ls\\index.html", dir);

    HANDLE f = CreateFileW(file, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return fail();
    DWORD written = 0;
    BOOL ok = WriteFile(f, page, sizeof page, &written, NULL);
    CloseHandle(f);
    if (!ok || written != sizeof page) return fail();

    if ((INT_PTR)ShellExecuteW(NULL, L"open", file, NULL, NULL, SW_SHOWNORMAL) <= 32) return fail();
    return 0;
}

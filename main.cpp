#include <vector>
#include "./Classes/Hotkey.h"
#include "./Classes/InputHandler.h"
#include "./Headers/filemanager.h"
#include <windows.h>


static std::string WStringToString(const std::wstring& wstr) {
    if (wstr.empty()) return "";
    int sizeNeeded = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], static_cast<int>(wstr.size()), NULL, 0, NULL, NULL);
    std::string strTo(sizeNeeded, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], static_cast<int>(wstr.size()), &strTo[0], sizeNeeded, NULL, NULL);
    return strTo;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    HANDLE hMutex = CreateMutexA(NULL, TRUE, "Local\\MyBackgroundHotkeyAppMutex_HotkeyManager");

    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (hMutex) {
            ReleaseMutex(hMutex);
            CloseHandle(hMutex);
        }
        return 0;
    }

    int argc = 0;
    LPWSTR* argvW = CommandLineToArgvW(GetCommandLineW(), &argc);

    if (argc < 3) {
        if (hMutex) {
            ReleaseMutex(hMutex);
            CloseHandle(hMutex);
        }
        if (argvW) LocalFree(argvW);
        return 1;
    }

    std::string firstArg  = WStringToString(argvW[1]);
    std::string secondArg = WStringToString(argvW[2]);

    LocalFree(argvW);

    if (firstArg == "-i") {
        InputHandler::filePath = secondArg;
        InputHandler::StartKeyDetection();
    } else return 1;

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    InputHandler::EndKeyDetection();

    if (hMutex) {
        ReleaseMutex(hMutex);
        CloseHandle(hMutex);
    }

    return 0;
}
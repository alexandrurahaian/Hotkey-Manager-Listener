//
// Created by alex on 24.07.2026.
//

#include "Hotkey.h"
#include <string>
#include <vector>
#include <windows.h>

std::string Hotkey::GetName() {
    return this->name;
}

std::string Hotkey::GetKeyCombo() {
    return this->keyCombo;
}

std::string Hotkey::GetTargetFilePath() {
    return this->targetFilePath;
}

void Hotkey::ActionHotkey() {
    std::string safePath = ('"' + this->GetTargetFilePath() + '"');
    std::vector<char> charArrPath(safePath.begin(), safePath.end());
    charArrPath.push_back('\0');

    PROCESS_INFORMATION pi = { 0 };
    STARTUPINFO si = { 0 };
    si.cb = sizeof(STARTUPINFO);

    bool result = CreateProcess(
        NULL,
        charArrPath.data(), // Pass the mutable buffer pointer here
        NULL,
        NULL,
        FALSE,
        NORMAL_PRIORITY_CLASS | DETACHED_PROCESS,
        NULL,
        NULL,
        &si,
        &pi
    );

    if (result) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

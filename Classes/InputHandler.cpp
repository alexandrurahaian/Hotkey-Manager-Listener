//
// Created by alex on 25.07.2026.
//

#include "InputHandler.h"
#include "../Headers/filemanager.h"
#include <windows.h>
#include <thread>
#include <set>

std::atomic<bool> InputHandler::isDetecting{false};
std::string InputHandler::filePath;
HHOOK InputHandler::keyboardHook = NULL;

static void DetectIfCombinationExists(std::string combination) {
    if (InputHandler::filePath.empty()) return;
    for (Hotkey hotkey : ExtractHotkeysFromFile(InputHandler::filePath)) {
        std::string keyCombo = hotkey.GetKeyCombo();
        if (combination == keyCombo)
            hotkey.ActionHotkey();
    }
}

static std::string HandleKey(int keyCode) {
    std::string result;

    if (keyCode == VK_LSHIFT) result = "LShift";
    else if (keyCode == VK_RSHIFT) result = "RShift";
    else if (keyCode == VK_LCONTROL) result = "LControl";
    else if (keyCode == VK_RCONTROL) result = "RControl";
    else if (keyCode == VK_LMENU) result = "LAlt";
    else if (keyCode == VK_RMENU) result = "RAlt";
    else if (keyCode == VK_LWIN) result = "LWin";
    else if (keyCode == VK_RWIN) result = "RWin";
    else if (keyCode == VK_SPACE) result = "Space";
    else if (keyCode == VK_BACK) result = "Backspace";
    else if (keyCode == VK_TAB) result = "Tab";
    else if (keyCode == VK_RETURN) result = "Enter";
    else if (keyCode == VK_ESCAPE) result = "Escape";
    else if (keyCode == VK_DELETE) result = "Delete";
    else if (keyCode >= 'A' && keyCode <= 'Z') {
        result.push_back(static_cast<char>(keyCode));
    }
    else if (keyCode >= '0' && keyCode <= '9') {
        result.push_back(static_cast<char>(keyCode));
    }

    return result;
}

static std::set<int> PressedKeys;

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {

    if (nCode < 0)
        return CallNextHookEx(InputHandler::keyboardHook, nCode, wParam, lParam);

    auto kbStruct = *reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
    int vkCode = kbStruct.vkCode;
    if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
        PressedKeys.insert(vkCode);
    }
    else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
        PressedKeys.erase(vkCode);
    }

    std::string result;
    std::vector<std::string> modifiers;
    std::vector<std::string> regularKeys;

    for (int key : PressedKeys) {
        std::string keyStr = HandleKey(key);
        if (keyStr.empty()) continue;

        if (keyStr.find("Shift") != std::string::npos ||
            keyStr.find("Control") != std::string::npos ||
            keyStr.find("Alt") != std::string::npos ||
            keyStr.find("Win") != std::string::npos) {
            modifiers.push_back(keyStr);
            } else {
                regularKeys.push_back(keyStr);
            }
    }

    auto appendKeys = [&result](const std::vector<std::string>& keys) {
        for (const auto& k : keys) {
            if (!result.empty()) result.push_back('+');
            result.append(k);
        }
    };

    appendKeys(modifiers);
    appendKeys(regularKeys);
    if (!result.empty())
        DetectIfCombinationExists(result);
    return CallNextHookEx(InputHandler::keyboardHook, nCode, wParam, lParam);
}

void InputHandler::StartKeyDetection() {
    if (isDetecting) return;
    keyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardProc, GetModuleHandle(NULL), 0);
    if (keyboardHook != NULL) isDetecting = true;
}

void InputHandler::EndKeyDetection() {
    if (!isDetecting) return;

    if (keyboardHook != NULL) {
        UnhookWindowsHookEx(keyboardHook);
        keyboardHook = NULL;
    }
    isDetecting = false;
    PressedKeys.clear();
}

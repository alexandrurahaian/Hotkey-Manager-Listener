//
// Created by alex on 25.07.2026.
//

#ifndef HOTKEY_MANAGER_INPUTHANDLER_H
#define HOTKEY_MANAGER_INPUTHANDLER_H
#include <atomic>
#include <vector>
#include <windows.h>

#include "Hotkey.h"

class InputHandler {
public:
    static std::string filePath;
    static void StartKeyDetection();
    static void EndKeyDetection();
    static std::atomic<bool> isDetecting;
    static HHOOK keyboardHook;
};

#endif //HOTKEY_MANAGER_INPUTHANDLER_H

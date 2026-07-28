//
// Created by alex on 24.07.2026.
//

#ifndef HOTKEY_MANAGER_FILEMANAGER_H
#define HOTKEY_MANAGER_FILEMANAGER_H
#include <string>
#include <vector>

#include "../Classes/Hotkey.h"

std::vector<Hotkey> ExtractHotkeysFromFile(const std::string &filePath);
bool SaveHotkeyToFile(Hotkey hotkey, const std::string& filePath);

#endif //HOTKEY_MANAGER_FILEMANAGER_H

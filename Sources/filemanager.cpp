//
// Created by alex on 24.07.2026.
//
#include <vector>
#include <string>
#include <fstream>

#include "../Classes/Hotkey.h"
#include "../Headers/filemanager.h"

std::vector<Hotkey> ExtractHotkeysFromFile(const std::string& filePath) {
    std::vector<Hotkey> hotkeys;
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return hotkeys;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t last = 0;
        size_t next = line.find("|||");

        std::string name = (next != std::string::npos) ? line.substr(last, next - last) : line;

        if (next == std::string::npos) continue;

        last = next + 3;
        next = line.find("|||", last);
        std::string keyCombo = (next != std::string::npos) ? line.substr(last, next - last) : line.substr(last);

        if (next == std::string::npos) continue;

        last = next + 3;
        std::string exeLocation = line.substr(last);
        hotkeys.emplace_back(keyCombo, exeLocation, name);
    }

    return hotkeys;
}

bool SaveHotkeyToFile(Hotkey hotkey, const std::string& filePath) {

    std::ofstream file(filePath, std::ios::app);
    if (file.is_open()) {
        file << hotkey.GetName() << "|||" << hotkey.GetKeyCombo() << "|||" << hotkey.GetTargetFilePath() << std::endl;
        return true;
    }

    return false;
}
//
// Created by alex on 24.07.2026.
//

#ifndef HOTKEY_MANAGER_HOTKEY_H
#define HOTKEY_MANAGER_HOTKEY_H

#include <string>

class Hotkey {
private:
    std::string keyCombo, targetFilePath, name;
public:
    Hotkey(std::string kC, std::string tFP, std::string n) {
        keyCombo = kC;
        targetFilePath = tFP;
        name = n;
    };
    void ActionHotkey();
    std::string GetName(), GetTargetFilePath(), GetKeyCombo();
};


#endif //HOTKEY_MANAGER_HOTKEY_H

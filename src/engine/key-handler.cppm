export module engine:key_handler;

import std;
import :config_loader;

struct KeyData {
  int code;
  bool pressed;
  std::string name;

  KeyData(int code, bool pressed, std::string name)
    : code(code),
      pressed(pressed),
      name(name) {};
};

export struct KeyHandler {
    KeyHandler();
  
    std::map<int, std::shared_ptr<KeyData>> keymap_by_code;
    std::map<std::string, std::shared_ptr<KeyData>> keymap_by_name;

    bool hasKey(int key_code);
    bool hasKey(std::string key_name);

    void pressKey(int key);
    void releaseKey(int key);

    std::string getKeyName(int key);
    int getKeyCode(std::string name);
};

KeyHandler::KeyHandler() {
    auto config_loader = std::make_unique<ConfigLoader>("./bin/keyboard.conf");

    auto key_names = config_loader->getVariables();
    for (auto &key_name : key_names) {
        auto key_code = config_loader->getInt(key_name);
        std::println("fdsfsffds");
        auto key_data = std::make_shared<KeyData>(key_code,
                                                 0,
                                                 key_name);
        this->keymap_by_code[key_code] = key_data;
        this->keymap_by_name[key_name] = key_data;
    }
}

// FIXME: has()
bool KeyHandler::hasKey(int key_code) {
    for (auto &kv : this->keymap_by_code)
        if (kv.first == key_code)
            return true;
    return false;
}

// FIXME: has()
bool KeyHandler::hasKey(std::string key_name) {
    for (auto &kv : this->keymap_by_name)
        if (kv.first == key_name)
            return true;
    return false;
}

void KeyHandler::pressKey(int key) {
    if (this->hasKey(key))
        this->keymap_by_code[key]->pressed = true;
}

void KeyHandler::releaseKey(int key) {
    if (this->hasKey(key))
        this->keymap_by_code[key]->pressed = true;
}

std::string KeyHandler::getKeyName(int key) {
    return this->hasKey(key) ? this->keymap_by_code[key]->name : "";
}

int KeyHandler::getKeyCode(std::string name) {
    return this->hasKey(name) ? this->keymap_by_name[name]->code : 0;
}

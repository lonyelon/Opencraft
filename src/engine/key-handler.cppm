export module engine:key_handler;

import std;
import :keyboard.key_converter;

struct KeyPair {
    std::string name;
    int key;
    bool pressed;
};

export struct KeyHandler {
    KeyConverter *kc;
    std::vector<KeyPair> keys;
    bool isKeyPresent(int key);

    KeyHandler();

    void addKey (int key);
    void removeKey (int key);

    KeyConverter *getKeyConverter();
};

KeyHandler::KeyHandler() {
    this->kc = new KeyConverter();
}

bool KeyHandler::isKeyPresent(int key) {
    for (auto k: this->keys)
        if (k.key == key)
            return true;

    return false;
}

void KeyHandler::addKey(int key) {
    if (!this->isKeyPresent(key)) {
        KeyPair k;
        k.key = key;
        k.pressed = true;
        k.name = "";

        this->keys.push_back(k);
    } else {
        for (std::size_t i = 0; i < this->keys.size(); i++)
            if (this->keys[i].key == key)
                this->keys[i].pressed = true;
    }
}

void KeyHandler::removeKey(int key) {
    for (std::size_t i = 0; i < this->keys.size(); i++) {
        std::string keyname = this->kc->getKeyName(this->keys[i].key);
        if (this->keys[i].key == key) {
            //this->keys.erase(this->keys.begin() + i);
            this->keys[i].pressed = false;
        }
    }
}

KeyConverter *KeyHandler::getKeyConverter() {
    return this->kc;
}

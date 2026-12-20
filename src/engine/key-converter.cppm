export module engine:keyboard.key_converter;

import std;
import :config_loader;

typedef struct kns {
    std::string name;
    int key;
} KeyName;

export class KeyConverter {
private:
    // TODO: turn this into a map.
    std::vector<KeyName> kn;

public:
    KeyConverter();
    
    std::string getKeyName(int key);
    int getKeyId(std::string name);
    void add_key(std::string name, int key);
};

KeyConverter::KeyConverter() {
    ConfigLoader *cf = new ConfigLoader("./bin/keyboard.conf");

    std::vector<std::string> keys = cf->getVariables();
    for (std::size_t i = 0; i < keys.size(); i++) {
        KeyName kp;
        kp.name = keys[i];
        kp.key = cf->getInt(keys[i]);

        this->kn.push_back(kp);
    }

    std::printf("%s,%d\n", kn[0].name.c_str(), kn[0].key);
}

std::string KeyConverter::getKeyName(int key) {
    for (std::size_t i = 0; i < this->kn.size(); i++)
        if (this->kn[i].key == key)
            return this->kn[i].name;

    return "";
}

int KeyConverter::getKeyId(std::string name) {
    for (std::size_t i = 0; i < this->kn.size(); i++)
        if (name.compare(this->kn[i].name) == 0)
            return this->kn[i].key;

    return 0;
}

void KeyConverter::add_key(std::string name, int key) {
    this->kn.push_back(KeyName {
        .name = name,
        .key = key
    });
}

module;
#include <glm/gtc/constants.hpp>
#include <math.h>
#include <stdlib.h>

module game;
import engine;
import std;

void handle_keyboard(Game& game) {
    auto key_handler = game.getKeyHandler();
    for (std::size_t i = 0; i < key_handler->keys.size(); i++) {
        auto k = key_handler->keys[i];

        std::string keyname = key_handler->kc->getKeyName(k.key);
        if (keyname.compare("") == 0)
            continue;

        if (keyname.compare("move.jump") == 0 && k.pressed) {
            game.getPlayer()->jump();
            continue;
        }

        if (keyname.compare("move.sprint") == 0) {
            game.getPlayer()->setSprint(k.pressed);
            continue;
        }

        if (keyname.compare("move.forward") == 0 && k.pressed) {
            game.getPlayer()->move(-cos(game.getPlayer()->get_camera()->getRotX()), 0, sin(game.getPlayer()->get_camera()->getRotX()));
            continue;
        }

        if (keyname.compare("move.left") == 0 && k.pressed) {
            game.getPlayer()->move(
                    -cos(glm::half_pi<float>() + game.getPlayer()->get_camera()->getRotX()),
                    0,
                    sin(glm::half_pi<float>() + game.getPlayer()->get_camera()->getRotX())
            );
            continue;
        }

        if (keyname.compare("move.backward") == 0 && k.pressed) {
            game.getPlayer()->move(
                    cos(game.getPlayer()->get_camera()->getRotX()),
                    0,
                    -sin(game.getPlayer()->get_camera()->getRotX())
            );
            continue;
        }

        if (keyname.compare("move.right") == 0 && k.pressed) {
            game.getPlayer()->move(
                    cos(glm::half_pi<float>() + game.getPlayer()->get_camera()->getRotX()),
                    0,
                    -sin(glm::half_pi<float>() + game.getPlayer()->get_camera()->getRotX())
            );
            continue;
        }

        if (keyname.compare("special.worldgen") == 0 && k.pressed) {
            game.getWorld()->setSeed(rand() % 2000000);
            game.getWorld()->genChunks();
            key_handler->keys.erase(key_handler->keys.begin() + i);
            continue;
        }
    }
}

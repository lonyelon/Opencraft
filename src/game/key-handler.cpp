module;
#include <glm/gtc/constants.hpp>
#include <math.h>
#include <stdlib.h>

module game;
import engine;
import std;

// TODO: Add a helper function that makes calls to functions when x pressed.
//       for example:
//       add_handler("special.worldgen", do_something_cool);
void handle_keyboard(Game& game) {
    auto key_handler = game.getKeyHandler();
    for (auto &kv : key_handler->keymap_by_name) {
        if (kv.first.compare("") == 0)
            continue;

        if (kv.first.compare("move.jump") == 0 && kv.second->pressed) {
            game.getPlayer()->jump();
            continue;
        }

        if (kv.first.compare("move.sprint") == 0) {
            game.getPlayer()->setSprint(kv.second->pressed);
            continue;
        }

        if (kv.first.compare("move.forward") == 0 && kv.second->pressed) {
            game.getPlayer()->move(-cos(game.getPlayer()->get_camera()->getRotX()), 0, sin(game.getPlayer()->get_camera()->getRotX()));
            continue;
        }

        if (kv.first.compare("move.left") == 0 && kv.second->pressed) {
            game.getPlayer()->move(
                    -cos(glm::half_pi<float>() + game.getPlayer()->get_camera()->getRotX()),
                    0,
                    sin(glm::half_pi<float>() + game.getPlayer()->get_camera()->getRotX())
            );
            continue;
        }

        if (kv.first.compare("move.backward") == 0 && kv.second->pressed) {
            game.getPlayer()->move(
                    cos(game.getPlayer()->get_camera()->getRotX()),
                    0,
                    -sin(game.getPlayer()->get_camera()->getRotX())
            );
            continue;
        }

        if (kv.first.compare("move.right") == 0 && kv.second->pressed) {
            game.getPlayer()->move(
                    cos(glm::half_pi<float>() + game.getPlayer()->get_camera()->getRotX()),
                    0,
                    -sin(glm::half_pi<float>() + game.getPlayer()->get_camera()->getRotX())
            );
            continue;
        }

        if (kv.first.compare("special.worldgen") == 0 && kv.second->pressed) {
            game.getWorld()->setSeed(rand() % 2000000);
            game.getWorld()->genChunks();
            kv.second->pressed = false;
            continue;
        }
    }
}

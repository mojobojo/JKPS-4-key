#pragma once

#ifdef linux

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

namespace LinuxInput
{
    void init();
    void update();
    bool isAvailable();
    bool isKeyPressed(int evdevCode);
    int keyToEvdevCode(sf::Keyboard::Key key);
    int mouseButtonToEvdevCode(sf::Mouse::Button button);
}

#endif
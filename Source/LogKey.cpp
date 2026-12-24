#include "../Headers/LogKey.hpp"
#include "../Headers/LinuxInput.hpp"

#include <cassert>


LogKey::LogKey(const std::string& realStr, const std::string& visualStr, sf::Keyboard::Key *key, sf::Mouse::Button *button)
: realStr(realStr)
, visualStr(visualStr)
, keyboardKey(key)
, mouseButton(button) 
, changed(false)
{ 
    assert((key && !button) || (!key && button));
}

bool LogKey::isPressed() const
{
    if (keyboardKey)
    {
#ifdef linux
        if (LinuxInput::isAvailable())
        {
            int code = LinuxInput::keyToEvdevCode(*keyboardKey);
            if (code != -1)
                return LinuxInput::isKeyPressed(code);
        }
#endif
        return sf::Keyboard::isKeyPressed(*keyboardKey);
    }
    else
#ifdef linux
        if (LinuxInput::isAvailable())
        {
            int code = LinuxInput::mouseButtonToEvdevCode(*mouseButton);
            if (code != -1)
                return LinuxInput::isKeyPressed(code);
        }
#endif
        return sf::Mouse::isButtonPressed(*mouseButton);
}

bool LogKey::resetChangedState()
{
    return changed && !(changed = false);
}
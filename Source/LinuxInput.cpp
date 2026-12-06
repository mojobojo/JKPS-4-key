#ifdef linux
#include "../Headers/LinuxInput.hpp"

#include <linux/input.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <filesystem>
#include <string>
#include <vector>


namespace fs = std::filesystem;

namespace {
    std::vector<int> gDeviceFds;
    bool gAvailable = false;
    bool gKeyState[KEY_CNT] = {};
}

namespace LinuxInput
{
    void init()
    {
        for (const auto& entry : fs::directory_iterator("/dev/input"))
        {
            std::string name = entry.path().filename().string();
            if (name.find("event") != 0)
                continue;
            int fd = open(entry.path().c_str(), O_RDONLY | O_NONBLOCK | O_CLOEXEC);
            if (fd < 0)
                continue;
            gDeviceFds.push_back(fd);
            gAvailable = true;
        }
    }

    void update()
    {
        for (int fd : gDeviceFds)
        {
            input_event ev;
            while (read(fd, &ev, sizeof(ev)) > 0)
            {
                if (ev.type == EV_KEY)
                    gKeyState[ev.code] = (ev.value != 0);
            }
        }
    }

    bool isKeyPressed(int evdevCode)
    {
        return gKeyState[evdevCode];
    }

    bool isAvailable()
    {
        return gAvailable;
    }

    int keyToEvdevCode(sf::Keyboard::Key key)
    {
        switch (key)
        {
            case sf::Keyboard::A:   return KEY_A;
            case sf::Keyboard::B:   return KEY_B;
            case sf::Keyboard::C:   return KEY_C;
            case sf::Keyboard::D:   return KEY_D;
            case sf::Keyboard::E:   return KEY_E;
            case sf::Keyboard::F:   return KEY_F;
            case sf::Keyboard::G:   return KEY_G;
            case sf::Keyboard::H:   return KEY_H;
            case sf::Keyboard::I:   return KEY_I;
            case sf::Keyboard::J:   return KEY_J;
            case sf::Keyboard::K:   return KEY_K;
            case sf::Keyboard::L:   return KEY_L;
            case sf::Keyboard::M:   return KEY_M;
            case sf::Keyboard::N:   return KEY_N;
            case sf::Keyboard::O:   return KEY_O;
            case sf::Keyboard::P:   return KEY_P;
            case sf::Keyboard::Q:   return KEY_Q;
            case sf::Keyboard::R:   return KEY_R;
            case sf::Keyboard::S:   return KEY_S;
            case sf::Keyboard::T:   return KEY_T;
            case sf::Keyboard::U:   return KEY_U;
            case sf::Keyboard::V:   return KEY_V;
            case sf::Keyboard::W:   return KEY_W;
            case sf::Keyboard::X:   return KEY_X;
            case sf::Keyboard::Y:   return KEY_Y;
            case sf::Keyboard::Z:   return KEY_Z;

            case sf::Keyboard::Num0:    return KEY_0;
            case sf::Keyboard::Num1:    return KEY_1;
            case sf::Keyboard::Num2:    return KEY_2;
            case sf::Keyboard::Num3:    return KEY_3;
            case sf::Keyboard::Num4:    return KEY_4;
            case sf::Keyboard::Num5:    return KEY_5;
            case sf::Keyboard::Num6:    return KEY_6;
            case sf::Keyboard::Num7:    return KEY_7;
            case sf::Keyboard::Num8:    return KEY_8;
            case sf::Keyboard::Num9:    return KEY_9;

            case sf::Keyboard::Escape:    return KEY_ESC;
            case sf::Keyboard::LControl:  return KEY_LEFTCTRL;
            case sf::Keyboard::RControl:  return KEY_RIGHTCTRL;
            case sf::Keyboard::LShift:    return KEY_LEFTSHIFT;
            case sf::Keyboard::RShift:    return KEY_RIGHTSHIFT;
            case sf::Keyboard::LAlt:      return KEY_LEFTALT;
            case sf::Keyboard::RAlt:      return KEY_RIGHTALT;
            case sf::Keyboard::LSystem:   return KEY_LEFTMETA;
            case sf::Keyboard::RSystem:   return KEY_RIGHTMETA;
            case sf::Keyboard::Space:     return KEY_SPACE;
            case sf::Keyboard::Enter:     return KEY_ENTER;
            case sf::Keyboard::Backspace: return KEY_BACKSPACE;
            case sf::Keyboard::Tab:       return KEY_TAB;

            case sf::Keyboard::LBracket:  return KEY_LEFTBRACE;
            case sf::Keyboard::RBracket:  return KEY_RIGHTBRACE;
            case sf::Keyboard::Semicolon: return KEY_SEMICOLON;
            case sf::Keyboard::Comma:     return KEY_COMMA;
            case sf::Keyboard::Period:    return KEY_DOT;
            case sf::Keyboard::Quote:     return KEY_APOSTROPHE;
            case sf::Keyboard::Slash:     return KEY_SLASH;
            case sf::Keyboard::Backslash: return KEY_BACKSLASH;
            case sf::Keyboard::Tilde:     return KEY_GRAVE;
            case sf::Keyboard::Equal:     return KEY_EQUAL;
            case sf::Keyboard::Hyphen:    return KEY_MINUS;

            case sf::Keyboard::PageUp:   return KEY_PAGEUP;
            case sf::Keyboard::PageDown: return KEY_PAGEDOWN;
            case sf::Keyboard::End:      return KEY_END;
            case sf::Keyboard::Home:     return KEY_HOME;
            case sf::Keyboard::Insert:   return KEY_INSERT;
            case sf::Keyboard::Delete:   return KEY_DELETE;
            case sf::Keyboard::Left:     return KEY_LEFT;
            case sf::Keyboard::Right:    return KEY_RIGHT;
            case sf::Keyboard::Up:       return KEY_UP;
            case sf::Keyboard::Down:     return KEY_DOWN;
            case sf::Keyboard::Pause:    return KEY_PAUSE;

            case sf::Keyboard::Numpad0:  return KEY_KP0;
            case sf::Keyboard::Numpad1:  return KEY_KP1;
            case sf::Keyboard::Numpad2:  return KEY_KP2;
            case sf::Keyboard::Numpad3:  return KEY_KP3;
            case sf::Keyboard::Numpad4:  return KEY_KP4;
            case sf::Keyboard::Numpad5:  return KEY_KP5;
            case sf::Keyboard::Numpad6:  return KEY_KP6;
            case sf::Keyboard::Numpad7:  return KEY_KP7;
            case sf::Keyboard::Numpad8:  return KEY_KP8;
            case sf::Keyboard::Numpad9:  return KEY_KP9;
            case sf::Keyboard::Add:      return KEY_KPPLUS;
            case sf::Keyboard::Subtract: return KEY_KPMINUS;
            case sf::Keyboard::Multiply: return KEY_KPASTERISK;
            case sf::Keyboard::Divide:   return KEY_KPSLASH;

            case sf::Keyboard::F1:   return KEY_F1;
            case sf::Keyboard::F2:   return KEY_F2;
            case sf::Keyboard::F3:   return KEY_F3;
            case sf::Keyboard::F4:   return KEY_F4;
            case sf::Keyboard::F5:   return KEY_F5;
            case sf::Keyboard::F6:   return KEY_F6;
            case sf::Keyboard::F7:   return KEY_F7;
            case sf::Keyboard::F8:   return KEY_F8;
            case sf::Keyboard::F9:   return KEY_F9;
            case sf::Keyboard::F10:  return KEY_F10;
            case sf::Keyboard::F11:  return KEY_F11;
            case sf::Keyboard::F12:  return KEY_F12;
            case sf::Keyboard::F13:  return KEY_F13;
            case sf::Keyboard::F14:  return KEY_F14;
            case sf::Keyboard::F15:  return KEY_F15;

            default: return -1;
        }
    }

    int mouseButtonToEvdevCode(sf::Mouse::Button button)
    {
        switch (button)
        {
            case sf::Mouse::Left:     return BTN_LEFT;
            case sf::Mouse::Right:    return BTN_RIGHT;
            case sf::Mouse::Middle:   return BTN_MIDDLE;
            case sf::Mouse::XButton1: return BTN_SIDE;
            case sf::Mouse::XButton2: return BTN_EXTRA;

            default: return -1;
        }
    }
}

#endif

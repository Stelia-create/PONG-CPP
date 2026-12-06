#include "Clavier.hpp"

#ifdef _WIN32
#include <windows.h>
#include <cctype>
#include <cstring>

bool toucheEnfoncee(const char* nom)
{
    HWND fenetre = FindWindowA(nullptr, "Pong");

    if (fenetre != nullptr && GetForegroundWindow() != fenetre)
    {
        return false;
    }

    int code;

    if (std::strcmp(nom, "Up") == 0)
    {
        code = VK_UP;
    }
    else if (std::strcmp(nom, "Down") == 0)
    {
        code = VK_DOWN;
    }
    else
    {
        code = std::toupper(static_cast<unsigned char>(nom[0]));
    }

    return (GetAsyncKeyState(code) & 0x8000) != 0;
}
#elif defined(__linux__)
#include <X11/Xlib.h>

bool toucheEnfoncee(const char* nom)
{
    static Display* ecran = XOpenDisplay(nullptr);

    if (ecran == nullptr)
    {
        return false;
    }

    KeyCode code = XKeysymToKeycode(ecran, XStringToKeysym(nom));

    if (code == 0)
    {
        return false;
    }

    char touches[32];
    XQueryKeymap(ecran, touches);

    return (touches[code / 8] >> (code % 8)) & 1;
}
#else
bool toucheEnfoncee(const char*)
{
    return false;
}
#endif

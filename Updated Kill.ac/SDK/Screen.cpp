#include "pch.h"

int  Screen::GetWidth()
{
    ILCall(int, int (*)(), "Screen", "get_width", -1, "UnityEngine");
}

int Screen::GetHeight()
{
    ILCall(int, int (*)(), "Screen", "get_height", -1, "UnityEngine");
}
#include "pch.h"

CColor::CColor() : r(0.f), g(0.f), b(0.f), a(0.f)
{
}

CColor::CColor(int red, int green, int blue, int alpha /*= 255*/) :
    r(to_value(red)), g(to_value(green)), b(to_value(blue)), a(to_value(alpha))
{
}

CColor::CColor(float red, float green, float blue, float alpha /*= 1.f*/) :
    r(red), g(green), b(blue), a(alpha)
{
}

CColor::CColor(const CColor& color) :
    r(color.r), g(color.g), b(color.b), a(color.a)
{
}

float* CColor::to_array()
{
    return reinterpret_cast<float*>(this);
}

const float* CColor::to_array() const
{
    return reinterpret_cast<const float*>(this);
}

uint32_t CColor::to_uint32() const
{
    return 0;
}

CColor& CColor::operator=(const CColor& color)
{
    r = color.r;
    g = color.g;
    b = color.b;
    a = color.a;
    return *this;
}

float& CColor::operator[](size_t index)
{
    const auto data = to_array();
    return data[index];
}

float CColor::operator[](size_t index) const
{
    const auto data = to_array();
    return data[index];
}

CColor CColor::transparent()
{
    return { 0.f, 0.f, 0.f, 0.f };
}

CColor CColor::black(float alpha /*= 1.f*/)
{
    return { 0.f, 0.f, 0.f, alpha };
}

CColor CColor::white(float alpha /*= 1.f*/)
{
    return { 1.f, 1.f, 1.f, alpha };
}

CColor CColor::grey(float alpha /*= 1.f*/)
{
    return { 0.5f, 0.5f, 0.5f, alpha };
}

CColor CColor::red(float alpha /*= 1.f*/)
{
    return { 1.f, 0.f, 0.f, alpha };
}

CColor CColor::green(float alpha /*= 1.f*/)
{
    return { 0.f, 1.f, 0.f, alpha };
}

CColor CColor::blue(float alpha /*= 1.f*/)
{
    return { 0.f, 0.f, 1.f, alpha };
}

CColor CColor::yellow(float alpha /*= 1.f*/)
{
    return { 1.f, 1.f, 0.f, alpha };
}

CColor CColor::orange(float alpha /*= 1.f*/)
{
    return { 1.f, 0.5f, 0.f, alpha };
}

CColor CColor::cyan(float alpha /*= 1.f*/)
{
    return { 0.f, 0.5f, 1.f, alpha };
}
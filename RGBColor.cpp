#include "RGBColor.h"
#include <math.h>
#include <types.h>

RGBColor::RGBColor()
{
    Initialize(0, 0, 0, 0);
}

RGBColor::RGBColor(RGBColorChanel r, RGBColorChanel g, RGBColorChanel b)
{
    Initialize(r, g, b, 255);
}

RGBColor::RGBColor(RGBColorChanel r, RGBColorChanel g, RGBColorChanel b, RGBColorChanel a)
{
    Initialize(r, g, b, a);
}

void RGBColor::Initialize(RGBColorChanel r, RGBColorChanel g, RGBColorChanel b, RGBColorChanel a)
{
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
}

double RGBColor::Blend_Color_Value(double a, double b, double t)
{
    return sqrt((1 - t) * a * a + t * b * b);
}

double RGBColor::Blend_Alpha_Value(double a, double b, double t)
{
    return (1 - t) * a + t * b;
}

RGBColor* RGBColor::Blend(RGBColor rgb, double t)
{
    constexpr double MX = 255.0;
    auto r = Blend_Color_Value(this->r / MX, rgb.r / MX, t) * MX;
    auto g = Blend_Color_Value(this->g / MX, rgb.g / MX, t) * MX;
    auto b = Blend_Alpha_Value(this->b / MX, rgb.b / MX, t) * MX;
    auto a = Blend_Alpha_Value(this->a / MX, rgb.a / MX, t) * MX;

    return new RGBColor(r, g, b, a);
}



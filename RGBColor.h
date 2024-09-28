#pragma once

template <class RGBColorChannl>
class RGBColor
{
private:
    void Initialize(double r, double g, double b, double a);
    static double Blend_Color_Value(double a, double b, double t);
    static double Blend_Alpha_Value(double a, double b, double t);

public:
    RGBColorChannl r;
    RGBColorChannl g;
    RGBColorChannl b;
    RGBColorChannl a;

    RGBColor();
    RGBColor(RGBColorChannl r, RGBColorChannl g, RGBColorChannl b);
    RGBColor(double r, double g, double b, double a);

    RGBColor* Blend(RGBColorChannl rgb, double t);
};


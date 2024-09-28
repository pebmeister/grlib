#pragma once

template <class RGBColorChanel>
class RGBColor
{
private:
    void Initialize(double r, double g, double b, double a);
    static double Blend_Color_Value(double a, double b, double t);
    static double Blend_Alpha_Value(double a, double b, double t);

public:
    RGBColorChanel r;
    RGBColorChanel g;
    RGBColorChanel b;
    RGBColorChanel a;

    double r_normal();
    double g_normal();
    double b_normal();
    double a_normal();

    RGBColor();
    RGBColor(RGBColorChanel r, RGBColorChanel g, RGBColorChanel b);
    RGBColor(RGBColorChanel r, RGBColorChanel g, RGBColorChanel b, RGBColorChanel a);

    RGBColor* Blend(RGBColorChanel rgb, double t);
};


#pragma once
class RGBColor
{
private:
    void Initialize(double r, double g, double b, double a);
    static double Blend_Color_Value(double a, double b, double t);
    static double Blend_Alpha_Value(double a, double b, double t);

public:
    double r;
    double g;
    double b;
    double a;

    RGBColor();
    RGBColor(double r, double g, double b);
    RGBColor(double r, double g, double b, double a);

    RGBColor* Blend(RGBColor rgb, double t);
};


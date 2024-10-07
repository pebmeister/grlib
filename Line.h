#pragma once

#ifndef __LINE_INC__
#define __LINE_INC__

#include <vector>
#include "Point.h"

class Line
{
private:
    Point pt0;
    Point pt1;

    void Initialize(Point& pt0, Point& pt1)
    {
        this->pt0 = pt0;
        this->pt1 = pt1;
        this->CalcPoints();
    }

    void CalcPoints()
    {
        this->points.clear();

        auto x0 = this->pt0.x;
        auto y0 = this->pt0.y;
        auto x1 = this->pt1.x;
        auto y1 = this->pt1.y;

        auto dx = abs(x1 - x0);
        auto sx = (x0 < x1) ? 1 : -1;

        auto dy = -abs(y1 - y0);
        auto sy = (y0 < y1) ? 1 : -1;

        auto err = dx + dy;
        auto e2 = 0; // error value e_xy

        while (true)
        {
            this->points.push_back(Point(x0, y0));

            if (x0 == x1 && y0 == y1)
                return;

            e2 = 2 * err;
            if (e2 >= dy)
            {
                err += dy;
                x0 += sx;    // e_xy + e_x > 0
            }

            if (e2 <= dx)
            {
                err += dx;
                y0 += sy;   // e_xy + e_y < 0
            }
        }
    }

public:
    std::vector<Point> points;

    Line(Point& pt0, Point& pt1)
    {
        Initialize(pt0, pt1);
    }

    Line(Point pt0, Point pt1)
    {
        Initialize(pt0, pt1);
    }

    bool Equals(Line& other)
    {
        return
            (this->pt0 == other.pt0 && this->pt1 == other.pt1) ||
            (this->pt1 == other.pt0 && this->pt0 == other.pt1);
    }

    void Offset(Point& pt)
    {
        this->Offset(pt.x, pt.y);
    }

    void Offset(int x, int y)
    {
        this->pt0.Offset(x, y);
        this->pt1.Offset(x, y);
        this->CalcPoints();
    }

    void MoveTo(Point& pt)
    {
        this->MoveTo(pt.x, pt.y);
    }

    void MoveTo(int x, int y)
    {
        auto dx = x - this->pt0.x;
        auto dy = y - this->pt0.y;
        this->Offset(dx, dy);
    }

    bool operator==(Line& other)
    {
        return this->Equals(other);
    }

    bool operator!=(Line& other)
    {
        return !this->Equals(other);
    }

    friend std::ostream& operator << (std::ostream& out, const Line& c)
    {
        for (auto& pt : c.points)
            out << '[' << pt.x << ", " << pt.y << "]\n";
        return out;
    }

    friend std::istream& operator >> (std::istream& in, Line& c)
    {
        in >> c.pt0;
        in >> c.pt1;
        c.CalcPoints();
        return in;
    }
};

#endif

#pragma once

#ifndef __POINT_INC__
#define __POINT_INC__

#include <istream>
#include <ostream>

class Point
{
public:
    int x;
    int y;

    Point()
    {
        Point(0, 0);
    }

    Point(int x, int y)
    {
        this->x = x;
        this->y = y;
    }

    bool Equals(Point& other) const
    {
        return this->x == other.x && this->y == other.y;
    }

    void Offset(Point& pt)
    {
        this->Offset(pt.x, pt.y);
    }

    void Offset(int x, int y)
    {
        this->x += x;
        this->y += y;
    }

    void Set(int x, int y)
    {
        this->x = x;
        this->y = y;
    }

    bool operator==(Point& other)
    {
        return this->Equals(other);
    }

    bool operator!=(Point& other)
    {
        return !this->Equals(other);
    }

    Point operator+(Point other) const
    {
        Point pt = *this;
        pt.Offset(other);
        return pt;
    }

    Point operator+(Point& other) const
    {
        Point pt = *this;
        pt.Offset(other);
        return pt;
    }

    Point operator-(Point& other) const
    {
        Point pt = *this;
        Point off = Point(-other.x, -other.y);
        pt.Offset(off);
        return off;
    }

    Point operator-(Point other) const
    {
        Point pt = *this;
        Point off = Point(-other.x, -other.y);
        pt.Offset(off);
        return off;
    }

    void operator+=(Point& other)
    {
        Offset(other);
    }

    void operator-=(Point& other)
    {
        Point off = Point(-other.x, -other.y);
        Offset(off);
    }

    friend std::ostream& operator << (std::ostream& out, const Point& c)
    {
        out << c.x << ' ' << c.y;
        return out;
    }

    friend std::istream& operator >> (std::istream& in, Point& c)
    {
        in >> c.x;
        in >> c.y;
        return in;
    }
};

#endif

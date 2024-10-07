#pragma once

#ifndef __RGB_INC__
#define __RGB_INC__

typedef long double FLOAT;

#include <assert.h>
#include <iomanip>
#include <iostream>
#include <math.h>
#include <stdint.h>
#include <vector>

template <class RGBColorChanel>
class _RGB_
{
private:
	RGBColorChanel MX = (RGBColorChanel)-1;

	void Initialize(RGBColorChanel r, RGBColorChanel g, RGBColorChanel b, RGBColorChanel a)
	{
		assert(r >= 0 && r <= this->MX);
		assert(g >= 0 && g <= this->MX);
		assert(b >= 0 && b <= this->MX);
		assert(a >= 0 && a <= this->MX);

		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;

		this->r_normal = (FLOAT)r / (FLOAT)this->MX;
		this->g_normal = (FLOAT)g / (FLOAT)this->MX;
		this->b_normal = (FLOAT)b / (FLOAT)this->MX;
		this->a_normal = (FLOAT)a / (FLOAT)this->MX;
	}

	static FLOAT UnBlend_Color_Value(FLOAT c, FLOAT a, FLOAT t)
	{
		// HELP FROM https://www.freemathhelp.com/equation-solver/

		assert(c >= 0 && c <= 1);
		assert(a >= 0 && a <= 1);
		assert(t >= 0 && t <= 1);

		auto c2 = c * c;
		auto a2 = a * a;

		auto b = sqrt(t * ((c2 - a2) + (a2 * t))) / t;
		if (isnan(b))
			b = 0;
		return b;
	}

	static FLOAT Blend_Color_Value(FLOAT a, FLOAT b, FLOAT t)
	{
		assert(a >= 0 && a <= 1);
		assert(b >= 0 && b <= 1);
		assert(t >= 0 && t <= 1);

		auto c = sqrt((1 - t) * a * a + t * b * b);
		if (isnan(c))
			c = 0;
		return c;
	}

	static FLOAT Blend_Alpha_Value(FLOAT a, FLOAT b, FLOAT t)
	{
		assert(a >= 0 && a <= 1);
		assert(b >= 0 && b <= 1);
		assert(t >= 0 && t <= 1);
		auto c = (1 - t) * a + t * b;

		if (isnan(c))
			c = 0;
		return c;
	}

	static FLOAT UnBlend_Alpha_Value(FLOAT c, FLOAT a, FLOAT t)
	{
		assert(c >= 0 && c <= 1);
		assert(a >= 0 && a <= 1);
		assert(t >= 0 && t <= 1);
		auto b = c / t - a / t + a;

		if (isnan(b))
			b = 0;
		return b;
	}

	static FLOAT Blend_Threshold_Value(FLOAT a, FLOAT b, FLOAT c)
	{
		assert(a >= 0 && a <= 1);
		assert(b >= 0 && b <= 1);
		assert(c >= 0 && c <= 1);

		auto a2 = a * a;
		auto c2 = c * c;
		auto ba = (b + a) * (b - a);

		auto t = (c2 / ba) - (a2 / ba);

		if (isnan(t))
			t = 0;

		return t;
	}

public:
	RGBColorChanel r;
	RGBColorChanel g;
	RGBColorChanel b;
	RGBColorChanel a;

	FLOAT r_normal;
	FLOAT g_normal;
	FLOAT b_normal;
	FLOAT a_normal;

	_RGB_()
	{
		Initialize(0, 0, 0, 0);
	}

	_RGB_(RGBColorChanel r, RGBColorChanel g, RGBColorChanel b)
	{
		Initialize(r, g, b, (RGBColorChanel)MX);
	}

	_RGB_(RGBColorChanel r, RGBColorChanel g, RGBColorChanel b, RGBColorChanel a)
	{
		Initialize(r, g, b, a);
	}

	operator _RGB_<uint8_t>() const 
	{ 
		const uint8_t mx = UINT8_MAX;
		auto r = (uint8_t)round(this->r_normal * mx);
		auto g = (uint8_t)round(this->g_normal * mx);
		auto b = (uint8_t)round(this->b_normal * mx);
		auto a = (uint8_t)round(this->a_normal * mx);

		return _RGB_<uint8_t>(r, g, b, a);
	}

	operator _RGB_<uint16_t>() const
	{
		const uint16_t mx = UINT16_MAX;
		auto r = (uint16_t)round(this->r_normal * mx);
		auto g = (uint16_t)round(this->g_normal * mx);
		auto b = (uint16_t)round(this->b_normal * mx);
		auto a = (uint16_t)round(this->a_normal * mx);

		return _RGB_<uint16_t>(r, g, b, a);
	}

	operator _RGB_<uint32_t>() const
	{
		const uint32_t mx = UINT32_MAX;
		auto r = (uint32_t)round(this->r_normal * mx);
		auto g = (uint32_t)round(this->g_normal * mx);
		auto b = (uint32_t)round(this->b_normal * mx);
		auto a = (uint32_t)round(this->a_normal * mx);

		return _RGB_<uint32_t>(r, g, b, a);
	}

	operator _RGB_<uint64_t>() const
	{
		const uint64_t mx = UINT64_MAX;
		auto r = (uint64_t)round(this->r_normal * mx);
		auto g = (uint64_t)round(this->g_normal * mx);
		auto b = (uint64_t)round(this->b_normal * mx);
		auto a = (uint64_t)round(this->a_normal * mx);

		return _RGB_<uint64_t>(r, g, b, a);
	}

	_RGB_ Blend(_RGB_& rgb, FLOAT t)
	{
		auto r = round(Blend_Color_Value(this->r_normal, rgb.r_normal, t) * this->MX);
		auto g = round(Blend_Color_Value(this->g_normal, rgb.g_normal, t) * this->MX);
		auto b = round(Blend_Color_Value(this->b_normal, rgb.b_normal, t) * this->MX);
		auto a = round(Blend_Alpha_Value(this->a_normal, rgb.a_normal, t) * this->MX);

		return _RGB_((RGBColorChanel)r, (RGBColorChanel)g, (RGBColorChanel)b, (RGBColorChanel)a);
	}

	_RGB_ UnBlend(_RGB_& rgb, FLOAT t)
	{
		auto r = round(UnBlend_Color_Value(this->r_normal, rgb.r_normal, t) * this->MX);
		auto g = round(UnBlend_Color_Value(this->g_normal, rgb.g_normal, t) * this->MX);
		auto b = round(UnBlend_Color_Value(this->b_normal, rgb.b_normal, t) * this->MX);
		auto a = round(UnBlend_Alpha_Value(this->a_normal, rgb.a_normal, t) * this->MX);

		return _RGB_((RGBColorChanel)r, (RGBColorChanel)g, (RGBColorChanel)b, (RGBColorChanel)a);
	}

	FLOAT Blend_Threshold(_RGB_& rgba, _RGB_& rgbb)
	{
		this->r_normal = (FLOAT)this->r / (FLOAT)this->MX;
		this->g_normal = (FLOAT)this->g / (FLOAT)this->MX;
		this->b_normal = (FLOAT)this->b / (FLOAT)this->MX;
		this->a_normal = (FLOAT)this->a / (FLOAT)this->MX;

		auto r = Blend_Threshold_Value(rgba.r_normal, rgbb.r_normal, this->r_normal);
		return r;
	}

	void print()
	{
		using namespace std;
		cout <<
			(uint64_t)this->r << ", " <<
			(uint64_t)this->g << ", " <<
			(uint64_t)this->b <<
			"\n";
	}

	std::vector <_RGB_> ColorRamp(_RGB_& end, int steps)
	{
		std::vector<_RGB_> values;
		values.push_back(*this);
		for (auto i = 1; i < steps; i++)
		{
			FLOAT t = (FLOAT)i / ((FLOAT)steps - 1);
			values.push_back(Blend(end, t));
		}
		return values;
	}

	bool Equals(_RGB_& other) const
	{
		const FLOAT tolerance = 1e-323;
		return
			(abs(this->r_normal - other.r_normal) < tolerance) &&
			(abs(this->g_normal - other.g_normal) < tolerance) &&
			(abs(this->b_normal - other.b_normal) < tolerance) &&
			(abs(this->a_normal - other.a_normal) < tolerance);
 	}

	bool operator==(_RGB_& other)
	{
		return Equals(other);
	}

	bool operator!=(_RGB_& other)
	{
		return !Equals(other);
	}

	_RGB_ operator+(_RGB_& other)
	{
		return this->Blend(other, 0.5);
	}

	_RGB_ operator-(_RGB_& other)
	{
		return this->UnBlend(other, 0.5);
	}
	
	void operator+=(_RGB_&& other)
	{
		this->Blend(other, 0.5);
	}

	void operator-=(_RGB_&& other)
	{
		this->UnBlend(other, 0.5);
	}

	friend std::ostream& operator << (std::ostream& out, const _RGB_& c)
	{
		using namespace std;
		auto w = sizeof(c.r) * 2;
		out << '[' <<
			'$' << hex << uppercase << setfill('0') << setw(w) << (int)c.r << ' ' <<
			'$' << hex << uppercase << setfill('0') << setw(w) << (int)c.g << ' ' <<
			'$' << hex << uppercase << setfill('0') << setw(w) << (int)c.b << ' ' <<
			'$' << hex << uppercase << setfill('0') << setw(w) << (int)c.a <<
			']' <<
			dec << setw(0) << setfill(' ');
		return out;
	}

	friend std::istream& operator >> (std::istream& in, _RGB_& c)
	{
		unsigned int r, g, b, a;
		in >> r;
		in >> g;
		in >> b;
		in >> a;
		c.Initialize(r, g, b, a);

		return in;
	}
};

typedef _RGB_<uint64_t> RGB;
typedef _RGB_<uint8_t> RGB8;
typedef _RGB_<uint16_t> RGB16;
typedef _RGB_<uint32_t> RGB32;
typedef _RGB_<uint64_t> RGB64;

#endif

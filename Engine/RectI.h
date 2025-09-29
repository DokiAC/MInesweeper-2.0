#pragma once

#include "Vei2.h"

class RectI {
public:
	RectI() = default;
	RectI(int left_in, int right_in, int top_in, int bottom_in);
	RectI(const Vei2& topleft, const Vei2& bottomright);
	RectI(const Vei2& topleft, int width, int height);
	bool IsOverlappingWith(const RectI& other) const;
	static RectI FromCenter(const Vei2& center, int halfwidth, int halfheight);
	RectI GetExpanded(int offset) const;
	Vei2 GetCenter() const;
	bool IsContainedBy(const RectI& other) const;
	bool Contains(const Vei2& point) const;	//tests if rectangle has a point (specific pixel)
public:
	int left;
	int right;
	int top;
	int bottom;
};












































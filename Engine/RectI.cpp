#include "RectI.h"

RectI::RectI(int left_in, int right_in, int top_in, int bottom_in)
	:
	left(left_in),
	right(right_in),
	top(top_in),
	bottom(bottom_in)
{
}

RectI::RectI(const Vei2& topleft, const Vei2& bottomright)
	:
	RectI(topleft.x, bottomright.x, topleft.y, bottomright.y)
{
}

RectI::RectI(const Vei2& topleft, int width, int height)
	:
	RectI(topleft, topleft + Vei2(width, height))
{
}

bool RectI::IsOverlappingWith(const RectI& other) const {
	return right > other.left && left < other.right &&
		top < other.bottom && bottom > other.top;
}

RectI RectI::FromCenter(const Vei2& center, int halfwidth, int halfheight) {
	const Vei2 half(halfwidth, halfheight);
	return RectI(center - half, center + half);
}

RectI RectI::GetExpanded(int offset) const {
	return RectI(left - offset, right + offset, top - offset, bottom + offset);
}

Vei2 RectI::GetCenter() const {
	return Vei2((left + right) / 2, (top + bottom) / 2);
}

bool RectI::IsContainedBy(const RectI& other) const {
	return left <= other.left && right <= other.right &&
		top >= other.top && bottom <= other.bottom;
}

bool RectI::Contains(const Vei2& point) const {
	return point.x >= left && point.x < right && point.y >= top && point.y < bottom;
}
































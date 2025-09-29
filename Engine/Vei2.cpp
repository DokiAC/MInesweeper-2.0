#include "Vei2.h"
#include <cmath>

Vei2::Vei2(int in_x, int in_y)
	:
	x(in_x),
	y(in_y)
{
}

Vei2 Vei2::operator+(const Vei2& rhs) const {
	return Vei2(x + rhs.x, y + rhs.y);
}

Vei2& Vei2::operator+=(const Vei2& rhs) {
	x += rhs.x;
	y += rhs.y;
	return *this;
}

Vei2 Vei2::operator*(int rhs) const {
	return Vei2(x * rhs, y * rhs);
}

Vei2& Vei2::operator*=(int rhs) {
	return *this = *this * rhs;
}

Vei2 Vei2::operator-(const Vei2& rhs) const {
	return Vei2(x - rhs.x, y - rhs.y);
}

Vei2& Vei2::operator-=(const Vei2& rhs) {
	x = x - rhs.x;
	y = y - rhs.y;
	return *this;
}

Vei2 Vei2::operator/(int rhs) const {
	return Vei2(x / rhs, y / rhs);
}

Vei2& Vei2::operator/=(int rhs) {
	return *this = *this / rhs;
}

int Vei2::GetLength() const {
	return std::sqrt(GetLengthSq());
}

int Vei2::GetLengthSq() const {
	return x * x + y * y;
}






































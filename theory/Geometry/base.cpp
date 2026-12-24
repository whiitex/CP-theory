// Created by pasqu on 05/09/2025.
#include <bits/stdc++.h>
using namespace std;

// Point template and constants

constexpr long double EPS = 1e-9L;
template <class T> int sgn(T x) { return (x > 0) - (x < 0); }
template<class T> struct pt {
	T x, y;
	bool operator==(const pt &p) const { return x == p.x and y == p.y; }
	bool operator<(const pt &p) const { return tie(x,y) < tie(p.x,p.y); }
	pt operator+(const pt& p) const { return {x + p.x, y + p.y}; }
	pt operator-(const pt& p) const { return {x - p.x, y - p.y}; }
	pt operator*(T k) const { return {x * k, y * k}; }
	pt operator/(T k) const { return {x / k, y / k}; }  // FLOATING POINT

	T dot(const pt & p) const { return x*p.x + y*p.y; }
	T cross(const pt & p) const { return x * p.y - y * p.x; }
	T cross(pt a, pt b) const { return (a - *this).cross(b - *this); }

	T distsq(const pt& p) const { return (x-p.x)*(x-p.x) + (y-p.y)*(y-p.y); }
	long double dist(const pt& p) const { return sqrtl(this->distsq(p)); }
	T manhattan(const pt& p) const { return abs(x - p.x) + abs(y - p.y); }
	pt _rotate(pt p, long double a) const { return pt(p.x*cosl(a)-p.y*sinl(a), p.x*sinl(a)+p.y*cosl(a)); }
	pt rotate_wrt(long double a, pt ref) { return ref + _rotate(*this - ref, a); }

	friend ostream& operator<<(ostream& os, const pt& p) { os << "(" << p.x << ", " << p.y << ")"; return os; }
};

// smaller angle in B in radians [0, π)
const long double PI = acosl(-1.0L);
template<class P> long double angle3pt(P a, P b, P c) {
	long double dotp = (long double)(a-b).dot(c-b);
	long double crsp = (long double)(a-b).cross(c-b);
	return fabsl(atan2l(crsp, dotp));
}

// sort points ccw wrt to (0,0)
template <class P> bool half(const P &p) { return (p.y > 0 || (p.y == 0 && p.x > 0)); }
template <class P> bool cmp(const P &a, const P &b) {
	bool ha = half(a), hb = half(b);
	return (ha != hb) ? ha > hb : a.cross(b) > 0;
}

// projection of point p on line ax + by + c = 0
template<class P> P projOnLine(P p, double a, double b, double c) {
	double d = (a * p.x + b * p.y + c) / (a*a + b*b);
	return {p.x - a * d, p.y - b * d};
}
// projection of point p on line defined by points a and b
template<class P> P projOnLine(P p, P a, P b) {
	P ab = b - a;
	double t = (p - a).dot(b-a) / ab.dot(b-a);
	return a + ab * t;
}
// reflection of point p over line defined by points a and b
template<class P> P reflectOverLine(P p, P a, P b) {
	P proj = projOnLine(p, a, b);
	return proj * 2 - p;
}

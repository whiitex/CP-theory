// Created by pasqu on 06/09/2025.
#include <bits/stdc++.h>
using namespace std;


struct pt {
	long double x, y;
	pt operator+(const pt& p) const { return {x + p.x, y + p.y}; }
	pt operator-(const pt& p) const { return {x - p.x, y - p.y}; }
	pt operator*(long double k) const { return {x * k, y * k}; }
	pt operator/(long double k) const { return {x / k, y / k}; }  // FLOATING POINT

	friend ostream& operator<<(ostream& os, const pt& p) { os << "(" << p.x << ", " << p.y << ")"; return os; }

	bool operator==(const pt &p) const { return x == p.x and y == p.y; }
	bool operator<(const pt &p) const { return tie(x,y) < tie(p.x,p.y); }

	long long dot(const pt & p) const { return x*p.x + y*p.y; }
	long long cross(const pt & p) const { return x * p.y - y * p.x; }
	long double cross(pt a, pt b) const { return (a-*this).cross(b-*this); }
	/* custom cross, dealing with axis-aligned vectors */
	// long long cross(const pt & p) const { return (y == 0 and p.y == 0 ? x - p.x : x == 0 and p.x == 0 ? p.y - y : x * p.y - y * p.x); }
	long double dist(const pt& p) const { return sqrtl(pow(x - p.x, 2) + pow(y - p.y, 2)); }
	long double distsq(const pt& p) const { return pow(x - p.x, 2) + pow(y - p.y, 2); }
};


// more reliable for collinear points - use this always
vector<pt> convexHull(vector<pt>& pts) {
	if (pts.size() <= 1) return pts;
	sort(pts.begin(), pts.end());
	vector<pt> h(pts.size() +1);
	int s = 0, t = 0;
	for (int it = 2; it--; s = --t, reverse(pts.begin(), pts.end())) {
		for (pt p : pts) {
			while (t >= s + 2 && h[t-2].cross(h[t-1], p) <= 0) t--;
			h[t++] = p;
		}
	}
	return {h.begin(), h.begin() + t - (t == 2 && h[0] == h[1])};
}



/* Graham's scan Algorithm
 * Time complexity: O(n log n)
 * Computes the convex hull of a set of points in CCW (or CW) order
 * If include_collinear is true, the convex hull will include collinear points
 * Returns the points in CCW order, starting from the point with the lowest y-coordinate
 *
 * collinear, cw, cww are helper functions
 * only convex_hull is needed outside the struct
 */
struct ConvexHull {
	ConvexHull() = default;

	// true if 3 points are collinear
	static bool collinear(pt a, pt b, pt c) { return orientation(a, b, c) == 0; }

	// true if 3 points make a clockwise turn
	static bool cw(pt a, pt b, pt c, bool include_collinear) {
		int o = orientation(a, b, c);
		return o < 0 || (include_collinear && o == 0);
	}

	// true if 3 points make a counter-clockwise turn
	static bool ccw(pt a, pt b, pt c, bool include_collinear) {
		int o = orientation(a, b, c);
		return o > 0 || (include_collinear && o == 0);
	}

	// default orientation is CCW
	static vector<pt> convex_hull(vector<pt> a, bool include_collinear =  , bool ccw_turn = true) {
		pt p0 = *min_element(a.begin(), a.end(), [](pt a, pt b) -> bool { // find bottom left point
			return make_pair(a.y, a.x) < make_pair(b.y, b.x);
		});
		sort(a.begin(), a.end(), [&p0, &ccw_turn](const pt& a, const pt& b) -> bool { // sort by angle with p0
			int o = orientation(p0, a, b);
			if (o == 0) return p0.distsq(a) < p0.distsq(b);
			return (ccw_turn ? o > 0 : o < 0);
		});
		if (include_collinear) {
			int i = (int)a.size()-1;
			while (i >= 0 && collinear(p0, a[i], a.back())) i--;
			reverse(a.begin()+i+1, a.end());
		}

		vector<pt> st;
		for (int i=0; i<(int)a.size(); i++) {
			if (ccw_turn) while (st.size() > 1 && !ccw(st[st.size()-2], st.back(), a[i], include_collinear)) st.pop_back();
			else while (st.size() > 1 && !cw(st[st.size()-2], st.back(), a[i], include_collinear)) st.pop_back();
			st.push_back(a[i]);
		}

		if (include_collinear == false && st.size() == 2 && st[0] == st[1]) st.pop_back();

		return st;
	}

private:
	static int orientation(pt a, pt b, pt c) {
		auto v = (b-a).cross(c-a);
		if (v < 0) return -1; // clockwise
		if (v > 0) return +1; // counter-clockwise
		return 0;
	}
};

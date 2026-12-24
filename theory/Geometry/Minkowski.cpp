// Created by pasqu on 06/09/2025.
#include <bits/stdc++.h>
using namespace std;


struct pt {
	long long x, y;
	pt operator+(const pt& p) const { return {x + p.x, y + p.y}; }
	pt operator-(const pt& p) const { return {x - p.x, y - p.y}; }
	pt operator*(long long k) const { return {x * k, y * k}; }
	pt operator/(long long k) const { return {x / k, y / k}; }  // FLOATING POINT

	friend ostream& operator<<(ostream& os, const pt& p) { os << "(" << p.x << ", " << p.y << ")"; return os; }

	bool operator==(const pt &p) const { return x == p.x and y == p.y; }
	bool operator<(pt p) const { return tie(x,y) < tie(p.x,p.y); }

	long long cross(const pt & p) const { return x * p.y - y * p.x; }
	long double cross(pt a, pt b) const { return (a-*this).cross(b-*this); }
	/* custom cross, dealing with axis-aligned vectors */
	// long long cross(const pt & p) const { return (y == 0 and p.y == 0 ? x - p.x : x == 0 and p.x == 0 ? p.y - y : x * p.y - y * p.x); }
	long double dist(const pt& p) const { return sqrtl(pow(x - p.x, 2) + pow(y - p.y, 2)); }
	long double distsq(const pt& p) const { return pow(x - p.x, 2) + pow(y - p.y, 2); }
	long long manhattan(const pt& p) const { return abs(x - p.x) + abs(y - p.y); }
};

template<class T> void reorder_polygon(vector<T> &P){
	size_t pos = 0;
	for(size_t i = 1; i < P.size(); i++){
		if(P[i].y < P[pos].y ||(P[i].y == P[pos].y && P[i].x < P[pos].x))
			pos = i;
	} rotate(P.begin(), P.begin() + pos, P.end());
}
template<class T> vector<T> minkowski(vector<T> P, vector<T> Q){
	reorder_polygon(P); reorder_polygon(Q);
	P.push_back(P[0]); P.push_back(P[1]);
	Q.push_back(Q[0]); Q.push_back(Q[1]);
	vector<T> result;
	size_t i = 0, j = 0;
	while(i < P.size() - 2 || j < Q.size() - 2){
		result.push_back(P[i] + Q[j]);
		auto cross = (P[i + 1] - P[i]).cross(Q[j + 1] - Q[j]);
		if(cross >= 0 && i < P.size() - 2) ++i;
		if(cross <= 0 && j < Q.size() - 2) ++j;
	} return result;
}
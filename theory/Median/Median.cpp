#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;


int median(vector<int>& vec) {
	int l = -INF, r = INF;
	while (l < r) {
		int mid = l + r + 1 >> 1, check = 0;

		for (int i: vec) check += 2 * (i >= mid) -1;

		if (check > 0) l = mid;
		else r = mid - 1;
	}

	return l;
}
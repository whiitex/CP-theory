// Created by pasqu on 13/06/2025.

#include <bits/stdc++.h>
using namespace std;

const int INF = (int)8e18;
int check(int x) { return 0; }

/**
 * Find MAX value in an ∩ shape curve using ternary search.
 */
int ternary_max() {

	// find highest value in inverce U shape
	int l = 0, r = INF;
	while (l + 1 < r) {
		int x1 = (2 * l + r) / 3;
		int x2 = (l + 2 * r) / 3;

		int c1 = check(x1);
		int c2 = check(x2);

		if (c1 == c2) l = x1, r = x2;
		if (c1 > c2) r = x2 - 1;
		else l = x1 + 1;
	}

	int ans = max({check(l), check(l-1), check(l+1)});
	return ans;
}

/**
 * Find MIN value in a U shape curve using ternary search.
 */
int ternary_min() {
	int l = 0, r = INF;
	while (l + 1 < r) {
		int x1 = (2 * l + r) / 3;
		int x2 = (l + 2 * r) / 3;

		int c1 = check(x1);
		int c2 = check(x2);

		if (c1 == c2) l = x1, r = x2;
		if (c1 < c2) r = x2 - 1;
		else l = x1 + 1;
	}

	int ans = min({check(l), check(l-1), check(l+1)});
	return ans;
}
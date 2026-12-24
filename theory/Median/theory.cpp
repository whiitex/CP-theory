// Created by pasqu on 23/08/2024.
#include <bits/stdc++.h>

using namespace std;

const int INF = 1e9;


/*
 * In this case, Median is defined as the element in
 * position floor((n+1)/2) of the sorted array. So:
 *   eg. median([2,1,5,4,3]) = 3
 *       median([6,8,2,4]) = 4
 *
 * To compute the median without sorting the array,
 * we are basing the search on the fact that in the array
 * there will be exactly half elements lower than med
 * (let's call them left_med) and another half greater
 * or equal to med (let's call them right_med). So we
 * are just counting if the right_med >= left_med.
 *
 */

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

// Usage
signed main() {
	vector<int> vec1 {2,1,5,4,3};
	vector<int> vec2 {6,8,2,4};

	cout << median(vec1) << '\n';
	cout << median(vec2) << '\n';
}
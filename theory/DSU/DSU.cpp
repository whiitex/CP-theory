// Created by pasqu on 30/09/2024.

#include <bits/stdc++.h>
using namespace std;

struct DSU {
	explicit DSU(int n): Par(n), Sz(n, 1) {
		iota(Par.begin(), Par.end(), 0);
	}

	int find(int node) {
		if (Par[node] == node) return node;
		return Par[node] = find(Par[node]);
	}

	void merge(int a, int b) {
		a = find(a), b = find(b);
		if (a == b) return;
		if (Sz[a] < Sz[b]) swap(a, b);
		Par[b] = a; Sz[a] += Sz[b];
	}
private: vector<int> Par, Sz;
};

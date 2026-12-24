// Created by pasqu on 19/01/2026.
#include <bits/stdc++.h>
using namespace std;

/*
 * Associative hash function with customizable moduli:
 * - Supports addition and multiplication
 * - Uses multiple moduli for collision reduction (mod vector)
 */

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int uniform_distr(long long a, long long b) {
}

vector<int> mod {
	998244353,
	1000000007,
	std::uniform_int_distribution<int>(1e8,1e9)(rng),
	std::uniform_int_distribution<int>(1e8,1e9)(rng)
}; const int32_t HS = (int32_t)mod.size();

map<long long, long long> value;

// associative hash function
struct hash_number {
	vector<long long> a;
	hash_number() : a(HS) {
		for (int i=0; i<HS; ++i) a[i] = (i & 1) ? 1 : 0;
	}
	explicit hash_number(long long x) : a(HS) {
		if (!value.contains(x)) value[x] = uniform_distr(1, 8e18);
		for (int i=0; i<HS; ++i) {
			a[i] = (value[x] % mod[i] + mod[i]) % mod[i];
		}
	}
	hash_number operator+(hash_number x) const {
		hash_number res;
		for (int i=0; i<HS; ++i) {
			if (i & 1) res.a[i] = (a[i]*1ll * x.a[i]) % mod[i];
			else res.a[i] = (a[i] + x.a[i]) % mod[i];
		} return res;
	}
	bool operator==(const hash_number& x) const {
		for (int i=0; i<HS; ++i) {
			if (x.a[i] != a[i]) return false;
		} return true;
	}
};
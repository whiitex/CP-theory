// Created by pasqu on 10/03/2025.

#include <bits/stdc++.h>
using namespace std;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
mt19937_64 rng_64(chrono::steady_clock::now().time_since_epoch().count());

int uniform_distr(int a, int b) {
    return uniform_int_distribution<int>(a, b)(rng);
}

void shuffle(vector<int> &v) {
    shuffle(v.begin(), v.end(), rng);
}

// pick random 32 bits: rng()
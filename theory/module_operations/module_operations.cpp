// Created by pasqu on 30/09/2024.

#include <bits/stdc++.h>
const int MOD = 1e9 + 7;
using namespace std;

int powerlogn(int b, int exp) {
    int mul = b % MOD;
    int ans = 1;
    while (exp) {
        if (exp & 1) ans = (ans * mul) % MOD;
        mul = (1ll * mul * mul) % MOD;
        exp /= 2;
    }
    return ans;
}

int modfract(int a, int b, int mod) {
    return a * (powerlogn(b, mod-2) % mod) % mod;
}

int inv(int v) {
    return powerlogn(v, MOD-2) % MOD;
}


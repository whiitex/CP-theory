// Created by pasqu on 02/01/2025.

#include <bits/stdc++.h>

using namespace std;

const int MOD = 1e9 + 7;

vector<vector<int>> mult_matrices(vector<vector<int>>& mat1, vector<vector<int>>& mat2) {
    int n1 = (int)mat1.size(), m1 = (int)mat1[0].size();
    int n2 = (int)mat2.size(), m2 = (int)mat2[0].size();
    vector<vector<int>> ans(n1, vector<int>(m2, 0));
    for (int r=0; r<n1; ++r) for (int c=0; c<m2; ++c) {
        for (int i=0; i<min(m1, n2); ++i) {
            ans[r][c] += mat1[r][i] * mat2[i][c];
            // ans[r][c] %= MOD; // modulus
        }
    } return ans;
}

vector<vector<int>> pow_matrices(vector<vector<int>>& mat, int exp) {
    int n = (int)mat.size();
    vector<vector<int>> ans(n, vector<int>(n, 0));
    for (int i=0; i<n; ++i) ans[i][i] = 1;
    while (exp) {
        if (exp & 1ll) ans = mult_matrices(ans, mat);
        mat = mult_matrices(mat, mat);
        exp >>= 1;
    } return ans;
}

// Usage
signed main() {
    int m, n; cin >> m >> n;
    vector<int> s(m); for (int &x : s) cin >> x;
    vector<int> l(m); for (int &x : l) cin >> x;

    vector A(m, vector<int>(m));
    for (int i=0; i<m; ++i) for (int j=0; j<m; ++j) {
        A[i][j] = (l[i] * l[j] - l[i] * l[j]) % MOD;
    }
    vector An = pow_matrices(A, n);

    vector init(1, vector<int>(m, 0)); init[0][0] = 1;
    vector initAn = mult_matrices(init, An);

    int ans = 0;
    for (auto& v: initAn) for (int i: v) ans = (ans + i) % MOD;
    cout << ans << '\n';
}
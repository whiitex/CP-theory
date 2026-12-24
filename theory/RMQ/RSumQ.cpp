#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
const int INF = 1e9;

template<typename T> struct RSumQ {
    T n;
    int slots;
    vector<T> array;
    vector<vector<T>> memo[2];

    RSumQ(vector<T>& input_array, T size) {
        array = input_array;
        n = size;
        slots = ceil(log2(n)) + 1;
        memo[0].resize(n, vector<T>(slots));
        memo[1].resize(n, vector<T>(slots));

        // init
        for (int i = 0; i < n; ++i) {
            memo[0][i][0] = array[i];
            memo[1][i][0] = array[i];
        }

        // build 1 - forward
        for (int s = 1; s <= slots; ++s) {
            for (int i = 0; i < n; ++i) {

                int shift = (int) pow(2, s-1);
                if (i + shift >= n)
                    memo[0][i][s] = memo[0][i][s - 1]; // + memo[0][n - shift][s - 1];
                else
                    memo[0][i][s] = memo[0][i][s - 1] + memo[0][i + shift][s - 1];
            }
        }

        // build 2 - backward
        for (int s=1; s <= slots; ++s) {
            for (int i=n-1; i >= 0; --i) {

                int shift = (int) pow(2, s-1);
                if (i - shift < 0)
                    memo[1][i][s] = memo[1][i][s-1]; // + memo[1][shift][s - 1];
                else
                    memo[1][i][s] = memo[1][i][s-1] + memo[1][i - shift][s-1];
            }
        }

    }

    int query_dx(int x) {

        int dx=slots, i=x;
        ll value = memo[0][x][0];

        while (value <= memo[0][x][dx] - value) --dx;
        i += 1 << dx;
        int sum = memo[0][x][dx];
        for (; dx >= 0; --dx) {
            if (i<n and value > memo[0][i][dx] + sum - value) {
                sum += memo[0][i][dx];
                i += 1 << dx;
            }
        }

        return i<n ? i-x : INF;
    }

    int query_sx(int x) {

        int dx=slots, i=x;
        ll value = memo[1][x][0];

        while (value <= memo[1][x][dx] - value) --dx;
        i -= 1 << dx;
        int sum = memo[1][x][dx];
        for (; dx >= 0; --dx) {
            if (i>=0 and value > memo[0][i][dx] + sum - value) {
                sum += memo[0][i][dx];
                i -= 1 << dx;
            }
        }

        return i>=0 ? x-i : INF;
    }

};

// mono dimension
template<typename T> struct RSumQ2 {
    T n;
    int slots;
    vector<T> array;
    vector<vector<T>> memo;

    RSumQ2(vector<T>& input_array, T size) {
        array = input_array;
        n = size;
        slots = ceil(log2(n)) + 1;
        memo.resize(n, vector<T>(slots));
        memo.resize(n, vector<T>(slots));

        // init
        for (int i = 0; i < n; ++i) {
            memo[i][0] = array[i];
            memo[i][0] = array[i];
        }

        // build 1 - forward
        for (int s = 1; s <= slots; ++s) {
            for (int i = 0; i < n; ++i) {

                int shift = (int) pow(2, s-1);
                if (i + shift >= n)
                    memo[i][s] = memo[i][s - 1]; // + memo[0][n - shift][s - 1];
                else
                    memo[i][s] = memo[i][s - 1] + memo[i + shift][s - 1];
            }
        }

    }

    int query(int x) {

        int dx=slots, i=x;
        ll value = memo[0][x][0];

        while (value <= memo[0][x][dx] - value) --dx;
        i += 1 << dx;
        int sum = memo[0][x][dx];
        for (; dx >= 0; --dx) {
            if (i<n and value > memo[0][i][dx] + sum - value) {
                sum += memo[0][i][dx];
                i += 1 << dx;
            }
        }

        return i<n ? i-x : INF;
    }
};
// Created by Pasquale on 06/01/2024.

#include <bits/stdc++.h>
using namespace std;

template<typename T> struct FenwickTree {

// ------------------------ INTRODUCTION ----------------------- //
/* We want to create a data structure able to address query similar
 * to sum, max, min between two bounds and updating it in logarithmic
 * complexity time. The idea is to build such a tree, where in each
 * dept-level n there are all numbers that can be represented with
 * exactly n power of two addends.
 *  e.g. fenwick three up to the 15th node
 *    0
 *    | 1     2       4           8
 *            | 3     | 5  6      | 9  10     12
 *                         | 7         | 11   | 13    15
 *                                              | 14
 *
 * So, in this representation, we can use each node to store the
 * partial computation up to it. So, in the following example a vector
 * is stored in a fenwick tree (that is an array actually):
 *  e.g.
 *      array: [2, 5, 7, 9, 3, 4, 2, 1, 7]
 *      fenwick: [2, 7, 7, 23, 3, 7, 2, 33, 7]
 *
 *      2   5   7   9   3   4   2   1   7
 *      _2      _7      _3      _2      _7
 *      _____7          _____7
 *      _____________23
 *      _____________________________33
 *
 *  For instance, the first digit is involved in the computation of
 *  the element having index 1, 3, 7 and 15 (and 31 and 63 and...)
 */


    int size;
    vector<T> bits;

// ------------------------ PURPOSE: SUM ----------------------- //
/* In this structure, the purpose is to build a tree used to sum
 * elements within some bounds in time complexity O(log n).
 */
    explicit FenwickTree(int n) {
        bits.resize(n, 0);
        size = n;
    }

    FenwickTree(vector<T> const &vec) : FenwickTree(vec.size()) {
        for (int i=0; i<vec.size(); ++i)
            update(i, vec[i]);
    }

    void update(int idx, T delta) {
        for (; idx < size; idx |= idx+1)
            bits[idx] += delta;
    }

// --------------------------- QUERY --------------------------- //
/* So now, we want to query this data structure by using two int
 * boundaries in order to get the sum between them. In order to do
 * it, we can consider that the computation of a &- a returns the
 * first set bit in the binary representation of a, if 1-based
 * indexing. Instead, using a 0-based indexing, the number needs
 * to be shifted one bit at a time to the right until it is composed
 * of 0..01..1, so all initial zeros and all ending ones.
 */

    T sum(int n) {
        T ans = 0;
        for (; n >= 0; n = (n & (n+1)) -1)
            ans += bits[n];
        return ans;
    }

    T query(int l, int r) {
        T ans = 0;
        return sum(r) - sum(l-1);
    }



};

int main () {
    vector<int> v{1,2,3,4,5,6,7};
    FenwickTree fen(v);
    cout << fen.sum(v.size()-1) << '\n';
    cout << fen.query(1,4) << '\n';
}
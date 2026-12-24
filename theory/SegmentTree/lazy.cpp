// Created by pasqu on 21/12/2024.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int INF = 1e9+1;

template<typename T> struct SegmentTree {
    T neutral = 0; // CHANGE (neutral element)
    int n;
    vector<T> tree, lazy;

    SegmentTree (vector<T> vec) : n((int)vec.size()), tree(2*n), lazy(2*n, 0)  { // n is a power of 2
        for (int i=0; i<n; ++i) tree[n+i] = vec[i];
        for (int i=n-1; i>=1; --i) tree[i] = merge(tree[i*2], tree[i*2+1]);
    }

    T query(int l, int r) { return query(1, 0, n-1, l, r); } // l/r is 0-indexed
    void update_range(int l, int r, int v) { update_range(1, 0, n-1, l, r, v); } // l/r is 0-indexed
    void update_single(int pos, int v) { update_range(1, 0, n-1, pos, pos, v); } // pos is 0-indexed

    T query(int pos, int node_l, int node_r, int query_l, int query_r) {
        push_lazy(pos, node_l, node_r);

        if (node_r <= query_r && node_l >= query_l) return tree[pos];
        if (node_l > query_r || node_r < query_l) return neutral; // neutral element

        int max_l = (node_l + node_r) >> 1;
        T q1 = query(pos*2, node_l, max_l, query_l, query_r);
        T q2 = query(pos*2+1, max_l+1, node_r, query_l, query_r);
        return merge(q1, q2); // operation
    }

    void update_range(int pos, int node_l, int node_r, int change_l, int change_r, int v) { // change_l/r is 0-indexed
        push_lazy(pos, node_l, node_r);

        if (node_l >= change_l && change_r >= node_r) {
            // tree[pos] += (node_r - node_l + 1) * v; // lazy operation (range update)
            // lazy[pos] += v; // lazy update
            push_lazy(pos, node_l, node_r);
            return;
        }

        if (node_l > change_r or node_r < change_l) return;

        int max_l = (node_l + node_r) >> 1;
        update_range(pos*2, node_l, max_l, change_l, change_r, v);
        update_range(pos*2+1, max_l+1, node_r, change_l, change_r, v);
        tree[pos] = merge(tree[pos*2], tree[pos*2+1]);
    }


    void push_lazy(int pos, int node_l, int node_r) {
        if (lazy[pos] and pos < n) {
            // tree[pos*2] += (node_r - node_l + 1) / 2 * lazy[pos]; // lazy operation (range update)
            // tree[pos*2 + 1] += (node_r - node_l + 1) / 2 * lazy[pos]; // lazy operation (range update)

            if (pos*2 < n) {
                lazy[pos*2] += lazy[pos]; // lazy below update
                lazy[pos*2+1] += lazy[pos]; // lazy below update
            }
        } lazy[pos] = neutral; // neutral element (on lazy)
    }

    T merge(T a, T b) { // COMPLETE (function)
        return neutral;
    }
};

// Usage
int main() {
    int n, q; cin >> n >> q;
    vector<ll> v(n); for (ll& i: v) cin >> i;

    while (__builtin_popcount(n) != 1) {
        ++n;
        v.push_back(0);
    }

    SegmentTree<ll> sgt(v);

    int l, r, change, nw, type;
    while (q--) {
        cin >> type;
        if (type == 1) { // update
            cin >> change >> nw;
            --change;
            sgt.update_range(1, 0, n - 1, change, change+1, nw); // change is 0-indexed
            sgt.update_range(change, change+1, nw); // change is 0-indexed
        } else { // query
            cin >> l >> r;
            --l;
            --r;
            cout << sgt.query(1, 0, n - 1, l, r) << '\n';
            cout << sgt.query(l, r) << '\n';
        }
    }

}
// Created by Pasquale on 21/01/2024.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int INF = 1e9+1;

template<typename T> struct SegmentTree {
    T neutral = 0; // CHANGE (neutral element)
    int n;
    vector<T> tree;

    SegmentTree (vector<T> vec) : n((int)vec.size()), tree(2*n) { // n is a power of 2
        for (int i=0; i<n; ++i) tree[n+i] = vec[i];
        for (int i=n-1; i>=1; --i) tree[i] = merge(tree[i*2], tree[i*2+1]);
    }

	T query(int l, int r) { return query(1, 0, n-1, l, r); } // l/r is 0-indexed
	int getminpos(int l, int r) { return getminpos(1, 0, n-1, l, r); } // l/r is 0-indexed
	void update(int pos, T v) { update(1, 0, n-1, pos, v); } // pos is 0-indexed

	T query(int pos, int node_l, int node_r, int query_l, int query_r) { // query 0-indexed

    	if (node_r <= query_r && node_l >= query_l) return tree[pos];
    	if (node_l > query_r || node_r < query_l) return neutral;

    	int max_l = (node_l + node_r) >> 1;
    	T q1 = query(pos*2, node_l, max_l, query_l, query_r);
    	T q2 = query(pos*2+1, max_l+1, node_r, query_l, query_r);
    	return merge(q1, q2); // operation
    }

	// get minimum position with some condition (e.g. value > 0 in sum sgt)
	int getminpos(int pos, int node_l, int node_r, int query_l, int query_r) { // query 0-indexed

    	if (tree[pos] == 0 or node_l > query_r or node_r < query_l) return INF;
    	if (node_l == node_r) return node_l;

    	int max_l = (node_l + node_r) >> 1;
    	int q1 = getminpos(pos*2, node_l, max_l, query_l, query_r);
    	if (q1 != INF) return q1;
    	return getminpos(pos*2+1, max_l+1, node_r, query_l, query_r);
    }

    void update(int pos, int node_l, int node_r, int change_pos, T v) {
        if (change_pos == node_l && change_pos == node_r) {
            tree[pos] = v; return;
        }

        if (change_pos > node_r || change_pos < node_l) return;

        int max_l = (node_l + node_r) >> 1;
        update(pos*2, node_l, max_l, change_pos, v);
        update(pos*2+1, max_l+1, node_r, change_pos, v);
        tree[pos] = merge(tree[pos*2], tree[pos*2+1]); // operation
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

    SegmentTree<ll> stree(v);

    int l, r, change, nw, type;
    while (q--) {
        cin >> type;
        if (type == 1) { // update
            cin >> change >> nw;
            --change;
            stree.update(1, 0, n - 1, change, nw);
            stree.update(change, nw);
        } else { // query
            cin >> l >> r;
            --l;
            --r;
            cout << stree.query(1, 0, n - 1, l, r) << '\n';
            cout << stree.query(l, r) << '\n';
        }
    }

}
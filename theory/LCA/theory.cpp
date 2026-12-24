// Created by Pasquale on 12/05/2025.
#include <bits/stdc++.h>
using namespace std;

/*      Problem
 * Given a rooted tree we want to get the
 * lowest common ancestor: it is the closest
 * common node that is parent of both of them.
 * Constraints: 0<n<=1e5 nodes and 0<q<=1e5 queries.
 */

/*     Solution
 * The problem can be easily solved using euler path
 * and segment tree. In particular, we can traverse
 * using a dfs the tree inserting a bonus node after
 * each invocation on the dfs. Then, we store the deps
 * of each node in a vector in euler-order and use it
 * as base vector for a minimum-query segment tree.
 */


struct LCA {
    vector<int> sgt, dep, fst, euler;
    int n, root;
    LCA(vector<vector<int>>& adj, int root): root(root), n((int)adj.size()) {
        dep.resize(n);
        fst.resize(n);
        euler.reserve(n * 2);
        dfs(adj, root, -1);
        int m = (int)euler.size();
        sgt.resize(m * 4);
        build(1, 0, m - 1);
    }

    void dfs(vector<vector<int>>& adj, int u, int p) {
        fst[u] = (int)euler.size();
        euler.push_back(u);
        dep[u] = (u == root ? 0 : dep[p] + 1);
        for (int v: adj[u]) if (v != p) {
            dfs(adj, v, u);
            euler.push_back(u);
        }
    }

    void build(int node, int b, int e) {
        if (b == e) sgt[node] = euler[b];
        else {
            int mid = (b + e) / 2;
            build(node << 1, b, mid);
            build(node << 1 | 1, mid + 1, e);
            int l = sgt[node << 1], r = sgt[node << 1 | 1];
            sgt[node] = dep[l] < dep[r] ? l : r;
        }
    }

    int query(int node, int b, int e, int L, int R) {
        if (b > R || e < L) return -1;
        if (b >= L && e <= R) return sgt[node];

        int mid = (b + e) >> 1;
        int left = query(node << 1, b, mid, L, R);
        int right = query(node << 1 | 1, mid + 1, e, L, R);

        if (left == -1) return right;
        if (right == -1) return left;
        return dep[left] < dep[right] ? left : right;
      }

    int lca(int u, int v) {
        int left = fst[u], right = fst[v];
        if (left > right) swap(left, right);
        return query(1, 0, (int)euler.size() - 1, left, right);
      }
};


// Usage
signed main() {
    int n; cin >> n;
    vector adj(n+1, vector<int>());
    for (int i=1; i<n; ++i) {
      int u, v; cin >> u >> v;
      adj[u].push_back(v); adj[v].push_back(u);
    }

    /* tree:
     * 1 - 2 - 7
     *   \ 3
     *   \ 4 - 5 - 10
     *       \ 6
     *       \ 8 - 9
     * input:
     * 10 1 2 2 7 1 3 1 4 4 5 5 10 4 6 4 8 8 9
     */

    LCA lca(adj, 1);
    cout << lca.lca(9, 5) << '\n'; // 4
    cout << lca.lca(7, 5) << '\n'; // 1
}

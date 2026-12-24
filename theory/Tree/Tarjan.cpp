// Created by pasqu on 01/09/2025.
#include <bits/stdc++.h>
using namespace std;

/*
 * Tarjan's algorithm for biconnected components O(V + E)
 * @param adj: adjiacencies list
 *
 * in tarjan.dcc there are the biconnected components
 * in tarjan.cnt the number of biconnected components
 */
struct Tarjan {
	vector<vector<int>> dcc;
	int cnt;

	Tarjan(const vector<vector<int>>& adj) : g(adj), id(0), cnt(0), tp(0), n(int(adj.size())) {
		dfn.assign(n, 0); low.assign(n, 0); p.assign(n, -1); s.resize(n);

		for (int i=0; i<n; i++) if (!dfn[i]) dfs(i, -1);
	}

private:
	vector<vector<int>> g;
	vector<int> dfn, low, p, s;
	int n, id, tp;
	void dfs(int u, int f) {
		dfn[u] = low[u] = ++id; s[tp++] = u;
		for (int v : g[u]) {
			if (!dfn[v]) {
				dfs(v, u);
				low[u] = min(low[u], low[v]);
			} else if (v != f) {
				low[u] = min(low[u], dfn[v]);
			}
		}

		if (dfn[u] == low[u]) {
			dcc.emplace_back();
			while (1) {
				int x = s[--tp];
				p[x] = cnt;
				dcc.back().push_back(x);
				if (x == u) break;
			}
			++cnt;
		}
	}
};

// Usage
signed main() {
	int n, m; cin >> n >> m;
	vector adj(n, vector<int>());
	for (int i=0; i<m; ++i) {
		int u, v; cin >> u >> v; --u, --v;
		adj[u].push_back(v); adj[v].push_back(u);
	}

	/* tree:
	 *  1 - 2 - 3
	 *  |\______/
	 *  |
	 *  4
	 *
	 * input:
	 * 4 4 1 2 2 3 1 3 4 1
	 * output:
	 * 2
	 *
	 * 3
	 * 2 1 0
	 */

	Tarjan tarjan(adj);
	cout << tarjan.cnt << '\n\n';
	for (int i=0; i<tarjan.cnt; ++i) {
		for (int v: tarjan.dcc[i]) cout << v << ' ';
		cout << '\n';
	}
}
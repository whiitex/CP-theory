// Created by pasqu on 07/05/2025.

#include <bits/stdc++.h>
using namespace std;


/* Find diameter of a tree
 * @param adj: adjiacencies list
 * @param n: number of nodes
 * @param st: starting node the dfs
 */
array<int,3> diameter(vector<vector<int>>& adj, int n, int st) { // {diameter, u, v}
	auto dfs = [&] (auto f, int u, int p, int dep) -> pair<int,int> {
		pair<int,int> ans = {dep, u};
		for (int v: adj[u]) if (v != p) {
			pair<int,int> ret = f(f, v, u, dep + 1);
			if (ret.first > ans.first) ans = ret;
		} return ans;
	};

	auto [_, us] = dfs(dfs, st, -1, 0);
	auto [d, ue]  = dfs(dfs, us, -1, 0);

	// clean the branch used as diameter or to retrieve it
	// vector<int> diam {ue};
	// auto clean = [&] (auto f, int u, int p, int find) -> int {
	// 	if (u == find) return vis[u] = 1;
	// 	for (int v: adj[u]) if (p != v) {
	// 		int cln = f(f, v, u, find);
	// 		if (cln == 1) {
	// 			diam.pb(u);
	// 			return vis[u] = 1;
	// 		}
	// 	} return 0;
	// };
	//
	// clean(clean, us, -1, ue);
	// for (int u: diam) {
	// 	for (int v: adj[u]) adj[v].erase(u);
	// }

	return {d, us, ue};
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

	auto [d, u, v] = diameter(adj, n, 5);
	cout << d << ' ' << u << ' ' << v;
}
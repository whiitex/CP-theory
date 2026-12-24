// Created by pasqu on 30/09/2024.

#include <bits/stdc++.h>
using namespace std;

struct DSU {

// ------------------------ INTRODUCTION ----------------------- //
/* Disjoint Set Union is a class of problems where we want to
 * handle merging two sets (so creating a new one having all elemnts
 * presente in both sets) in costant time. A clean way to achieve
 * this is by considering trees rooted in a representative node,
 * who is in charge of creating an identity for the tree itself. We
 * can than set the parent of each node as the root of the tree, in
 * order to fastly retrieve its representative node and dealing with
 * the merging request.
 *
 * Basically, we need at least two methods to merge sets:
 *   int find_par(int node)
 *   void merge_sets(int a, int b), where a and b are points that
 * belongs to sets we want to merge.
 *
 * NOTE: for now ignore size vector
 */

	vector<int> par;
	vector<int> size;

	explicit DSU(int n) {
		par.resize(n+1);
		size.resize(n+1);
		for (int i=1; i<=1; ++i) par[i] = i;
	}

// ----------------------- NAIVE APPROACH ---------------------- //
/* A naive approach will be a recursive function to retrieve the
 * parent and a trivial (random) merge to actually merge sets. We
 * initially set the parent of each node as the node itself.
 */


	int naive_find(int node) {
		if (par[node] == node) return node;
		return naive_find(par[node]);
	}

	void naive_merge(int a, int b) {
		if (a == b) return;
		int par_a = naive_find(a), par_b = naive_find(b);
		par[par_b] = par_a;
	}

// ----------------------- IMPROVEMENTS 1 ---------------------- //
/* This approach has linear complexity O(n), because it can easily
 * degenerate in a chain of parenting. To avoid this issue we can
 * shorten the path held during recursion by assigning the parent
 * of each visited node to the representative of the current tree.
 */

	int find(int node) {
		if (par[node] == node) return node;
		return par[node] = find(par[node]);
	}

// ----------------------- IMPROVEMENTS 2 ---------------------- //
/* A second improvement can be achieved by defining an heuristic to
 * the way of merging sets. Here we just select a very easy one,
 * where we choose to merge the smaller tree in the bigger one. In
 * this way, when we will call a 'find' the length of the path will
 * be minimisied accordingly. To deal with this we can define a
 * vector size (defined above), storing the size of the current tree.
 */

	void merge(int a, int b) {
		a = find(a), b = find(b);
		if (a == b) return;
		if (size[a] < size[b]) swap(a, b);
		par[b] = a; size[a] += size[b];
	}

};
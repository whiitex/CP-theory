// Created by pasqu on 09/04/2025.

#include <bits/stdc++.h>
using namespace std;

// ------------------------ INTRODUCTION ----------------------- //
/* A trie is a data-structure used to store in an efficient way
 * a set of strings, but mantaining information about their prefixes.
 * This is useful for pattern matching and related.
 * The space complexity of the algorithm is O(mk), where m is the
 * sum of lengths of the strings and k is the alphabet dimension.
 */

// ---------------------- IMPLEMENTATION ----------------------- //
/* We need a struct containing information about the node:
 * it will contain the value of interest and a vector of children
 * which is initialized to -1 and will contains the index of the
 * trie where the child node is stored.
 */

const int K = 26; // CHANGE alphabet dimension
struct Node {
	int value; // value of the node
	vector<int> C;
	Node(int val) : value(val), C(K, -1) {}
	int& operator[] (int idx) { return C[idx]; }
};

// ------------------------ TRIE CLASS ------------------------- //

struct Trie {
	vector<Node> trie;
	int last_idx;
	int zero = 'a'; // CHANGE zero letter
	int neutral = 0; // CHANGE neutral value
	Trie() : trie(1, Node(0)), last_idx(0) {}

	void add(string s, int value) {
		int idx = 0;
		for (char c: s) {
			if (trie[idx][c - zero] == -1) {
				trie[idx][c - zero] = ++last_idx;
				trie.emplace_back(neutral);
			}

			idx = trie[idx][c - zero];
			trie[idx].value = merge(trie[idx].value, value);
		}
	}

	int merge(int a, int b) { // CHANGE
		return a + b;
	}
};

// Usage
int main() {
	int a; cin >> a;
	vector<int> arr(a);
	for (int i=0; i<a; ++i) {
		cin >> arr[i];
	}
}
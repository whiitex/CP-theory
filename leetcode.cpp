#include <bits/stdc++.h>
using namespace std;

class Solution {
	const long long INF = (long long)2e13;
public:
	long long minPartitionScore(vector<int>& a, int k) {
		long long n = (long long)a.size();
		{
			vector<int> b(n + 1);
			for (long long i=1; i<=n; ++i) b[i] = a[i-1];
			swap(a, b);
		}

		vector<long long> p(n+1); for (long long i=1; i<=n; ++i) p[i] += p[i-1] + a[i];

		vector dp(n+1, vector<long long>(k+1, INF));
		dp[0][0] = 0ll;


		auto check = [&dp, &p](long long l, long long r, long long c) -> long long {
			long long sm = p[r] - p[l];
			return dp[l][c-1] + sm * (sm + 1) / 2;
		};

		for (long long i=1; i<=n; ++i) for (long long c=1; c<=k; ++c) {

			long long l = 0, r = i-1;
			while (l + 1 < r) {
				long long x1 = (2 * l + r) / 3;
				long long x2 = (l + 2 * r) / 3;

				long long c1 = check(x1, i, c);
				long long c2 = check(x2, i, c);

				if (c1 == c2) l = x1, r = x2;
				if (c1 < c2) r = x2 - 1;
				else l = x1 + 1;
			}

			dp[i][c] = min({check(l, i, c), check(max(0ll, l-1), i, c), check(min(i-1, l+1), i, c)});
		}

		return dp[n][k];
	}
};

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);

	// INPUT
	vector<int> nums{1, 2, 3, 4};
	int k = 1;
	// OUTPUT
	Solution sol;

    auto ans = sol.minPartitionScore(nums, k);
	cout << ans << '\n';
}


/* Test cases
 *



*/
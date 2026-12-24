// #pragma GCC optimize("Ofast,unroll-loops")
// #pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

// #define int long long
typedef pair<int,int> pii;
typedef vector<int> vi;
typedef vector<pii> vpii;

#define pb push_back
#define st first
#define nd second

constexpr int MXN = 4e5 + 5;
constexpr int MOD = 1e9 + 7;
// constexpr int INF = 8e18;


mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int uniform_distr(long long a, long long b) {
	// return uniform_real_distribution<double>(a, b)(rng);
	return uniform_int_distribution<int>(a, b)(rng);
}


void solve() {
    int n, m; cin >> n >> m;
    vector<int> a(m); for (int &i: a) cin >> i;

    sort(a.begin(), a.end());

    auto check = [&](int x) -> pii {
        int sm = 0, free = 0;
        for (int i = 0; i < m; ++i) {
            sm += max(0, x - a[i]);
            free += a[i] < x;
        }

        return {sm, free};
    };

    int l = a[0], r = 1e9;
    while (l < r) {
        int mid = l + r >> 1;
        auto [sm, free] = check(mid);
        n <= sm ? r = mid : l = mid + 1;
    }

    auto [_, free] = check(l);
    auto [sm, __] = check(l-1);

    int rem = n - sm;
	int ans = max(0, a.back() - l);
    cout << (rem % free == 0 ? ans : ans + 1) << '\n';

    /**    o
     *     o
     *   o o
     *   o o
     * o o o
     */
}

void solve2() { }

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);

	string s = "f"; //cin >> s;
	int t = 1; //cin >> t;
	while (t--) s[0] == 'f' ? solve() : solve2();
}

// Created by Pasquale on 12/08/2024.

#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MXN = 2e4;
const int MOD = 1e9 + 7;

//----------------------------------------------------------//

vector<int> fact(MXN, 1);
vector<int> invfact(MXN, 1);


int powerlogn(int b, int exp) {
	int mul = b % MOD, ans = 1;
	while (exp) {
		if (exp & 1) ans = (ans * mul) % MOD;
		mul = (1ll * mul * mul) % MOD;
		exp >>= 1;
	} return ans;
}

int inv(int v) {
	return powerlogn(v, MOD-2) % MOD;
}

int binomial(int a, int b) {
	int ans = (fact[a] * invfact[b]) % MOD;
	return (ans * invfact[a-b]) % MOD;
}

void precompute() {
	for (int i=2; i<MXN; ++i) {
		fact[i] = (fact[i-1] * i) % MOD;
		invfact[i] = inv(fact[i]);
	}
}

//----------------------------------------------------------//

struct Z {
	int val;
	explicit operator int() const { return val; }
	Z() { val = 0; }
	template<class U> Z(const U& v) {
		val = (-MOD <= v && v <= MOD) ? v : v % MOD;
		if (val < 0) val += MOD;
	}
	friend istream& operator<<(istream& is, Z& a) { is >> a.val; }
	friend ostream& operator<<(ostream& os, const Z& a) { return os << a.val; }
	friend bool operator==(const Z& a, const Z& b) { return a.val == b.val; }
	friend bool operator!=(const Z& a, const Z& b) { return !(a == b); }

	Z operator-() const { return Z(-val); }
	Z& operator+=(const Z& m) { if ((val += m.val) >= MOD) val -= MOD; return *this; }
	Z& operator-=(const Z& m) { if ((val -= m.val) < 0) val += MOD; return *this; }
	Z& operator*=(const Z& m) { val = (int)val*m.val%MOD; return *this; }
	friend Z exp(Z a, int p) {
		Z ans = 1; for (; p; p /= 2, a *= a) if (p&1) ans *= a;
		return ans;
	}
	friend Z inv(const Z& a) { return exp(a, MOD-2); }
	Z& operator/=(const Z& m) { return (*this) *= inv(m); }

	friend Z operator+(Z a, const Z& b) { return a += b; }
	friend Z operator-(Z a, const Z& b) { return a -= b; }
	friend Z operator*(Z a, const Z& b) { return a *= b; }
	friend Z operator/(Z a, const Z& b) { return a /= b; }
};

//----------------------------------------------------------//

struct Comb {
	int n;
	vector<Z> _fac, _invfac;

	Comb() : n{0}, _fac{1}, _invfac{1}, _inv{0} {}
	Comb(int n) : Comb() { init(n); }

	void init(int m) {
		if (m <= n) return;
		_fac.resize(m + 1);
		_invfac.resize(m + 1);
		_inv.resize(m + 1);

		for (int i = n + 1; i <= m; i++) {
			_fac[i] = _fac[i - 1] * i;
		}
		_invfac[m] = 1/_fac[m];
		for (int i = m; i > n; i--) {
			_invfac[i - 1] = _invfac[i] * i;
			_inv[i] = _invfac[i] * _fac[i - 1];
		}
		n = m;
	}

	Z fac(int m) {
		if (m > n) init(2 * m);
		return _fac[m];
	}
	Z invfac(int m) {
		if (m > n) init(2 * m);
		return _invfac[m];
	}
	Z binom(int n, int m) {
		if (n < m || m < 0) return 0;
		return fac(n) * invfac(m) * invfac(n - m);
	}

private:
	vector<Z> _inv;
	Z inv(int m) {
		if (m > n) init(2 * m);
		return _inv[m];
	}
} C(MXN);

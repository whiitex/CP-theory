#include <bits/stdc++.h>
using namespace std;

string KMP(string& s) {
    int n = (int)s.length();
    vector<int> pref(n);

    for (int i=1, mlen=0; i<n; ++i) {
        while (mlen > 0 and s[mlen] != s[i]) {
            mlen = pref[mlen - 1];
        }
    
        if (s[mlen] == s[i]) ++mlen;
        pref[i] = mlen;
    }
    return s.substr(0, pref[n - 1]);
}
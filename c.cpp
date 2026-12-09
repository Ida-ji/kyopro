// This code uses templates generated with AI before the contest.
// Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;
using vb = vector<bool>;
using vvi = vector<vector<int>>;
using vvb = vector<vector<bool>>;
using vpii = vector<pair<int, int>>;
using pii = pair<int, int>;

#define rep(i, s, t) for (ll i = (s); i < (t); i++)
#define rsort(A) sort((A).rbegin(), (A).rend()) // 大きい順（降順）
#define asort(A) sort((A).begin(), (A).end())   // 小さい順（昇順）


ll op(ll a, ll b) {
    return a+b;
}

ll e() {
    return 0;
}


int main() {
    int N, Q; cin >> N >> Q;
    vl A(N); rep(i, 0, N) cin >> A[i];

    segtree<ll, op, e> seg(A);

    rep(i, 0, Q) {
        int a; cin >> a;
        if (a == 1) {
            ll i, x; cin >> i >> x; i--;
            seg.set(i, x);
        }
        else if (a == 2) {
            ll l, t; cin >> l >> t;
            l--;
            ll ok = N+1;
            ll ng = l-1;
            while (ok - ng > 1) {
                ll mid = (ok + ng)/2;
                if (seg.prod(l, mid) < t) {
                    ng = mid;
                }
                else ok = mid;
            }
            if (ok == N+1) cout << N+1 << endl;
            else cout << ok << endl;
        }
        else if (a == 3) {
            ll r, t; cin >> r >> t;
            ll ok = -1;
            ll ng = r+1;
            while (ng - ok > 1) {
                ll mid = (ok + ng)/2;
                if (seg.prod(mid, r) < t) {
                    ng = mid;
                }
                else ok = mid;
            }
            if (ok == -1) cout << 0 << endl;
            else cout << ok + 1 << endl;
        }
    }
}
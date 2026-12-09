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

ll op(ll x, ll y) {
    return min(x, y);
}

ll e() {
    return 1e18;
}

//操作f : +f
ll mapping(ll f, ll x) {
    return x + f;
}

ll composition(ll f, ll g) {
    return f+g;
}

ll id() {
    return 0;
}


int main() {
    int N, Q; cin >> N >> Q;
    vl A(N); rep(i, 0, N) cin >> A[i];

    lazy_segtree<ll, op, e, ll, mapping, composition, id> seg(A);

    rep(i, 0, Q) {
        int t; cin >> t;
        if (t == 1) {
            ll l, r, x; cin >> l >> r >> x;
            l--;
            seg.apply(l, r, x);
        }
        else if (t == 2) {
            ll l, r; cin >> l >> r;
            l--;
            cout << seg.prod(l, r) << endl;
        }
    }
}

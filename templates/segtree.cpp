//セグ木の書き方：おきもち

// This code uses templates generated with AI before the contest.
// Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;
using vi = vector<int>;
using vb = vector<bool>;
using vvi = vector<vector<int>>;
using vvb = vector<vector<bool>>;
using vpii = vector<pair<int, int>>;
using pii = pair<int, int>;

#define rep(i, s, t) for (int i = s; i < t; i++)

int op(int a, int b) {
    return max(a, b);
}
int e() {
    return -1;
}

int v;
bool f(int val) {
    return val < v;
}

int main() {
    int N, Q; cin >> N >> Q;
    vi A(N); rep(i, 0, N) cin >> A[i];

    segtree<int, op, e> seg(A);
    rep(i, 0, Q) {
        int t; cin >> t;
        if (t == 1) {
            int x, v; cin >> x >> v;
            x--;
            seg.set(x, v);
        }
        else if (t == 2) {
            int l, r; cin >> l >> r;
            l--;
            cout << seg.prod(l, r) << endl;
        }
        else if (t == 3) {
            int x; cin >> x >> v;
            x--;
            cout << seg.max_right<f>(x) + 1 << endl;
        }
    }
}
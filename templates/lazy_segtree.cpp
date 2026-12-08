//遅延セグ木の書き方：おきもち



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


#define rep(i, s, t) for (int i = s; i < t; i++)

struct Node {
    ll zero, one, tentou;
};

//加算作用
Node op(Node x, Node y) {
    Node ret = {x.zero + y.zero, 
                x.one + y.one,
                x.tentou + y.tentou + x.one * y.zero};
    return ret;
}

Node e() {
    return {0, 0, 0};
}

//反転作用
Node mapping(bool f, Node x) {
    if (f) {
        Node ret = {x.one, 
                    x.zero, 
                    x.one * x.zero - x.tentou};
        return ret;
    }
    else return x;

}

//反転作用の合成
bool composition(bool f, bool g) {
    if (g) f = !f;
    return f;
}

//関数の単位元
bool id() {
    return false;
}



int main() {
    int N, Q; cin >> N >> Q;
    vector<Node> A(N);
    rep(i, 0, N) {
        int x; cin >> x;
        if (x == 0) A[i] = {1, 0, 0};
        else A[i] = {0, 1, 0};
    }

    lazy_segtree<Node, op, e, bool, mapping, 
        composition, id> seg(A);
    rep(i, 0, Q) {
        int t; cin >> t;
        if (t == 1) {
            int l, r; cin >> l >> r;
            l--;
            seg.apply(l, r, true);
        }
        else if (t == 2) {
            int l, r; cin >> l >> r;
            l--;
            Node res = seg.prod(l, r);
            cout << res.tentou << endl;
        }
    }
}

//お気持ちその2

/*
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
    return f + g;
}

ll id() {
    return 0;
}

これを元にしたコードは以下
*/

int main2() {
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

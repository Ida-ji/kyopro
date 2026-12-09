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


#define rep(i, s, t) for (ll i = (s); i < (t); i++)
#define rsort(A) sort((A).rbegin(), (A).rend()) // 大きい順（降順）
#define asort(A) sort((A).begin(), (A).end())   // 小さい順（昇順）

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
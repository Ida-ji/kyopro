// This code uses templates generated with AI before the contest.
// Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
//#pragma GCC optimize("O3,unroll-loops")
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

struct UnionFind {
    vector<int> par; // par[i] は i の親の番号（根のときは -(グループサイズ)）
    int cnt;         // 現在のグループ数（連結成分数）

    UnionFind(int n) : par(n, -1), cnt(n) {} // 最初は全員が独立したグループなので n 個

    // リーダー（根）を探す
    int find(int x) {
        if (par[x] < 0) return x;
        return par[x] = find(par[x]); // 経路圧縮
    }

    // x と y を合体させる（実際に合体できたら true を返す）
    bool unite(int x, int y) {
        x = find(x); y = find(y);
        if (x == y) return false; // 既に同じグループ
        // 小さい方の木を、大きい方の木にくっつける（par は負の値なので大きい方が要素数が多い）
        if (par[x] > par[y]) swap(x, y);
        par[x] += par[y];
        par[y] = x;
        cnt--; // 2つのグループが1つになったのでグループ数が1減る
        return true;
    }

    // x と y が同じグループか判定
    bool same(int x, int y) {
        return find(x) == find(y);
    }

    // x が含まれるグループのサイズを返す
    int size(int x) {
        return -par[find(x)];
    }

    // 現在のグループ数（連結成分数）を返す
    int groups() {
        return cnt;
    }
};

int main() {
    int N, M;
    cin >> N >> M;

    // 隣接行列（0-indexed で管理）
    vector<vector<bool>> g1(N, vector<bool>(N, false));
    vector<vector<bool>> g2(N, vector<bool>(N, false));

    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        g1[a][b] = g1[b][a] = true;
    }

    for (int i = 0; i < M; i++) {
        int c, d;
        cin >> c >> d;
        c--; d--;
        g2[c][d] = g2[d][c] = true;
    }

    // P を 0, 1, ..., N-1 の順列として全探索
    vector<int> p(N);
    iota(p.begin(), p.end(), 0);

    bool ans = false;
    do {
        bool ok = true;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (g1[i][j] != g2[p[i]][p[j]]) {
                    ok = false;
                    break;
                }
            }
            if (!ok) break;
        }
        if (ok) {
            ans = true;
            break;
        }
    } while (next_permutation(p.begin(), p.end()));

    cout << (ans ? "Yes" : "No") << '\n';
    return 0;
}
#include <bits/stdc++.h>
using ll = long long;
using namespace std;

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
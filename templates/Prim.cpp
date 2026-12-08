#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vb = vector<bool>;
using pii = pair<int, int>;
using vpii = vector<pair<int, int>>;

#define rep(i, s, t) for (int i = s; i < t; i++)

// 2頂点 (u, v) 間の辺のコストを返す関数（問題に合わせて書き換える）
ll calc_cost(int u, int v) {
    // 例: 座標間の距離や、隣接行列 cost[u][v] など
    return 0;
}

int main() {
    int N; // 頂点数
    cin >> N;

    vb used(N, false);   // 各頂点がすでに全域木に含まれているか
    vi tree_nodes;       // 全域木に確定した頂点のリスト
    vpii mst_edges;      // 全域木を構成する辺 (u, v) のリスト
    ll total_cost = 0;   // 全域木の総コスト

    // 1. スタート地点となる頂点（ここでは頂点 0）を全域木に入れる
    int start = 0;
    used[start] = true;
    tree_nodes.push_back(start);

    // 2. 残りの N - 1 個の頂点を1つずつ全域木に追加していく
    rep(step, 0, N - 1) {
        int best_u = -1, best_v = -1;
        ll min_cost = 1e18; // 十分大きな値（INF）

        // 「すでに木に入っている頂点 u」と「まだ木に入っていない頂点 v」を全探索し、
        // 最もコストが小さい辺 (u, v) を探す
        for (int u : tree_nodes) {
            rep(v, 0, N) {
                if (used[v]) continue; // すでに木に入っている頂点はスキップ

                ll cost = calc_cost(u, v);
                if (cost < min_cost) {
                    min_cost = cost;
                    best_u = u;
                    best_v = v;
                }
            }
        }

        // 見つかった最小コストの辺を確定させ、新しい頂点 best_v を木に加える
        if (best_v != -1) {
            used[best_v] = true;
            tree_nodes.push_back(best_v);
            mst_edges.push_back({best_u, best_v});
            total_cost += min_cost;
        }
    }

    // 結果の出力例
    cout << total_cost << "\n";
    for (auto [u, v] : mst_edges) {
        cout << u << " " << v << "\n";
    }
}
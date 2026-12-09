// This code uses templates generated with AI before the contest.
// Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vb = vector<bool>;
using vvb = vector<vector<bool>>;
using pii = pair<int, int>;
using vpii = vector<pair<int, int>>;

#define rep(i, s, t) for (ll i = (s); i < (t); i++)
#define rsort(A) sort((A).rbegin(), (A).rend()) // 大きい順（降順）
#define asort(A) sort((A).begin(), (A).end())   // 小さい順（昇順）

struct FastRNG {
    uint64_t state = 88172645463325252ULL;

    inline uint64_t rand() {
        state += 0xa0761d6478bd642fULL;
        unsigned __int128 mum = (unsigned __int128)state * (state ^ 0xe7037ed1a0b428dbULL);
        return (uint64_t)mum ^ (uint64_t)(mum >> 64);
    }

    inline int rand_int(int mod) {
        if (mod <= 1) return 0;
        return (int)(((unsigned __int128)rand() * (uint64_t)mod) >> 64);
    }
} rng;

struct rect {
    int lx, rx, ly, ry;
};

// 長方形の中心座標から2都市間の推測距離を計算する
double est_dist(int u, int v, const vector<rect>& range) {
    double ux = (range[u].lx + range[u].rx) / 2.0;
    double uy = (range[u].ly + range[u].ry) / 2.0;
    double vx = (range[v].lx + range[v].rx) / 2.0;
    double vy = (range[v].ly + range[v].ry) / 2.0;
    return hypot(ux - vx, uy - vy);
}

// 占いクエリを実行し、見つかった道路を記録する
void fortune(const vi& cities, vvb& is_fortune_road) {
    int l = cities.size();
    cout << "? " << l;
    for (int c : cities) cout << " " << c;
    cout << endl; // endl で改行＋flush

    // 返ってくる道路は l - 1 本
    rep(i, 0, l - 1) {
        int a, b;
        cin >> a >> b;
        is_fortune_road[a][b] = true;
        is_fortune_road[b][a] = true;
    }
}

int main() {
    int N, M, Q, L, W;
    cin >> N >> M >> Q >> L >> W;
    vi G(M);
    rep(i, 0, M) cin >> G[i];
    vector<rect> range(N);
    rep(i, 0, N) {
        cin >> range[i].lx >> range[i].rx >> range[i].ly >> range[i].ry;
    }

    // 占いで「実際に最小全域木に使われた」ペアを記録する表
    vvb is_fortune_road(N, vb(N, false));

    // 1. 占いフェーズ
    rep(q, 0, Q) {
        // 基準となる都市を1つランダムに選ぶ
        int base = rng.rand_int(N);

        // base からの推測距離が近い順に都市を並べる
        vector<pair<double, int>> cand;
        rep(i, 0, N) {
            cand.push_back({est_dist(base, i, range), i});
        }
        asort(cand);

        // 近い順に最大 L 個選んで占う
        int l = min(N, L);
        vi query_cities;
        rep(i, 0, l) {
            query_cities.push_back(cand[i].second);
        }
        fortune(query_cities, is_fortune_road);
    }

    // 2. グラフ構築フェーズ
    // グループサイズ G[k] が大きい順に処理するための順番リストを作る
    vi order(M);
    iota(order.begin(), order.end(), 0);
    //sort(order.begin(), order.end(), [&](int a, int b) {
    //    return G[a] > G[b];
    //});

    vb used(N, false); // すでにどこかのグループに割り当てられた都市か
    vvi ans_cities(M); // 各グループの都市リスト
    vector<vpii> ans_roads(M); // 各グループの道路リスト

    for (int k : order) {
        int target_size = G[k];

        // まだ使われていない都市を1つ見つけてグループのスタートにする
        int start = -1;
        rep(i, 0, N) {
            if (!used[i]) {
                start = i;
                break;
            }
        }
        used[start] = true;
        ans_cities[k].push_back(start);

        // グループの都市数が target_size になるまで1つずつ都市を追加する
        rep(step, 0, target_size - 1) {
            int best_u = -1, best_v = -1;
            double best_cost = 1e18;

            // 「グループ内の都市 u」と「未使用の都市 v」のペアを全探索
            for (int u : ans_cities[k]) {
                rep(v, 0, N) {
                    if (used[v]) continue;

                    double cost = est_dist(u, v, range);
                    // 占いで見つかった辺ならコストを大きく引いて最優先にする
                    if (is_fortune_road[u][v]) {
                        cost -= 1000000.0;
                    }

                    if (cost < best_cost) {
                        best_cost = cost;
                        best_u = u;
                        best_v = v;
                    }
                }
            }

            // 一番良かった都市 best_v をグループに追加し、道路を敷く
            used[best_v] = true;
            ans_cities[k].push_back(best_v);
            ans_roads[k].push_back({best_u, best_v});
        }
    }

    // 3. 回答出力フェーズ
    cout << "!" << endl;
    rep(k, 0, M) {
        // 都市の出力
        rep(i, 0, (int)ans_cities[k].size()) {
            if (i > 0) cout << " ";
            cout << ans_cities[k][i];
        }
        cout << "\n";

        // 道路の出力
        for (auto [a, b] : ans_roads[k]) {
            cout << a << " " << b << "\n";
        }
    }
    cout.flush();
}
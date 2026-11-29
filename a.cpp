// This code uses templates generated with AI before the contest.
// Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vb = vector<bool>;
using vvi = vector<vector<int>>;
using vvb = vector<vector<bool>>;
using vpii = vector<pair<int, int>>;
using pii = pair<int, int>;

#define rep(i, s, t) for (int i = s; i < t; i++)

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

    inline double rand_double() { // [0.0, 1.0)
        return (rand() >> 11) * (1.0 / 9007199254740992.0);
    }
} rng;

struct State {
    int i0, j0, i1, j1;
    int dist;
};

int dy[] = {-1, 1, 0, 0};
int dx[] = {0, 0, -1, 1};

// 1ターン出力するヘルパー（Tターンを超えないように制御）
void output_action(int type, int y, int x, int &turn_used, int T) {
    if (turn_used >= T) return;
    if (type == -1) {
        cout << -1 << "\n";
    } else {
        cout << type << " " << y << " " << x << "\n";
    }
    turn_used++;
}

// blocked[y][x] == true のマスを避けつつ、BFSで(sy, sx)から(ty, tx)への最短経路文字列を取得
// 到達不可能な場合は空文字 "" を返す
string getpath_bfs(int sy, int sx, int ty, int tx, int N, const vvb &blocked) {
    if (sy == ty && sx == tx) return "";
    if (blocked[sy][sx] || blocked[ty][tx]) return "";

    vector<vector<pii>> parent(N, vpii(N, {-1, -1}));
    vvb seen = blocked;
    queue<pii> q;

    q.push({sy, sx});
    seen[sy][sx] = true;

    bool found = false;
    while (!q.empty()) {
        auto [cy, cx] = q.front();
        q.pop();

        if (cy == ty && cx == tx) {
            found = true;
            break;
        }

        rep(dir, 0, 4) {
            int ny = cy + dy[dir];
            int nx = cx + dx[dir];

            if (ny < 0 || N <= ny || nx < 0 || N <= nx || seen[ny][nx]) continue;

            parent[ny][nx] = {cy, cx};
            seen[ny][nx] = true;
            q.push({ny, nx});
        }
    }

    if (!found) return "";

    string ret = "";
    int cy = ty, cx = tx;
    while (cy != sy || cx != sx) {
        auto [py, px] = parent[cy][cx];
        if (cy - py == -1 && cx == px) ret += 'U';
        else if (cy - py == 1 && cx == px) ret += 'D';
        else if (cy == py && cx - px == -1) ret += 'L';
        else if (cy == py && cx - px == 1) ret += 'R';

        cy = py;
        cx = px;
    }

    reverse(ret.begin(), ret.end());
    return ret;
}

// (sy, sx) から (ty, tx) へ path に従って線路を敷く
// 返り値: 敷いた線路の座標リスト
vpii build_rail_path(int sy, int sx, int ty, int tx, const string &path, int &turn_used, int T, vvb &blocked) {
    vpii placed;
    int cy = sy, cx = sx;

    for (int idx = 0; idx < (int)path.size(); idx++) {
        if (turn_used >= T) break;
        char d = path[idx];
        int ny = cy, nx = cx;
        if (d == 'U') ny--;
        else if (d == 'D') ny++;
        else if (d == 'L') nx--;
        else if (d == 'R') nx++;

        // 終点(ty, tx)は駅なので線路を置かない
        if (ny == ty && nx == tx) break;

        // 直線なら 1(横) / 2(縦)。角（3..6）を使う場合は問題文の番号に合わせて調整
        int rail_type = (d == 'L' || d == 'R') ? 1 : 2;
        if (idx + 1 < (int)path.size()) {
            char next_d = path[idx + 1];
            if (d != next_d) {
                if ((d == 'U' && next_d == 'L') || (d == 'R' && next_d == 'D')) rail_type = 3;
                else if ((d == 'D' && next_d == 'L') || (d == 'R' && next_d == 'U')) rail_type = 4;
                else if ((d == 'D' && next_d == 'R') || (d == 'L' && next_d == 'U')) rail_type = 5;
                else if ((d == 'U' && next_d == 'R') || (d == 'L' && next_d == 'D')) rail_type = 6;
            }
        }

        output_action(rail_type, ny, nx, turn_used, T);
        placed.push_back({ny, nx});
        blocked[ny][nx] = true;
        cy = ny;
        cx = nx;
    }

    return placed;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 1. 入力受付
    int N, M, K, T;
    if (!(cin >> N >> M >> K >> T)) return 0;

    vpii I(M), J(M);
    rep(i, 0, M) {
        int i0, j0, i1, j1;
        cin >> i0 >> j0 >> i1 >> j1;
        I[i] = {i0, j0};
        J[i] = {i1, j1};
    }

    // 2. 距離を調べる
    vpii dist_id(M);
    rep(i, 0, M) {
        int dist = abs(I[i].first - J[i].first) + abs(I[i].second - J[i].second);
        dist_id[i] = {dist, i};
    }

    // 3. 距離でソート
    sort(dist_id.begin(), dist_id.end());

    // 4. 距離の小さい順に state へ格納
    vector<State> states(M);
    rep(i, 0, M) {
        int id = dist_id[i].second;
        states[i].i0 = I[id].first;
        states[i].j0 = I[id].second;
        states[i].i1 = J[id].first;
        states[i].j1 = J[id].second;
        states[i].dist = dist_id[i].first;
    }

    // 5. 初期資金 K から、駅2つ(5000 * 2 = 10000)を引いた残りで敷ける最大線路長（1マス100想定）
    int max_able_dist = (K - 10000) / 100;

    // 6. max_able_dist 以下で最大のインデックスを取得
    int first_c = -1;
    rep(i, 0, M) {
        if (states[i].dist <= max_able_dist) {
            first_c = i;
        } else {
            break;
        }
    }

    int count = 0;
    vvb blocked(N, vb(N, false));
    ll currentK = K;
    int income1 = 0;

    if (first_c != -1) {
        int fi0 = states[first_c].i0;
        int fj0 = states[first_c].j0;
        int fi1 = states[first_c].i1;
        int fj1 = states[first_c].j1;

        string path1 = getpath_bfs(fi0, fj0, fi1, fj1, N, blocked);
        // 実際に敷く線路マス数は path1.size() - 1（始点と終点は駅）
        int rail_cnt1 = max(0, (int)path1.size() - 1);
        ll cost1 = 10000LL + 100LL * rail_cnt1;

        if (currentK >= cost1 && count + 2 + rail_cnt1 <= T) {
            // 7. 2つの駅を建設
            output_action(0, fi0, fj0, count, T);
            output_action(0, fi1, fj1, count, T);
            blocked[fi0][fj0] = true;
            blocked[fi1][fj1] = true;
            currentK -= 10000LL;

            // 8. 2駅の間をBFS経路で線路接続
            vpii placed1 = build_rail_path(fi0, fj0, fi1, fj1, path1, count, T, blocked);
            currentK -= 100LL * (ll)placed1.size();

            // 1本目開通後の1ターンあたり収入
            income1 = states[first_c].dist;
        }
    }

    // 9. 資金が15000以上になるまで待つ（収入がある前提）
    if (currentK < 15000 && income1 > 0) {
        ll need_money = 15000LL - currentK;
        int need_turns = (int)((need_money + income1 - 1) / income1);
        int wait_turns = min(need_turns, T - count);
        rep(i, 0, wait_turns) {
            output_action(-1, 0, 0, count, T);
            currentK += income1;
        }
    }

    // 10. 次のペアを探して、被らない経路で作れるなら2本目を建設
    for (int i = M - 1; i >= 0; i--) {
        if (count >= T) break;
        if (states[i].dist >= 50) continue;

        int ni0 = states[i].i0;
        int nj0 = states[i].j0;
        int ni1 = states[i].i1;
        int nj1 = states[i].j1;

        // 1本目の駅・線路マスを避けてBFS
        string path2 = getpath_bfs(ni0, nj0, ni1, nj1, N, blocked);
        if (path2.empty()) continue;

        int rail_cnt2 = max(0, (int)path2.size() - 1);
        ll cost2 = 10000LL + 100LL * rail_cnt2;
        int need_actions2 = 2 + rail_cnt2;

        // 今の資金と残りターン数で建設できるか確認
        if (currentK < cost2 || count + need_actions2 > T) continue;

        // 11. 駅を敷く
        output_action(0, ni0, nj0, count, T);
        output_action(0, ni1, nj1, count, T);
        blocked[ni0][nj0] = true;
        blocked[ni1][nj1] = true;
        currentK -= 10000LL;

        // 12. 線路を敷く
        vpii placed2 = build_rail_path(ni0, nj0, ni1, nj1, path2, count, T, blocked);
        currentK -= 100LL * (ll)placed2.size();
        break; // まずは1本追加して様子を見る
    }

    // 13. 残りターンは -1 を出力して T ターン分揃える
    while (count < T) {
        output_action(-1, 0, 0, count, T);
    }

    return 0;
}
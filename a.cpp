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

random_device rd;
mt19937 gen(rd());

// nxt[i][1] = a[i] (奇数回目), nxt[i][0] = b[i] (偶数回目)
int simulate(const int nxt[100][2], const vi& T, int N, int L) {
    int cnt[100] = {};
    int cur_id = 0;
    cnt[0] = 1; //最初の週は社員0が担当
    rep(i, 1, L) {
        cur_id = nxt[cur_id][cnt[cur_id] & 1];
        cnt[cur_id]++; //今週担当
    }

    //計算
    int error = 0;
    rep(i, 0, N) {
        error += abs(T[i] - cnt[i]);
    }
    return error;
}

int main() {
    int N, L; cin >> N >> L;
    vi T(N); rep(i, 0, N) cin >> T[i];

    //0.初期解を生成 (T[j]に比例する確率で選択)
    int nxt[100][2];
    auto pick_weighted = [&]() {
        int r = rng.rand_int(L);
        int acc = 0;
        rep(j, 0, N) {
            acc += T[j];
            if (r < acc) return j;
        }
        return N - 1;
    };
    rep(i, 0, N) {
        nxt[i][1] = pick_weighted(); // a[i]
        nxt[i][0] = pick_weighted(); // b[i]
    }

    //1.シミュレーション
    int best_score = simulate(nxt, T, N, L);

    //2.焼きなまし
    //時間管理の準備
    auto start = chrono::steady_clock::now();
    const double TIME_LIMIT = 1900.0; // 制限時間 (ms)
    
    //温度パラメータの設定
    const double START_TEMP = 500.0;
    const double END_TEMP = 1.0;
    double temp = START_TEMP;
    
    int cur_score = 0;
    
    while (true) {
        auto now = chrono::steady_clock::now();
        double elapsed = chrono::duration_cast<chrono::milliseconds>(now - start).count();
        if (elapsed >= TIME_LIMIT) break;
            
        // 温度の更新（線形冷却）
        double progress = elapsed / TIME_LIMIT;
        temp = START_TEMP + (END_TEMP - START_TEMP) * progress;

        //3.a(1)かb(0)か選ぶ
        int type = rng.rand_int(2);

        //4.1点変更
        int i1 = rng.rand_int(N);
        int i2 = rng.rand_int(N);
        int old_val = nxt[i1][type];
        nxt[i1][type] = i2;

        //5.シミュレーション
        cur_score = simulate(nxt, T, N, L);

        //遷移を受け入れるかどうかの判定
        bool accept = false;
        if (best_score > cur_score) {
            accept = true;
        } else {
            //悪くなっても確率的に許容
            double rand_real = rng.rand_double(); 
            double prob = exp((double)(best_score - cur_score) / temp);
            if (rand_real < prob) {
                accept = true;
            }
        }

        //状態の確定or差し戻し
        if (accept) {
            best_score = cur_score;
        } else {
            nxt[i1][type] = old_val;
        }
    }

    rep(i, 0, N) {
        cout << nxt[i][1] << " " << nxt[i][0] << endl;
    }
}
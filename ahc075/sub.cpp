// This code uses templates generated with AI before the contest.
// Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
//#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;
using vb = vector<bool>;
using vvi = vector<vector<int>>;
using vvb = vector<vector<bool>>;
using vpii = vector<pair<int, int>>;
using pii = pair<int, int>;

#define rep(i, s, t) for (int i = s; i < t; i++)

struct FastRNG {
    using result_type = uint64_t;
    static constexpr result_type min() { return 0; }
    static constexpr result_type max() { return UINT64_MAX; }

    uint64_t state = 88172645463325252ULL;

    inline uint64_t operator()() {
        state += 0xa0761d6478bd642fULL;
        unsigned __int128 mum = (unsigned __int128)state * (state ^ 0xe7037ed1a0b428dbULL);
        return (uint64_t)mum ^ (uint64_t)(mum >> 64);
    }

    inline uint64_t rand() {
        return (*this)();
    }

    inline int rand_int(int mod) {
        if (mod <= 1) return 0;
        return (int)(((unsigned __int128)rand() * (uint64_t)mod) >> 64);
    }

    inline double rand_double() { // [0.0, 1.0)
        return (rand() >> 11) * (1.0 / 9007199254740992.0);
    }
} rng;

int main() {
    //i!を求める
    vl fact(21); //0~20, fact[i] = i!
    fact[0] = 1; fact[1] = 1;
    rep(i, 2, 21) {
        fact[i] = fact[i-1] * i;
    }

    //2^iを求める
    vl exp(61);
    exp[0] = 1; exp[1] = 2;
    rep(i, 2, 61) {
        exp[i] = exp[i-1] * 2;
    }

    //1.入力受付
    ll N, S; cin >> N >> S;

    vl current_a(60);
    //2.ランダムに60個生成
    //current_aのi番目は、2^(i/3)-noiseにする
    //noiseは2^(i/5)
    rep(i, 0, 60) {
        ll noise = (ll)rng.rand_int(exp[i/5]);
        current_a[i] = exp[i/3] - noise;
    }

    //全体を1/3に圧縮
    rep(i, 0, 60) {
        current_a[i] /= 3; current_a[i]++;
    }    

    //3.ソート
    sort(current_a.begin(), current_a.end());

    //4.2^i <= S < 2^(i+1)を満たすiを求める
    ll neari = -1;
    ll near = exp[60];
    rep(i, 0, 60) {
        if ((ll)abs(S - exp[i]) < near) neari = i;
    }

    //5.ここではneari-1個選ばれるようにしたいので、
    //current[neari-1]+1をkにする
    ll k1 = current_a[neari] + 1;

    //6.current_aの総和とSの比率からk2を概算する
    ll sum = -1;
    rep(i, 0, 60) sum += current_a[i];

    double Sratio = (double)S / exp[60];

    ll k2 = (ll)sum * Sratio;

    ll k = k2;
    if (k > 1048576) k = 1048576;
    cout << min(k + 1000, 1048576LL) << endl; //おまじない

    rep(i, 0, 60) {
        cout << current_a[i] << " ";
    }    
}
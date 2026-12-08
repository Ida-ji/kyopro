// This code uses templates generated with AI before the contest.
// Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;


#define rep(i, s, t) for (int i = s; i < t; i++)

//変化量 (mod A) 、操作回数、ビットマスク
struct State {
    ll modVal;
    int count;
    int mask;

    //変化量 (mod A) の昇順、次に操作回数の昇順でソート
    bool operator<(const State& other) const {
        if (modVal != other.modVal) return modVal < other.modVal;
        return count < other.count;
    }
};

//負の数に対応した安全なモジュロ演算
long long safeMod(long long a, long long m) {
    long long res = a % m;
    if (res < 0) res += m;
    return res;
}

int main() {
    int N; cin >> N;
    string S; cin >> S;
    ll A; cin >> A;

    ll initialValue = 0;
    rep(i, 0, N) {
        if (S[i] == '1') {
            initialValue += (1LL << (N - 1 - i));
        }
    }

    //既に良い文字列なら0を出力して終了
    if (initialValue > 0 && initialValue % A == 0) {
        cout << 0 << endl;
        return 0;
    }

    //N文字全て1 (Sを操作して得られる最大の数) がA未満なら-1
    ll Max = 0;
    rep(i, 0, N) {
        Max += (1LL << (N - 1 - i));
    }
    if (Max < A) {
        cout << -1 << endl;
        return 0;
    }

    //前半と後半に分ける
    int n1 = N / 2;
    int n2 = N - n1;

    //すべて'0'(X = 0)になる場合を特定する
    int badMask1 = 0;
    int badMask2 = 0;
    rep(i, 0, N) {
        if (S[i] == '1') {
            if (i < n1) {
                badMask1 |= (1 << i);
            } else {
                badMask2 |= (1 << (i - n1));
            }
        }
    }

    //i文字目を変えた時の変化量 (mod A) を記録しておく
    vector<ll> delta(N);
    rep(i, 0, N) {
        ll valChange = (1LL << (N - 1 - i)) % A;
        if (S[i] == '1') {
            delta[i] = (A - valChange) % A; //負方向の変化
        } else {
            delta[i] = valChange;           //正方向の変化
        }
    }

    ll targetMod = safeMod(-initialValue, A);
    vector<State> n1States; //n1の探索結果を格納する配列
    int ans = 1e9; //最小手数

    //前半
    rep(mask1, 0, (1 << n1)) {
        ll n1CurrentMod = 0;
        int count = 0;
        rep(j, 0, n1) {
            //mask1のjビット目が立っていたら、
            //jビット目を操作する
            if ((mask1 >> j) & 1) {
                n1CurrentMod = (n1CurrentMod + delta[j]) % A;
                count++;
            }
        }
        n1States.push_back({n1CurrentMod, count, mask1});
    }

    //変化量 (mod A) でソート
    sort(n1States.begin(), n1States.end());

    //n1StatesのmodValのみを取り出した配列
    vll n1StatesModval(0);
    rep(i, 0, (1<<n1)) n1StatesModval.push_back(n1States[i].modVal);

    //後半
    rep(mask2, 0, (1 << n2)) {
        ll n2CurrentMod = 0;
        int count = 0;
        rep(j, 0, n2) {
            if ((mask2 >> j) & 1) {
                n2CurrentMod = (n2CurrentMod + delta[j + n1]) % A;
                count++;
            }
        }

        ll requiredMod = safeMod(targetMod - n2CurrentMod, A);
        
        //変化量 (mod A) がrequiredModとなるn1Statesの範囲を二分探索で調べる
        auto startIt = lower_bound(n1StatesModval.begin(), n1StatesModval.end(), requiredMod);
        auto endIt = upper_bound(n1StatesModval.begin(), n1StatesModval.end(), requiredMod);
        int startIdx = distance(n1StatesModval.begin(), startIt);
        int endIdx = distance(n1StatesModval.begin(), endIt);

        //範囲内を調べる
        rep(i, startIdx, min(startIdx+2, endIdx)) {
            int mask1 = n1States[i].mask;

            //X = 0 になる組み合わせを取り除く
            if (mask1 == badMask1 && mask2 == badMask2) {
                continue;
            }

            int totalCount = n1States[i].count + count;
            if (totalCount == 0) continue; // 変化させない場合はスキップ
            ans = min(ans, totalCount);
        }
    }

    //出力
    cout << ans << "\n";

    return 0;
}
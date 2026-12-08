// This code uses templates generated with AI before the contest.
// Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vb = vector<bool>;

#define rep(i, s, t) for (int i = s; i < t; i++)


int main() {
    ll N; cin >> N;
    //Aは1 <= A <= Nの3乗根
    ll A_limit = 0;
    ll ok = 1; ll ng = (ll)sqrt(N);
    //0.二分たん
    while (ng-ok > 1) {
        ll mid = (ok+ng)/2;
        if (mid*mid*mid <= N) {
            //A_limitはmid以上
            ok = mid;
        }
        else ng = mid; //ngは満たさない
    }
    A_limit = ok;

    ll ans = 0;
    rep(i, 1, A_limit+1) {
        //Bの範囲はA <= B <= √(N/A)
        ll B_limit = (ll)sqrt(N/i);
        rep(j, i, B_limit+1) {
            //Cの個数はfloor(N/AB) - B + 1
            ans += floor(N/(i*j)) - j + 1;
        }
    }
    cout << ans << endl;
}
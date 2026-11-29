//This code uses templates generated with AI before the contest.
//Repository URL : https://github.com/Ida-ji/kyopro/tree/main/templates
//#pragma GCC optimize("O3,unroll-loops")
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

int main() {
    //1.入力受付
    ll N; cin >> N;
    vector<ll> T(N);
    vector<vector<ll>> g(N, vector<ll>(0));
    queue<ll> q; 
    
    rep(i, 0, N) {
        cin >> T[i];
        ll k; cin >> k;
        rep(j, 0, k) {
            int a; cin >> a; a--;
            g[i].push_back(a);
        }
        
    }

    //2.BFS
    vi group(0); 
    vb seen(N, false);

    q.push(N-1); seen[N-1] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : g[u]) {
            if (seen[v]) continue;
            group.push_back(v);
            seen[v] = true;
            q.push(v);
        }
    }

    //3.総和
    ll ans = 0;
    for (int x : group) {
        ans += T[x];
    }

    cout << ans + T[N-1] << endl;


    
    
}
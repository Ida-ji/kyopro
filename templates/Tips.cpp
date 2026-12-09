#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vb = vector<bool>;
using vvi = vector<vector<int>>;
using vvb = vector<vector<bool>>;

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

int N;
int main() {
    std::vector<int> vec = {10, 20, 30, 40};
    
    // 2番目の要素（20）を削除
    vec.erase(vec.begin() + 1); 
    
    // vec は {10, 30, 40} になる

    vec.pop_back(); //配列の末尾を削除する

    // 'a' を 5回繰り返した文字列sを作る
    string s(5, 'a');

    vi idx(N*N);
    iota(idx.begin(), idx.end(), 0); //0~N*Nを生成
    shuffle(idx.begin(), idx.end(), rng); //シャッフル

    vector<int> vec = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    vector<int> result;
    unordered_set<int> seen;

    for (int n : vec) {
        if (seen.insert(n).second) { // すでに存在していなければ挿入成功
            result.push_back(n);
        }
    }

    //重複要素を削除(unique)
    vec.erase(unique(vec.begin(), vec.end()), vec.end());

    vi v = {1, 2, 4, 4, 5};
    auto it = upper_bound(v.begin(), v.end(), 4); //4 より大きい最初の要素を指すイテレータを取得
    int idx = distance(v.begin(), it); // インデックスに変換
    cout << "Index: " << idx << ", Value: " << *it << endl; 
    // 出力結果: Index: 4, Value: 5 (値 5 の位置を指す)
    //lower_boundは指定された値「以上」を探す

    //set
    set<pair<int, int>> BA;
    int a, b;
    int cnt = 0;
    // データの追加
    BA.insert({a, b});

    // データの存在確認
    if (BA.count({a, b})) {
        cnt++;
    }

    //intからstringの変換はto_string
    string sN = to_string(N);

    double value = 3.14159265;
    //小数第2位まで表示
    cout << fixed << setprecision(2) << value << endl;

    //2**iは1LL << i;で計算可能
    ll N = 1LL << 10; //2**10

    //配列の末尾の値はv.back();で取得可能

    //√(x^2+y^2)はhypot(x2 - x1, y2 - y1)で求められる

    //ソートされた配列を全探索
    do {
        //......
    } while (next_permutation(vec.begin(), vec.end()));   
}

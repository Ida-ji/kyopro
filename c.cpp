#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vb = vector<bool>;

#define rep(i, s, t) for (int i = s; i < t; i++)


//行・{どの方向に, 何マス動かすか}を決める
//動かせないなら{X, -1}を返す
pair<char, int> iCheker(vi oni, vi huku) {
    //左に動かす
    //1:oni(max) < huku(min) か判定
    int oniNum1, hukuNum1;
    //もしoniのサイズが0なら{X, -1}を返す(動かす意味がない)
    if ((int)oni.size() == 0) {
        return {'X', -1};
    }

    oniNum1 = oni.back();

    //もしhukuのサイズが0ならhukuNumは100とかにする
    //そうでないならhukuNum = huku[0];
    if ((int)huku.size() == 0) {
        hukuNum1 = 100;
    } else hukuNum1 = huku[0];


    
    if (oniNum1 < hukuNum1) {
        //左(L)にoniNum1+1だけ動かす
        return {'L', oniNum1+1};
    }
    //この後は右に動かす処理
    //2:huku(max) < oni(min)か判定
    int oniNum2, hukuNum2;
    //この時点で必ず福は1つ以上いる
    oniNum2 = oni[0];
    hukuNum2 = huku.back();
    if (hukuNum2 < oniNum2) {
        //右(R)にN-oniNum2だけ動かす
        return {'R', 20-oniNum2};
    }


    //右にも左にも動かせないならやめる
    return {'X', -1};
}

//列
pair<char, int> jCheker(vi oni, vi huku) {
    //上に動かす
    //1:oni(max) < huku(min) か判定
    int oniNum1, hukuNum1;
    //もしoniのサイズが0なら{X, -1}を返す(動かす意味がない)
    if ((int)oni.size() == 0) {
        return {'X', -1};
    }

    oniNum1 = oni.back();

    //もしhukuのサイズが0ならhukuNumは100とかにする
    //そうでないならhukuNum = huku[0];
    if ((int)huku.size() == 0) {
        hukuNum1 = 100;
    } else hukuNum1 = huku[0];
    
    if (oniNum1 < hukuNum1) {
        //上(U)にoniNum1だけ動かす
        return {'U', oniNum1+1};
    }
    //この後は下に動かす処理
    //2:huku(max) < oni(min)か判定
    int oniNum2, hukuNum2;
    //この時点で必ず福は1つ以上いる
    oniNum2 = oni[0];
    hukuNum2 = huku.back();
    if (hukuNum2 < oniNum2) {
        //下(D)にN-oniNum2だけ動かす
        return {'D', 20-oniNum2};
    }


    //右にも左にも動かせないならやめる
    return {'X', -1};
}

//行・盤面を更新する関数
string iUpdate(vi oni, vi huku, char nextDir, int moveNum) {
    if (nextDir == 'L') {
        for (int& o : oni) {
            o -= moveNum;
        }
        for (int& h : huku) {
            h -= moveNum;
        }
    }
    else if (nextDir == 'R') {
        for (int& o : oni) {
            o += moveNum;
        }
        for (int& h : huku) {
            h += moveNum;
        }
    }
    string nextS(20, '.');
    for (int o : oni) {
        if (0 <= o && o < 20) nextS[o] = 'x';
    }
    for (int h : huku) {
        if (0 <= h && h < 20) nextS[h] = 'o';
    }
    
    return nextS;
}

//列
string jUpdate(vi oni, vi huku, char nextDir, int moveNum) {
    if (nextDir == 'U') {
        for (int& o : oni) {
            o -= moveNum;
        }
        for (int& h : huku) {
            h -= moveNum;
        }
    }
    else if (nextDir == 'D') {
        for (int& o : oni) {
            o += moveNum;
        }
        for (int& h : huku) {
            h += moveNum;
        }
    }
    string nextS(20, '.');
    for (int o : oni) {
        if (0 <= o && o < 20) nextS[o] = 'x';
    }
    for (int h : huku) {
        if (0 <= h && h < 20) nextS[h] = 'o';
    }
    
    return nextS;
}


int main() {
    //1.入力受付
    int N; cin >> N;
    vector<vector<char>> grid(N, vector<char>(N));
    rep(i, 0, N) {
        string c; cin >> c;
        rep(j, 0, N) {
            grid[i][j] = c[j];
        }
    }

    //2.各行ごとに見て行く
    rep(i, 0, N) {
        //3.配列を用意
        vi oni(0); vi huku(0);
        rep(j, 0, N) {
            if (grid[i][j] == 'x') oni.push_back(j);
            else if (grid[i][j] == 'o') huku.push_back(j);
        }
        //4.移動先を求める
        auto [nextDir, moveNum] = iCheker(oni, huku);

        //5.出力
        if (nextDir != 'X') {
            rep(j, 0, moveNum) {
                cout << nextDir << " " << i << endl;
            }
        }

        //6.盤面を更新
        string nextS = iUpdate(oni, huku, nextDir, moveNum);
        rep(j, 0, N) {
            grid[i][j] = nextS[j];
        }
    }

    //7.各列ごとに見て行く
    rep(i, 0, N) {
        //配列を用意
        vi oni(0); vi huku(0);
        rep(j, 0, N) {
            if (grid[j][i] == 'x') oni.push_back(j);
            else if (grid[j][i] == 'o') huku.push_back(j);
        }
        //4.移動先を求める
        auto [nextDir, moveNum] = jCheker(oni, huku);

        //5.出力
        if (nextDir != 'X') {
            rep(j, 0, moveNum) {
                cout << nextDir << " " << i << endl;
            }
        }

        //6.盤面を更新
        string nextS = jUpdate(oni, huku, nextDir, moveNum);
        rep(j, 0, N) {
            grid[j][i] = nextS[j];
        }
    }

    //2.各行ごとに見て行く
    rep(i, 0, N) {
        //3.配列を用意
        vi oni(0); vi huku(0);
        rep(j, 0, N) {
            if (grid[i][j] == 'x') oni.push_back(j);
            else if (grid[i][j] == 'o') huku.push_back(j);
        }
        //4.移動先を求める
        auto [nextDir, moveNum] = iCheker(oni, huku);

        //5.出力
        if (nextDir != 'X') {
            rep(j, 0, moveNum) {
                cout << nextDir << " " << i << endl;
            }
        }

        //6.盤面を更新
        string nextS = iUpdate(oni, huku, nextDir, moveNum);
        rep(j, 0, N) {
            grid[i][j] = nextS[j];
        }
    }

    //7.各列ごとに見て行く
    rep(i, 0, N) {
        //配列を用意
        vi oni(0); vi huku(0);
        rep(j, 0, N) {
            if (grid[j][i] == 'x') oni.push_back(j);
            else if (grid[j][i] == 'o') huku.push_back(j);
        }
        //4.移動先を求める
        auto [nextDir, moveNum] = jCheker(oni, huku);

        //5.出力
        if (nextDir != 'X') {
            rep(j, 0, moveNum) {
                cout << nextDir << " " << i << endl;
            }
        }

        //6.盤面を更新
        string nextS = jUpdate(oni, huku, nextDir, moveNum);
        rep(j, 0, N) {
            grid[j][i] = nextS[j];
        }
    }





}
// https://github.com/tmb-ac/kyopro
#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define rep(i, N) for(int i = 0; i < N; ++i)

/* ------------------------乱数------------------------ */

random_device rd; // 乱数生成器の初期化
mt19937 gen(rd()); // メルセンヌツイスター

/* 閉区間 [rmin, rmax] の乱整数を返す */
class Rand_int {
public:
	uniform_int_distribution<int> dis;
	Rand_int(int rmin, int rmax) : dis(rmin, rmax) {}
	int operator()() { return dis(gen); }
};

/* 半開区間 [rmin, rmax) の乱実数を返す */
class Rand_float {
public:
	uniform_real_distribution<float> dis;
	Rand_float(float rmin, float rmax) : dis(rmin, rmax) {}
	float operator()() { return dis(gen); }
};

/* ---------------------各種構造体--------------------- */

/* 構造体 */
struct hoge {
	int fuga;
};

/* ---------------------パラメータ--------------------- */

int N; // 

/* --------------------------------------------------- */

/* 解く */
void solve(void) {

}

/* -----------------------入出力----------------------- */

/* 入力 */
void input(void) {

}

/* 出力 */
void output(void) {

}

/* ----------------------main関数---------------------- */

int main(void) {
	input();
	solve();
	output();
	return 0;
}
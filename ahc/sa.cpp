// https://github.com/tmb-ac/kyopro
#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define rep(i, N) for(int i = 0; i < N; ++i)

/* -------------------要調整パラメータ------------------- */

float TIME_LIMIT = 1.975; // 実行時間制限[秒]

float start_temp = 100.0; // 開始温度
float end_temp = 0.1; // 終了温度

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

/* ---------------------焼きなまし--------------------- */

int end_time = TIME_LIMIT * CLOCKS_PER_SEC; // 終了時間
int now_time = 0; // 現在時間
float now_temp_inv = start_temp; // 現在の温度の逆数

/* 最小化 */
bool simulated_annealing(int now_score, int next_score) {
	static Rand_float rand_float(0.0, 1.0);
	if(now_score > next_score) return 1;
	float prob = expf((now_score - next_score) * now_temp_inv);
	return rand_float() < prob;
}

// /* 最大化 */
// bool simulated_annealing(int now_score, int next_score) {
// 	static Rand_float rand_float(0.0, 1.0);
// 	if(now_score < next_score) return 1;
// 	float prob = expf((next_score - now_score) * now_temp_inv);
// 	return rand_float() < prob;
// }

/* 現在の時間を計測し，温度を更新 */
void update_temperature(void) {
	static float diff_temp = end_temp - start_temp; // 開始から終了までの温度差
	static float end_time_inv = 1.0 / end_time; // 終了時間の逆数
	now_time = clock();
	float now_temp = start_temp + now_time * end_time_inv * diff_temp;
	now_temp_inv = 1.0 / now_temp;
}

/* ---------------------各種構造体--------------------- */

/* 構造体 */
struct hoge {
	int fuga;
};

/* ---------------------パラメータ--------------------- */

int N; // 

/* --------------------------------------------------- */

/* 初期解生成 */
void make_init_ans(void) {

	/// TODO: 初期解生成処理を書く

}

/* スコア計算 */
int seek_score(void) {
	int score = 0;
	
	/// TODO: スコア計算処理を書く

	return score;
}

/* 解の近傍探索 - a 番目と b 番目を入れ替える */
int near_order(int now_score) {
	static Rand_int rand_int(0, N);
	static int a, b;
	a = rand_int();
	do{b = rand_int();} while(a == b);

	swap(order[a], order[b]);

	int next_score = seek_score();
	
	if(!simulated_annealing(now_score, next_score)) {
		swap(order[a], order[b]);
		return now_score;
	}

	return next_score;
}

/* 解く */
void solve(void) {
	make_init_ans();

	int now_score = seek_score();
	now_time = clock();

	int it = 0;
	while(now_time < end_time) {
		rep(i, 5000){
			it++;
			now_score = near_order(now_score);
		}
		update_temperature();
	}
	clog << "iteration: " << it << endl;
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
	// /* Optuna用: パラメータを環境変数から受け取る */
	// const char* env_start_temp = getenv("start_temp");
	// if (env_start_temp) start_temp = atof(env_start_temp);
	// {
	// 	ofstream ofs("out.txt");
	// 	if (ofs) {
	// 		ofs << "start_temp: " << start_temp << endl;
	// 	}
	// }
	input();
	solve();
	output();
	return 0;
}
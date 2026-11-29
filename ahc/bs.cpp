// https://github.com/tmb-ac/kyopro
#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define rep(i, N) for(int i = 0; i < N; ++i)

/*
 * 基本方式: 状態をコピーして遷移する，深さごとのビームサーチ．
 * 評価値・完了解のスコアの良し悪しはSCORE_MAXIMIZEで指定する．
 * 重複排除は未実装．同じ状態も別候補として扱う．
 */

#define SCORE_MAXIMIZE 1 // 1: 最大化（max），0: 最小化（min）

/* -------------------[要編集]調整パラメータ------------------- */

float TIME_LIMIT = 1.975; // 探索の実行時間制限[秒]．入出力時間は含まない
int BEAM_WIDTH = 400;    // 各深さに残す状態数（1以上）
int MAX_TURN = 1600;     // 操作回数の上限（0以上）

/* ------------------[要編集]問題ごとの実装------------------ */

/* 入力データ（探索中に変わらないものはStateに入れず，ここに置く） */
// TODO: 入力データを定義

/* 1回の操作 */
struct Action {
    // TODO: 操作の種類や対象を定義
};

/* 状態（コピー可能な値として持つ．可変データをポインタで共有しない） */
struct State {
    // TODO: 盤面など，探索中に変わるデータを定義

    /* 初期状態を生成 */
    void init(void) {
        // TODO: 入力データから初期状態を作る
    }

    /* 合法な操作を列挙 */
    vector<Action> actions(void) const {
        // TODO: この状態で実行できる操作を返す
        return {};
    }

    /* 操作を適用（合法性はactions()で保証する） */
    void apply(const Action& action) {
        (void)action;
        // TODO: 状態を更新
    }

    /* 探索用の評価値（良し悪しはSCORE_MAXIMIZEに従う） */
    ll evaluate(void) const {
        // TODO: 評価値を返す
        return 0;
    }

    /* 完了解かどうか（完了後は展開しない） */
    bool is_finished(void) const {
        // TODO: 完了条件を返す．固定手数なら状態内に手数を持たせる
        return false;
    }

    /* 完了解同士の比較に使う値（評価値と同じなら編集不要） */
    ll result_score(void) const {
        return evaluate();
    }
};

/* 入力 */
void input(void) {
    // TODO: 入力を読み込む
}

/* 出力（初期状態が完了解の場合など，ansが空になることもある） */
void output(const vector<Action>& ans) {
    for(const Action& action : ans) {
        (void)action;
        // TODO: 操作を出力
    }
}

/* ---------------------各種構造体--------------------- */

/* 現在のビームに残した状態 */
struct Node {
    State state;
    ll score;
    int history_id;
};

/* 次のビームの候補（選抜前は履歴を確定しない） */
struct Candidate {
    State state;
    ll score;
    int parent_id;
    Action action;
};

/* 復元用．過去の盤面は保存しない */
struct History {
    int parent_id;
    Action action;
};

/* ---------------------ビームサーチ--------------------- */

class BeamSearch {
    static bool better_score(ll a, ll b) {
#if SCORE_MAXIMIZE
        return a > b;
#else
        return a < b;
#endif
    }

    vector<History> history;
    int best_finished_id = -1;
    ll best_finished_score = 0;
    bool has_finished = false;
    chrono::steady_clock::time_point start_time;

    bool time_over(void) const {
        return chrono::duration<double>(chrono::steady_clock::now() - start_time).count()
            >= TIME_LIMIT;
    }

    int add_history(int parent_id, const Action& action) {
        history.push_back({parent_id, action});
        return static_cast<int>(history.size()) - 1;
    }

    vector<Action> restore(int id) const {
        vector<Action> ans;
        while(id != -1) {
            ans.push_back(history[id].action);
            id = history[id].parent_id;
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }

public:
    vector<Action> run(void) {
        assert(BEAM_WIDTH >= 1 && MAX_TURN >= 0);
        start_time = chrono::steady_clock::now();
        history.clear();
        has_finished = false;
        best_finished_id = -1;

        State init;
        init.init();
        if(init.is_finished()) return {};

        ll init_score = init.evaluate();
        vector<Node> beam;
        beam.push_back({move(init), init_score, -1});
        int fallback_id = -1;

        rep(turn, MAX_TURN) {
            if(time_over() || beam.empty()) break;
            vector<Candidate> candidates;
            bool interrupted = false;

            for(const Node& now : beam) {
                if(time_over()) {
                    interrupted = true;
                    break;
                }
                for(const Action& action : now.state.actions()) {
                    if(time_over()) {
                        interrupted = true;
                        break;
                    }
                    State next = now.state;
                    next.apply(action);

                    if(next.is_finished()) {
                        ll score = next.result_score();
                        if(!has_finished || better_score(score, best_finished_score)) {
                            has_finished = true;
                            best_finished_score = score;
                            best_finished_id = add_history(now.history_id, action);
                        }
                        continue;
                    }

                    ll score = next.evaluate();
                    candidates.push_back({move(next), score, now.history_id, action});
                }
                if(interrupted) break;
            }

            if(candidates.empty()) break;

            // 評価値が上位の候補だけを残す．先頭が最良になるようにソートする．
            auto better = [](const Candidate& a, const Candidate& b) {
                return better_score(a.score, b.score);
            };
            int keep = static_cast<int>(min(candidates.size(), size_t(BEAM_WIDTH)));
            partial_sort(candidates.begin(), candidates.begin() + keep,
                         candidates.end(), better);

            beam.clear();
            rep(i, keep) {
                Candidate& next = candidates[i];
                int id = add_history(next.parent_id, next.action);
                beam.push_back({move(next.state), next.score, id});
            }
            // 完了解がなければ，最後に到達した深さの最良状態を返す．
            // 異なる深さの評価値は比較しない．
            fallback_id = beam.front().history_id;
            if(interrupted) break;
        }

        return restore(has_finished ? best_finished_id : fallback_id);
    }
};

/* -----------------------解く----------------------- */

vector<Action> ans;

void solve(void) {
    BeamSearch beam_search;
    ans = beam_search.run();
}

/* ----------------------main関数---------------------- */

int main(void) {
    input();
    solve();
    output(ans);
    return 0;
}

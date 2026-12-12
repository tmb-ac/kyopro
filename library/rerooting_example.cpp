// 各頂点から全頂点への距離の総和を求める．
// 入力: N，続くN-1行に u v w（頂点は1-indexed，辺の重みはw）．
// 出力: 頂点1, ..., Nそれぞれについて，距離の総和を1行ずつ．
#include <bits/stdc++.h>
using namespace std;
// rerooting / zenhoui スニペットの展開部分（自作ヘッダー不要）

// 全方位木DP（頂点は0-indexed）
template <class S, class Cost = long long>
class Rerooting {
	struct Edge {
		int to;
		Cost cost;
	};

	vector<vector<Edge>> graph_;
	int edge_count_ = 0;

public:
	/// @param vertex_count 頂点数．頂点番号は 0 から vertex_count-1 まで．
	explicit Rerooting(int vertex_count) : graph_(vertex_count) {}

	/// @param u 無向辺の一方の端点．
	/// @param v 無向辺のもう一方の端点．
	/// @param cost 辺の重み．省略時は 1．
	void add_edge(int u, int v, const Cost& cost = Cost{1}) {
		const int n = static_cast<int>(graph_.size());
		assert(0 <= u && u < n && 0 <= v && v < n && u != v);
		graph_[u].push_back({v, cost});
		graph_[v].push_back({u, cost});
		++edge_count_;
	}

	/// @param identity 枝がないときの値．merge の単位元．
	/// @param merge 同じ頂点から見た2本の枝の情報を結合する関数．結合則を満たすこと．
	/// @param add_vertex 枝の集約結果に頂点自身を加える関数．
	/// @param lift lift(state,from,to,cost) は from 側の状態を to から見た枝の状態に変換する．
	/// @param traversal_root 内部の木走査を始める頂点．
	/// @return 各頂点を根とした DP の結果．頂点番号順に返す．
	/// @pre 頂点数が正なら，追加した辺で連結な木をなすこと．
	template <class Merge, class AddVertex, class Lift>
	vector<S> build(S identity, Merge merge, AddVertex add_vertex,
						 Lift lift, int traversal_root = 0) const {
		const int n = static_cast<int>(graph_.size());
		if (n == 0) return {};
		assert(0 <= traversal_root && traversal_root < n && edge_count_ == n - 1);

		// 親が子より先に現れる走査順を作る．
		vector<int> parent(n, -1), order;
		order.reserve(n);
		parent[traversal_root] = traversal_root;
		order.push_back(traversal_root);
		for (int i = 0; i < static_cast<int>(order.size()); ++i) {
			int v = order[i];
			for (const auto& edge : graph_[v]) {
				if (parent[edge.to] != -1) continue;
				parent[edge.to] = v;
				order.push_back(edge.to);
			}
		}
		assert(static_cast<int>(order.size()) == n);

		// down[v]: 親側を除いたv側のDP値（v自身を含む）．
		vector<S> down(n, identity), up(n, identity), answer(n, identity);
		for (int i = n - 1; i >= 0; --i) {
			int v = order[i];
			S aggregate = identity;
			for (const auto& edge : graph_[v]) {
				if (edge.to == parent[v]) continue;
				aggregate = merge(aggregate, lift(down[edge.to], edge.to, v, edge.cost));
			}
			down[v] = add_vertex(aggregate, v);
		}

		// up[v]: 親側からvへ辺を渡ってきた情報．
		for (int v : order) {
			const int degree = static_cast<int>(graph_[v].size());
			vector<S> incoming(degree, identity), prefix(degree + 1, identity);
			for (int i = 0; i < degree; ++i) {
				const auto& edge = graph_[v][i];
				incoming[i] = edge.to == parent[v]
					? up[v] : lift(down[edge.to], edge.to, v, edge.cost);
				prefix[i + 1] = merge(prefix[i], incoming[i]);
			}
			answer[v] = add_vertex(prefix[degree], v);

			// prefixとsuffixで子1つを除外．非可換でも順序を保つ．
			S suffix = identity;
			for (int i = degree - 1; i >= 0; --i) {
				const auto& edge = graph_[v][i];
				if (edge.to != parent[v]) {
					S without_child = merge(prefix[i], suffix);
					up[edge.to] = lift(add_vertex(without_child, v), v, edge.to, edge.cost);
				}
				suffix = merge(incoming[i], suffix);
			}
		}
		return answer;
	}
};

using ll = long long;

// 枝の先の頂点群について何を持つか．距離の総和なら，距離の和と頂点数を持つ．
struct State {
	ll sum;   // 現在の頂点からの距離の総和
	ll count; // 頂点数
};

// 同じ頂点から見た2本の枝の情報をまとめる．結合則を満たす演算を使う．
State merge_state(State a, State b) {
	return {a.sum + b.sum, a.count + b.count};
}

// 枝をまとめた状態に頂点 v 自身を加える．葉では単位元が渡される．
State add_vertex(State a, int /* v */) {
	return {a.sum, a.count + 1}; // 自分自身までの距離は0
}

// from 側の頂点群を隣の to から見た状態に変換する．距離は各頂点につき cost 増える．
State lift(State a, int /* from */, int /* to */, ll cost) {
	return {a.sum + a.count * cost, a.count};
}

int main() {
	int n;
	cin >> n;
	Rerooting<State> dp(n);
	for (int i = 0; i < n - 1; ++i) {
		int u, v;
		ll w;
		cin >> u >> v >> w;
		dp.add_edge(u - 1, v - 1, w);
	}


	// 第1引数は空の枝集合を表す単位元．左右どちらからマージしても相手の状態を保つ値にする．
	auto answer = dp.build(State{0, 0}, merge_state, add_vertex, lift);
	for (const auto& a : answer) cout << a.sum << '\n';
}

#pragma once

#include <cassert>
#include <vector>

// 使用側で #include <bits/stdc++.h> と using namespace std; を用意する．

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
	explicit Rerooting(int n) : graph_(n) {}

	void add_edge(int u, int v, const Cost& cost = Cost{1}) {
		const int n = static_cast<int>(graph_.size());
		assert(0 <= u && u < n && 0 <= v && v < n && u != v);
		graph_[u].push_back({v, cost});
		graph_[v].push_back({u, cost});
		++edge_count_;
	}

	template <class Merge, class AddVertex, class Lift>
	vector<S> build(S identity, Merge merge, AddVertex add_vertex,
						 Lift lift, int root = 0) const {
		const int n = static_cast<int>(graph_.size());
		if (n == 0) return {};
		assert(0 <= root && root < n && edge_count_ == n - 1);

		// 親が子より先に現れる走査順を作る．
		vector<int> parent(n, -1), order;
		order.reserve(n);
		parent[root] = root;
		order.push_back(root);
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

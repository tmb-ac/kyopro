#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>
using namespace std;
#include "../library/rerooting.hpp"

using ll = long long;
using Graph = vector<vector<pair<int, ll>>>;
struct State { ll sum, count; };

static auto merge_sum = [](State a, State b) -> State {
	return {a.sum + b.sum, a.count + b.count};
};
static auto add_vertex = [](State a, int) -> State {
	return {a.sum, a.count + 1};
};
static auto lift_sum = [](State a, int, int, ll w) -> State {
	return {a.sum + a.count * w, a.count};
};

// 全頂点から探索し，距離の総和・最遠距離を愚直に計算する．
static void check_distances(const Graph& graph) {
	int n = static_cast<int>(graph.size());
	Rerooting<State> sums(n);
	Rerooting<ll> farthest(n);
	for (int u = 0; u < n; ++u) {
		for (auto [v, w] : graph[u]) if (u < v) {
			sums.add_edge(u, v, w);
			farthest.add_edge(u, v, w);
		}
	}
	auto merge_max = [](ll a, ll b) { return max(a, b); };
	auto add_self = [](ll a, int) { return a; };
	auto lift_max = [](ll a, int, int, ll w) { return a + w; };
	for (int traversal_root : {0, n - 1}) {
		auto actual = sums.build(State{0, 0}, merge_sum, add_vertex, lift_sum, traversal_root);
		auto maximum = farthest.build(0LL, merge_max, add_self, lift_max, traversal_root);
		for (int start = 0; start < n; ++start) {
			vector<int> parent(n, -1), order{start};
			vector<ll> distance(n);
			parent[start] = start;
			for (int i = 0; i < static_cast<int>(order.size()); ++i) {
				int u = order[i];
				for (auto [v, w] : graph[u]) if (parent[v] == -1) {
					parent[v] = u;
					distance[v] = distance[u] + w;
					order.push_back(v);
				}
			}
			ll sum = 0;
			for (ll d : distance) sum += d;
			assert(actual[start].sum == sum && actual[start].count == n);
			assert(maximum[start] == *max_element(distance.begin(), distance.end()));
		}
	}
}

// 隣接順に依存する非可換DP．liftのfrom/toも検証する．
static string brute_string(const Graph& g, int v, int parent) {
	string s;
	for (auto [to, w] : g[v]) {
		(void)w;
		if (to != parent) {
			s += to_string(to) + ">" + to_string(v)
				+ brute_string(g, to, v);
		}
	}
	return "(" + to_string(v) + ":" + s + ")";
}

static void check_noncommutative() {
	Graph g(7);
	Rerooting<string> dp(7);
	// 頂点番号順ではない隣接順にする．
	for (auto [u, v] : {pair{2, 5}, {1, 2}, {2, 0}, {0, 4}, {4, 3}, {0, 6}}) {
		g[u].push_back({v, 1});
		g[v].push_back({u, 1});
		dp.add_edge(u, v);
	}
	auto merge = [](const string& a, const string& b) { return a + b; };
	auto add = [](const string& a, int v) {
		return "(" + to_string(v) + ":" + a + ")";
	};
	auto lift = [](const string& a, int from, int to, ll) {
		return to_string(from) + ">" + to_string(to) + a;
	};
	for (int root = 0; root < 7; ++root) {
		auto result = dp.build(string{}, merge, add, lift, root);
		for (int v = 0; v < 7; ++v) assert(result[v] == brute_string(g, v, -1));
	}
}

int main() {
	Rerooting<State> empty(0);
	assert(empty.build(State{0, 0}, merge_sum, add_vertex, lift_sum).empty());
	mt19937 rng(20261211);
	int cases = 0;
	for (int n = 1; n <= 60; ++n) {
		for (int trial = 0; trial < 20; ++trial) {
			Graph g(n);
			for (int v = 1; v < n; ++v) {
				int u = trial == 0 ? 0 : (trial == 1 ? v - 1 : rng() % v);
				ll w = rng() % 100; // 重み0も含める
				g[u].push_back({v, w});
				g[v].push_back({u, w});
			}
			check_distances(g);
			++cases;
		}
	}
	check_noncommutative();

	// 深い木で再帰スタックを使わないことと，long longの集計を確認．
	constexpr int n = 200000;
	Rerooting<State> chain(n);
	for (int i = 1; i < n; ++i) chain.add_edge(i - 1, i);
	auto result = chain.build(State{0, 0}, merge_sum, add_vertex, lift_sum);
	for (int i = 0; i < n; ++i) {
		ll left = i, right = n - 1 - i;
		assert(result[i].sum == left * (left + 1) / 2 + right * (right + 1) / 2);
		assert(result[i].count == n);
	}
	cout << "OK: " << cases << " trees, noncommutative DP, and a 200000-vertex chain\n";
}

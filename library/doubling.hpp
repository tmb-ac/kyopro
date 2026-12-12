#pragma once

#include<cassert>
#include<utility>
#include<vector>

// 使用側で using namespace std，ll，rep を含む提出用テンプレートを用意する．

/// 各状態からの遷移先と，遷移に沿った重みの集約結果を求める．
/// @tparam T 1回分の重みと集約結果の型．
/// @tparam op 前半と後半の重みを遷移順に結合する関数．結合則を満たすこと．
/// @tparam e op の単位元を返す引数なしの関数．
template<class T,auto op,auto e>
class Doubling{
	vector<vector<pair<int,T>>> Table;

public:
	/// @param NextState 各頂点から1回遷移した先の頂点番号（0-indexed）．
	/// @param TransitionWeight 各頂点からの1回分の遷移の重み．要素数は NextState と同じ．
	Doubling(const vector<int>& NextState,const vector<T>& TransitionWeight):Table(1){
		assert(NextState.size()==TransitionWeight.size());
		auto& row=Table.back();
		row.reserve(NextState.size());
		rep(v,(ll)NextState.size())row.emplace_back(NextState[v],TransitionWeight[v]);
	}

	/// 各遷移の重みを単位元 e() にする．
	/// @param NextState 各頂点から1回遷移した先の頂点番号（0-indexed）．
	explicit Doubling(const vector<int>& NextState)
		:Doubling(NextState,vector<T>(NextState.size(),e())){}

	/// @param from 始点の頂点番号（0-indexed）．
	/// @param steps 遷移回数（0 以上）．
	/// @return {到達頂点，遷移順に集約した重み}．steps が 0 なら {from，e()}．
	pair<int,T> jump(int from,ll steps){
		// 必要な段を作り，次の問い合わせでも使う．
		assert(steps>=0);
		int current=from;
		T weight=e();
		for(int i=0;steps;i++,steps/=2){
			if(i==(int)Table.size()){
				const auto& prev=Table.back();
				vector<pair<int,T>> row;
				row.reserve(prev.size());
				rep(u,(ll)prev.size()){
					const auto& [w,a]=prev[u];
					const auto& [x,b]=prev[w];
					row.emplace_back(x,op(a,b));
				}
				Table.push_back(move(row));
			}
			if(steps%2){
				const auto& [u,cost]=Table[i][current];
				weight=op(weight,cost);
				current=u;
			}
		}
		return {current,weight};
	}
};

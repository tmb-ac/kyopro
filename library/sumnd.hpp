#pragma once
#include <cassert>
#include <cstddef>
#include <stdexcept>
#include <vector>

// 任意次元累積和．座標は0-indexed，区間の両端を含む．
template<class T=long long>
class sumnd{
	using ll=long long;
	std::vector<ll> dim;
	std::vector<std::size_t> stride;
	std::vector<T> sum;
	bool built=false;

	// 包除原理．下端が0の軸は減算項を作らない．
	T query(const std::vector<std::size_t>&delta,std::size_t d,std::size_t i) const{
		if(d==delta.size()) return sum[i];
		return query(delta,d+1,i)-query(delta,d+1,i-delta[d]);
	}

public:
	// dim[k]: k番目の軸の要素数．各座標は0〜dim[k]-1．
	explicit sumnd(const std::vector<ll>&D):dim(D),stride(D.size()){
		std::size_t n=1;
		for(std::size_t k=D.size();k>0;){
			--k;
			if(D[k]<=0||static_cast<unsigned long long>(D[k])>sum.max_size()/n)
				throw std::length_error("invalid sumnd dimensions");
			stride[k]=n;
			n*=static_cast<std::size_t>(D[k]);
		}
		sum.assign(n,T{});
	}

	// 最後の軸が最も速く変化する順に平坦化する．
	std::size_t index(const std::vector<ll>&p) const{
		assert(p.size()==dim.size());
		std::size_t i=0;
		for(std::size_t k=0;k<dim.size();k++){
			assert(0<=p[k]&&p[k]<dim[k]);
			i+=static_cast<std::size_t>(p[k])*stride[k];
		}
		return i;
	}

	// build前に点の値を加算する．
	void add(const std::vector<ll>&p,const T&v=T{1}){
		add_flat(index(p),v);
	}
	void add_flat(std::size_t i,const T&v=T{1}){
		assert(!built&&i<sum.size());
		sum[i]+=v;
	}

	// 各軸に沿って累積和を取る．buildは一度だけ呼ぶ．
	void build(){
		assert(!built);
		for(std::size_t k=0;k<dim.size();k++){
			std::size_t s=stride[k],b=s*static_cast<std::size_t>(dim[k]);
			for(std::size_t i=0;i<sum.size();i+=b){
				for(std::size_t j=i+s;j<i+b;j++){
					sum[j]+=sum[j-s];
				}
			}
		}
		built=true;
	}

	// 全軸の下端が0，上端がrの領域和．
	T get_prefix(const std::vector<ll>&r) const{
		return get_prefix_flat(index(r));
	}
	T get_prefix_flat(std::size_t i) const{
		assert(built&&i<sum.size());
		return sum[i];
	}

	// 各軸の範囲[l[k],r[k]]の領域和．下端>上端なら0．
	T get_sum(const std::vector<ll>&l,const std::vector<ll>&r) const{
		assert(built);
		std::size_t ri=index(r);
		index(l);
		std::vector<std::size_t> delta;
		for(std::size_t k=0;k<dim.size();k++){
			if(l[k]>r[k]) return T{};
			if(l[k]>0) delta.push_back(static_cast<std::size_t>(r[k]-l[k]+1)*stride[k]);
		}
		return query(delta,0,ri);
	}
};

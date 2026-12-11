#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
#define rep(i, N) for(ll i = 0; i < N; i++)

template<class S_type, S_type (*op)(S_type, S_type), S_type (*e)()>
class segtree {
private:
	int size = 1;
	vector<S_type> data;
	vector<pair<int, int>> range;
public:
	segtree(const vector<S_type>& v) {
		while(size < v.size()) size *= 2;
		size *= 2; size--;
		data.resize(size, e());
		range.resize(size);
		for(int i = 0; i < (size + 1) / 2; i++) {
			if(i < v.size())data[size / 2 + i] = v[i];
			range[size / 2 + i] = {i, i};
		}
		for(int i = size / 2 - 1; i >= 0; i--) {
			data[i] = op(data[i * 2 + 1], data[i * 2 + 2]);
			range[i] = {
				range[i * 2 + 1].first,
				range[i * 2 + 2].second
			};
		}
	}
	void set(int id, S_type x) {
		int now = size / 2 + id;
		data[now] = x;
		while(0 < now) {
			now = (now - 1) / 2;
			data[now] = op(data[now * 2 + 1], data[now * 2 + 2]);
		}
	}
	S_type get(int id) {
		return data[size / 2 + id];
	}
	S_type prod(int l, int r) {
		S_type ret=e();
		stack<int> s;
		s.push(0);
		while(!s.empty()){
			int now = s.top(); s.pop();
			if(l <= range[now].first && range[now].second <= r) {
				ret = op(ret, data[now]);
			} else if(max(range[now].first, l) <= min(range[now].second, r)) {
				s.push(2 * now + 2); // スタックなので右から積み、左から処理する
				s.push(2 * now + 1);
			}
		}
		return ret;
	}
};

/* S_type:セグ木で使う型 */
using S_type = ll;
/* op:セグ木に載せたい演算 */
S_type op(S_type a, S_type b) {return min(a, b);}
/* e:opを用いてもデータを変化させない値 */
S_type e(void) {return INT64_MAX;}

int main(void) {
	ll N,Q;

	cin >> N >> Q;
	vector<S_type> A(N);
	rep(i, N) cin >> A[i];

	segtree<S_type, op, e> seg(A);

	rep(i,Q){
		ll type;
		cin>>type;
		if(type==1){
			ll p,x;
			cin >> p >> x;
			p--;
			seg.set(p, x);
		}else{
			ll l, r;
			cin >> l >> r;
			l--; r--;
			cout<<seg.prod(l,r)<<endl;
		}
	}

	return 0;
}
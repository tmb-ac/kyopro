#include<bits/stdc++.h>
using namespace std;
using ll=long long;
#include "../library/sumnd.hpp"

int main(){
	mt19937 rng(136);
	for(int d=0;d<=6;d++){
		for(int tc=0;tc<25;tc++){
			vector<ll>D(d);
			size_t n=1;
			for(auto&x:D){
				x=1+rng()%4;
				n*=x;
			}
			sumnd<ll> sum(D);
			vector<ll>A(n);
			vector<vector<ll>>P(n,vector<ll>(d));
			for(size_t i=0;i<n;i++){
				size_t x=i;
				for(int k=d-1;k>=0;k--){
					P[i][k]=x%D[k];
					x/=D[k];
				}
				assert(sum.index(P[i])==i);
				A[i]=static_cast<int>(rng()%201)-100;
				if(i%2==0) sum.add(P[i],A[i]);
				else sum.add_flat(i,A[i]);
				sum.add(P[i],3);
				A[i]+=3;
			}
			sum.build();
			for(int q=0;q<100;q++){
				vector<ll>l(d),r(d),z(d,0);
				for(int k=0;k<d;k++){
					l[k]=rng()%D[k];
					r[k]=rng()%D[k];
				}
				ll ans=0,pref=0;
				for(size_t i=0;i<n;i++){
					bool ok=true,pre=true;
					for(int k=0;k<d;k++){
						ok &= l[k]<=P[i][k]&&P[i][k]<=r[k];
						pre &= P[i][k]<=r[k];
					}
					if(ok) ans+=A[i];
					if(pre) pref+=A[i];
				}
				assert(sum.get_sum(l,r)==ans);
				assert(sum.get_prefix(r)==pref);
				assert(sum.get_prefix_flat(sum.index(r))==pref);
				assert(sum.get_sum(z,r)==pref);
			}
		}
	}
	// 6桁の座標を整数のまま扱えることを確認．
	sumnd<ll> digits(vector<ll>(6,10));
	digits.add_flat(4);
	digits.add_flat(8);
	digits.add_flat(12);
	digits.add_flat(90);
	digits.build();
	assert(digits.get_prefix_flat(999987)==2);
	assert(digits.get_sum({0,0,0,0,0,4},{0,0,0,0,9,8})==2);
	cout<<"OK"<<endl;
}

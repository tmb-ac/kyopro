#include<bits/stdc++.h>
using namespace std;
#define rep(i,N) for(i=0;i<N;i++)
#define ll long long

class sum1d{
private:
	ll x;
	vector<ll>sum;
public:
	/// @param A 1-indexed の入力配列．各軸の添字 0 は 0 で埋める．
	/// @param x_size x 軸の要素数（添字 0 を除く）．
	sum1d(vector<ll>A,ll x_size){
		x=x_size;sum=A;
		ll i,j;
		rep(i,x)sum[i+1]+=sum[i];
	}
	/// @param first 区間の下端（含む，1-indexed）．
	/// @param last 区間の上端（含む，1-indexed）．
	/// @return 指定範囲の総和．いずれかの下端が 0 以下，または上端が軸の要素数を超える場合は INT64_MAX．
	ll get_sum(ll first,ll last){
		if(first<=0||x<last)return INT64_MAX;
		ll ret=0;
		ret+=sum[last  ];
		ret-=sum[first-1];
		return ret;
	}
};

int main(void){
	ll N,Q;
	ll query[200009][4];

	ll i,j,k;

	cin>>N;

	ll dim1=N;
	vector<ll>A(dim1+1,0);

	rep(i,N)cin>>A[i+1];
	cin>>Q;
	rep(i,Q)rep(j,2)cin>>query[i][j];

	sum1d sum(A,dim1);

	rep(i,Q){
		cout<<sum.get_sum(query[i][0],query[i][1])<<endl;
	}

	return 0;
}
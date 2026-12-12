#include<bits/stdc++.h>
using namespace std;
#define rep(i,N) for(i=0;i<N;i++)
#define ll long long

class sum3d{
private:
	ll x,y,z;
	vector<vector<vector<ll>>>sum;
public:
	/// @param A 1-indexed の入力配列．各軸の添字 0 は 0 で埋める．
	/// @param x_size x 軸の要素数（添字 0 を除く）．
	/// @param y_size y 軸の要素数（添字 0 を除く）．
	/// @param z_size z 軸の要素数（添字 0 を除く）．
	sum3d(vector<vector<vector<ll>>>A,ll x_size,ll y_size,ll z_size){
		x=x_size;y=y_size;z=z_size;sum=A;
		ll i,j,k;
		rep(i,x)rep(j,y+1)rep(k,z+1)sum[i+1][j][k]+=sum[i][j][k];
		rep(i,x+1)rep(j,y)rep(k,z+1)sum[i][j+1][k]+=sum[i][j][k];
		rep(i,x+1)rep(j,y+1)rep(k,z)sum[i][j][k+1]+=sum[i][j][k];
	}
	/// @param x_first x 軸の下端（含む，1-indexed）．
	/// @param x_last x 軸の上端（含む，1-indexed）．
	/// @param y_first y 軸の下端（含む，1-indexed）．
	/// @param y_last y 軸の上端（含む，1-indexed）．
	/// @param z_first z 軸の下端（含む，1-indexed）．
	/// @param z_last z 軸の上端（含む，1-indexed）．
	/// @return 指定範囲の総和．いずれかの下端が 0 以下，または上端が軸の要素数を超える場合は INT64_MAX．
	ll get_sum(ll x_first,ll x_last,ll y_first,ll y_last,ll z_first,ll z_last){
		if(x_first<=0||x<x_last)return INT64_MAX;
		if(y_first<=0||y<y_last)return INT64_MAX;
		if(z_first<=0||z<z_last)return INT64_MAX;
		ll ret=0;
		ret+=sum[x_last  ][y_last  ][z_last  ];
		ret-=sum[x_first-1][y_last  ][z_last  ];
		ret-=sum[x_last  ][y_first-1][z_last  ];
		ret-=sum[x_last  ][y_last  ][z_first-1];
		ret+=sum[x_first-1][y_first-1][z_last  ];
		ret+=sum[x_last  ][y_first-1][z_first-1];
		ret+=sum[x_first-1][y_last  ][z_first-1];
		ret-=sum[x_first-1][y_first-1][z_first-1];
		return ret;
	}
};

int main(void){
	ll N,Q;
	ll query[200009][6];

	ll i,j,k;

	cin>>N;

	ll dim1=N,dim2=N,dim3=N;
	vector<vector<vector<ll>>>A(dim1+1,vector<vector<ll>>(dim2+1,vector<ll>(dim3+1,0)));

	rep(i,N)rep(j,N)rep(k,N)cin>>A[i+1][j+1][k+1];
	cin>>Q;
	rep(i,Q)rep(j,6)cin>>query[i][j];

	sum3d sum(A,dim1,dim2,dim3);

	rep(i,Q){
		cout<<sum.get_sum(query[i][0],query[i][1],query[i][2],query[i][3],query[i][4],query[i][5])<<endl;
	}

	return 0;
}
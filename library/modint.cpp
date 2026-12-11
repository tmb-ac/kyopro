#include<bits/stdc++.h>
using namespace std;
#define rep(i,N) for(i=0;i<N;i++)
#define ll long long

ll mod=998'244'353;//ll mod=1'000'000'007;
class mint{
private:
    ll v;
public:
    /*初期化*/
    mint(ll value=0){
        assert(mod > 1);
        v=value%mod;
        if(v<0)v+=mod;
    }
    /*演算子オーバーロード*/
    bool operator==(mint a) const {return v==a.val();}
    bool operator!=(mint a) const {return v!=a.val();}
    bool operator==(ll a) const {return v==a;}
    bool operator!=(ll a) const {return v!=a;}

    mint& operator++(void){if(++v==mod)v=0; return *this;}
    mint& operator--(void){if(v==0)v=mod; --v; return *this;}

    mint operator++(int){mint ret=*this; ++*this; return ret;}
    mint operator--(int){mint ret=*this; --*this; return ret;}

    mint operator+(mint a) const {return mod<=v+a.v ? v+a.v-mod : v+a.v;}
    mint operator-(mint a) const {return v-a.v<0 ? v-a.v+mod : v-a.v;}
    mint operator*(mint a) const {return (v*a.v)%mod;}
    // mod は素数であること。0 での除算は不可。
    mint operator/(mint a) const {return *this * a.inv();}

    mint operator+(ll a) const {mint aa=a%mod; return *this+aa;}
    mint operator-(ll a) const {mint aa=a%mod; return *this-aa;}
    mint operator*(ll a) const {mint aa=a%mod; return *this*aa;}
    mint operator/(ll a) const {mint aa=a%mod; return *this/aa;}

    mint& operator+=(mint a){*this=*this+a; return *this;}
    mint& operator-=(mint a){*this=*this-a; return *this;}
    mint& operator*=(mint a){*this=*this*a; return *this;}
    mint& operator/=(mint a){*this=*this/a; return *this;}

    mint& operator+=(ll a){*this=*this+a; return *this;}
    mint& operator-=(ll a){*this=*this-a; return *this;}
    mint& operator*=(ll a){*this=*this*a; return *this;}
    mint& operator/=(ll a){*this=*this/a; return *this;}

    /*値を返す*/
    ll val(void) const {return v;}
    /*K乗の値を繰り返し二乗法で求める*/
    mint pow(ll K) const {
        assert(K >= 0);
        mint a=*this;
        mint ret=1;
        for(;K!=0;K/=2){
            if(K%2)ret=ret*a;
            a=a*a;
        }
        return ret;
    }
    /*逆元を求める（mod は素数）*/
    mint inv(void) const {assert(v != 0); return this->pow(mod-2);}
};
mint operator+(ll a,mint b){mint aa=a;return aa+b;}
mint operator-(ll a,mint b){mint aa=a;return aa-b;}
mint operator*(ll a,mint b){mint aa=a;return aa*b;}
mint operator/(ll a,mint b){mint aa=a;return aa/b;}

int main(void){
    ll N;
    ll A[200009];

    ll i,j,k;

    return 0;
}
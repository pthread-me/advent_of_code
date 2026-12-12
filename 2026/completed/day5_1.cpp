#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

/*
 *  Im hardcoding the instructions in functions
 */

ll replace(ll a, ll b, ll c){
  ll pos{1};
  ll res{0};
  
  do{
    ll v = a % 10;
    if(v==b) v = c;

    res += (v*pos);
    pos *= 10;
    a/=10;
  }while(a>0);
  return res;
}


ll bksp(ll a){
  return a/10;
}
ll zero_to_three(ll a){
  return replace(a, 0, 3);
}
ll one_to_nine(ll a){
  return replace(a, 1, 9);
}
ll times_6(ll a){
 return a*6; 
}
ll append_7(ll a){
  return a*10 + 7;
}
ll append_1(ll a){
  return a*10 + 1;
}
ll times_8(ll a){
  return a*8;
}
ll div_2(ll a){
  return a/2;
}
ll octal(ll a){
  ll res{0};
  for(ll i{1}; a>0; i*=10){
    ll v = a%8;
    a/=8;
    res += (v*i);
  }
  return res;
}

void bt(set<ll>& res, auto const& funcs, ll a, ll depth) {
  if(depth > 3) return;
  res.insert(a);
  for(auto f: funcs){
    bt(res, funcs, f(a), depth+1);
  }
}

int main(){
  auto funcs = vector{bksp, zero_to_three, one_to_nine, times_6, times_8, append_1, append_7, div_2, octal};
  set<ll> res{};
  ll ans{0};

  bt(res, funcs, 0, 0);
  for(auto val: res){
    ans += val;  
  }

  println("{}", ans);
}

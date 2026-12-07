#include <bits/stdc++.h>

using namespace std;
using ll = long long;

int main(){
  
  ll c;
  map<ll,ll> freq{};

  while(cin >> c){
    freq[c]++;
  }

  vector<pair<ll,ll>> top3(3, {0, numeric_limits<ll>().max()});


  for(auto [e, c]: freq){
    if(c < top3[0].second){
      top3[0] = {e,c};
    }

    // reshuffle
    for(ll i=0; i<2; ++i){
      if(top3[i].second < top3[i+1].second) swap(top3[i], top3[i+1]); 
      else break;
    }
  }

  println("{}", accumulate(top3.begin(), top3.end(), 1ll, [](ll prev, auto cur) -> ll {
      return prev * cur.first; 
  }));
}

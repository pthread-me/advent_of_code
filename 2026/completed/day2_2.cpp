#include <bits/stdc++.h>


/**
 * Transposing the lookup from day2_1, lookup[x][y] = while at char x the distance to
 * the next y.
 *  
 * Then its just a loop and finding the max, while keeping a freq table
 *
 */

using namespace std;
using ll = long long;
ll MIN = numeric_limits<ll>::min();

enum class Seq {
  R=0, O, Y, G, B, V
};
ll colors {6};


auto input_map(char e) -> Seq {
  switch (e) {
    case 'r': return Seq::R; 
    case 'o': return Seq::O; 
    case 'y': return Seq::Y; 
    case 'g': return Seq::G;  
    case 'b': return Seq::B; 
    case 'v': return Seq::V; 
    default: unreachable();
  }
};

int main(){
  string prog;
  cin >> prog;

  vector<vector<ll>> lookup{};
  lookup.push_back({6,1,2,3,4,5});

  for(ll i=colors-1; i>0; --i){
    auto p = vector(lookup[0].begin(), lookup[0].end());
    rotate(p.begin(), next(p.begin(), i), p.end());
    lookup.push_back(p);
  }

  ll ans{0};
  Seq prev{Seq::R};
  map<Seq, ll> freq{};

  for(char e: prog){
    freq[input_map(e)]++;
  }

  for(ll i{0}; i<prog.size(); ++i){
    pair<Seq, ll> m{Seq::R, MIN};  
    for(ll c{0}; c<6; ++c){
      if( freq[static_cast<Seq>(c)] && lookup[static_cast<ll>(prev)][c] > m.second){
        m = {static_cast<Seq>(c), lookup[static_cast<ll>(prev)][c]};
      }
    }
    ans += m.second;
    prev = m.first;
    freq[m.first]--;
  }

  println("{}", ans);
}

#include <bits/stdc++.h>

/**
 * Main idea here is that given you are at letter X, the distance to Y will 
 * always be the same, aka its a pre-built dp lookup.
 * 
 * The lookup table here is as follows:
 *  lookup =  The distance to the next Y char while at X is at lookup[Y][X]
 * 
 * Constructing this is just rotating the {6,5,4,3,2,1} vector rightwards
 */


using namespace std;
using ll = long long;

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
  lookup.push_back({6,5,4,3,2,1});
  for(ll i=colors-1; i>0; --i){
    auto p = vector(lookup[0].begin(), lookup[0].end());
    rotate(p.begin(), next(p.begin(), i), p.end());
    lookup.push_back(p);
  }


  ll ans{0};
  Seq prev{Seq::R};

  for(char e: prog){
    Seq cur = input_map(e);
    ans += lookup[(int)cur][(int)prev];
    prev = cur;
  }
  println("{}", ans);
}

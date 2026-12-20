#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
namespace sr = std::ranges;
namespace srv = sr::views;

template <typename A, typename B> 
  requires std::is_arithmetic_v<A> and std::is_arithmetic_v<B>
pair<A,B> operator-(pair<A,B> const &a, pair<A,B> const &b){
  return pair{a.first-b.first, a.second-b.second};
}

auto bfs(vector<vector<ll>> const& adj, ll s, ll t) -> ll{
  vector<ll> dist(adj.size(), -1);
    queue<ll> q;
    q.push(s);
    dist[s] = 0;
    while (!q.empty()) {
        ll u = q.front(); q.pop();
        if (u == t) return dist[u];
        for (ll v : adj[u]) {
            if (dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
  unreachable();
}

auto relative_pos(vector<vector<ll>> const& adj, ll L, ll R, ll t) -> pair<ll,ll>{
  ll dl = bfs(adj, L, t);
  ll dr = bfs(adj, R, t);
  ll D = bfs(adj, L, R);
  ll y = (dl+dr-D)/2;
  assert( (dl+dr-D) % 2 == 0);
  ll x = dl - y;
  return {x,y};
}


// Input of the form
// [p1a p2a]
// [p1b p2b]
auto det(pair<ll,ll> col1, pair<ll,ll> col2) -> ll{
  return (col1.first*col2.second) - (col2.first*col1.second);
}


int main(){
  string line;
  vector<vector<ll>> adj{};
  // building the matrix, but terms arent sequential so we need cordinate comp
  unordered_map<ll, ll> in_to_prog{}, prog_to_in{};

  // input mapping since its not uniform
  auto input_comp = [&](ll x){
    if(!in_to_prog.contains(x)){
      in_to_prog[x] = adj.size();
      prog_to_in[adj.size()] = x;
      adj.push_back({});
    }
  };

  // read input, construct adj list and map input
  while(cin >> line){
    sr::transform(line, line.begin(), [](char e){
      if(e==',' || e=='-') e = ' ';
      return e;
    });
    auto tokens = istringstream(line);
    ll k,v;
    tokens >> k;
    input_comp(k);
    k = in_to_prog[k];

    while(tokens >> v){
      input_comp(v);
      v = in_to_prog[v];
      adj[k].push_back(v);
      adj[v].push_back(k);
    }
  }


  ll A_id{in_to_prog[1]},B_id{in_to_prog[2]},C_id{in_to_prog[3]}, P_id{in_to_prog[2026]}; // given know cordinates
  pair<ll,ll> A{47,30}, B{29,59}, C{56,35};                                                      
  //pair<ll,ll> A{11,20}, B{10,22}, C{12,20};                                                      

  
  // Gives 1 of 3 of the adj corners L and R
  ll L,R;
  tie(L,R) = 
    get<1>(sr::min(
      adj | srv::enumerate
      | srv::filter([](auto const& r){return get<1>(r).size() == 2;}) 
      | srv::transform([](auto const& r){return get<0>(r);})
      | srv::pairwise_transform([&adj = as_const(adj)](ll l, ll r){
          return pair{bfs(adj, l, r), pair{l,r}};
          })
      | sr::to<vector<pair<ll,pair<ll,ll>>>>()
      , {}
      , [](auto& p){return get<0>(p);}
    ));

  // I first need to find the actual positions of A B C so A' B' C'
  // We can do this by taking the adj corners as L,R were L is as (0,0) and R is at (N-1,0)
  // Then d_L(u) = x+y
  //      d_R(u) = N-1-x + y
  // And we solve the system of x and y
  auto A_p  = relative_pos(adj, L, R, A_id);
  auto B_p  = relative_pos(adj, L, R, B_id);
  auto C_p  = relative_pos(adj, L, R, C_id);
  auto P_p = relative_pos(adj, L, R, P_id);

  // To get the barycentric coordinates
  // P' = αA' + βB' + λC'
  // 1 = α + β + λ so A' = αA' + βA' + λA'
  // so P' - A = β(B'-A') + λ(C' - A')
  // Since all Caps are 2x1 vectors we can re-write this in matrix form
  // [p'x - a'x] = β[b'x - a'x] + λ[c'x - a'x]
  // [p'y - a'y] =  [b'y - a'y] +  [c'y - a'y]
  //
  // Then again the 2x1 vectors on the write can be represented as 2x2 * 2x1 
  // [p'x - a'x] =  [b'x - a'x  c'x - a'x] [β]
  // [p'y - a'y]    [b'y - a'y  c'y - a'y] [λ]
  //
  // The above just gives us the equations as a 2x1 vector.
  // This allows us to use cramers rule to find β and λ since all other values are known
  ld α, β, λ;
  auto const BA = B_p - A_p;
  auto const CA = C_p - A_p;
  auto const PA = P_p - A_p;
  ll det_M = det(BA, CA);
  ll det_Mβ = det(PA, CA);
  ll det_Mλ = det(BA, PA);
  β = static_cast<ld>(det_Mβ) / det_M;
  λ = static_cast<ld>(det_Mλ) / det_M;
  α = 1-(β + λ);


  // Now that we now the barycentric cooeficents we can apply them to the rotated grid since
  // the coordinate system holds under affine invariants
  // So P = αA + βB + λC (for x and y obviosuly, left is again a 2x1 vector)
  ld P_x = α*A.first + β*B.first + λ*C.first;
  ld P_y = α*A.second + β*B.second + λ*C.second;
  println("({},{})", P_x, P_y);
}

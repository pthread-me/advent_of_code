#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
namespace sr = std::ranges;
ull inf = numeric_limits<ull>::max();

// bfs :)


// classic bfs for unweighted undirected graphs. returns the distance for all u
// given a starting k
auto bfs(vector<vector<ull>>& adj, ull k) -> vector<ull>{
  vector<ull> vis(adj.size(), 0);
  vis[k] = 1;
  deque<ull> q{k};
  vector<ull> min_dist(adj.size(), inf);
  min_dist[k] = 0;
  while(!q.empty()){
      ull cur = q.front(); q.pop_front();
      for(auto v: adj[cur]){
        if(vis[v]) continue;
        q.push_back(v);
        min_dist[v] = min_dist[cur]+1;
        vis[v] = 1;
    }
  }
  return min_dist;
}


int main(){
  string line;

  // building the matrix, but terms arent sequential so we need a unordered_map
  vector<vector<ull>> adj{};
  unordered_map<ull, ull> in_to_prog{}, prog_to_in{};

  // input mapping since its not uniform
  auto input_comp = [&](ull x){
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
    ull k,v;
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


  // call bfs for every vertex k as a starting vertex, we then find the max min distance to every 
  // u, the central vertex will have the minimum of those. AKA min(max(min_distance from all sources))
  vector<ull> max_dist(adj.size());
  for(ull k=0; k<adj.size(); ++k){
    auto cur_dist = bfs(adj, k); 
    for(ull i=0; i<cur_dist.size(); ++i)
      max_dist[i] = max(max_dist[i], cur_dist[i]);
    
  }
  
  auto ans_pos = min_element(max_dist.begin(), max_dist.end());
  ll ans = sr::distance(max_dist.begin(), ans_pos);

  println("{}", prog_to_in[ans]);
}

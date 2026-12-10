#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
  vector<string> grid{};
  string line;

  while(cin >> line){
    grid.push_back(line);
  }

  ll ans{0};
  for(ll i{0}; i<grid.size(); ++i){
    for (ll j{0}; j<grid[0].size(); ++j){
      if(grid[i][j] != '#') continue;

      for(ll x{i+1}, y{j+1}; x<grid.size() && y<grid[0].size(); ++x, ++y){
        if(grid[x][y]=='#' && grid[i][y]=='#' && grid[x][j]=='#') ++ans;  
      }
    }
  }
  println("{}", ans);
}

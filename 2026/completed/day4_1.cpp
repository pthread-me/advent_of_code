#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;


ll sol(string const& line){
  for (ull k=1; k<=line.size(); ++k){
    vector<char> vals(line.size(), '?');      
    bool match = true;
    for(ull i=0; i<line.size(); ++i){
      if(line[i] == '?') continue; 
      if(vals[i%k] == '?') vals[i%k] = line[i];
      else if(vals[i%k] != line[i]){
        match = false;
        break;
      }
    }
    if(match) return k;
  }
  unreachable();
}

int main(){
  string line;
  ll ans{0};
  while(cin >> line){
    ans += sol(line);
  }

  println("{}", ans);
}

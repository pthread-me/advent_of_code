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
  vector<char> input{};
  input.reserve(64*64*64);
  string line;

  while(cin >> line){
    for(auto c : line) input.push_back(c);
  }

  println("{}", sol(string(input.begin(), input.end())));
}

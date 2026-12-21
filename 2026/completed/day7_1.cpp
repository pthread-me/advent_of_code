#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
namespace sr = std::ranges;
namespace srv = sr::views;


template<typename L, typename R> requires is_arithmetic_v<L> && is_arithmetic_v<R>
pair<L,R> operator+(pair<L,R> const &a, pair<L,R> const &b){
  return pair{a.first+b.first, a.second+b.second};
}
template<typename L, typename R> requires is_arithmetic_v<L> && is_arithmetic_v<R>
pair<L,R> operator-(pair<L,R> const &a, pair<L,R> const &b){
  return pair{a.first-b.first, a.second-b.second};
}

template<typename L, typename R> requires is_arithmetic_v<L> && is_arithmetic_v<R>
pair<L,R> operator|(pair<L,R> const &a, pair<L,R> const &b){
  return pair{midpoint(a.first, b.first), midpoint(a.second, b.second)};
}

struct Node{
  string id;
  function<void()> derive; 
};

int main(){
  map<string, pair<ll,ll>> terminals{};
  map<string, Node> nodes{};
  string line;

  auto process = [&terminals, &nodes](string s) -> void{
    auto stream = istringstream(s);
    string id, cur;
    stream >> id >> cur >> cur;
    if(cur == "at"){
      ll x, y;
      char delim;
      stream >> x >> delim >> y;
      terminals[id] = {x,y};
    }else if(cur == "between"){
      string a,b,delim;
      stream >> a >> delim >> b;
      nodes[id] = {
        id, 
        [id, a, b, 
          &terminals = const_cast<map<string, pair<ll,ll>>&>(terminals),
          &nodes = const_cast<map<string,Node>&>(nodes)
        ](){
          if(!terminals.contains(a))
            nodes[a].derive();
          if(!terminals.contains(b))
            nodes[b].derive();
          terminals[id] = terminals[a] | terminals[b];
      }};
    }else{
      string delim, a;
      stream >> delim >> a;
      ull delim_pos  = cur.find(',');
      pair<ll,ll> offset =pair{stoll(cur.substr(0, delim_pos)) ,stoll(cur.substr(delim_pos+1))};
            nodes[id] = {
        id,
        [id, offset, a, 
          &terminals = const_cast<map<string, pair<ll,ll>>&>(terminals),
          &nodes = const_cast<map<string,Node>&>(nodes)
        ](){
          if(!terminals.contains(a))
            nodes[a].derive();
          terminals[id] = offset + terminals[a]; 
        }
      };
    }
  };


  while(getline(cin, line)){
    process(line);  
  }

  nodes["SHOVEL"].derive();
  println("{}", terminals["SHOVEL"]);
}

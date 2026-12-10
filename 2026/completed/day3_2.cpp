#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;


using point = pair<ll,ll>;
point operator-(point A, point B){
  return {A.first - B.first, A.second - B.second};
}
point operator+(point A, point B){
  return {A.first + B.first, A.second + B.second};
}


// Given a square
// A-B
// | |
// C-D
//
// We start with the line A->B, rotating it clockwise gives A->C. Taking B->A and rotating
// it anti-clockwise gives B->D, if C and D exist then we have a square.
//
// Now consider a case where A-B is in 2 squares
// X-Y
// | |
// A-B
// | |
// C-D
//
// Here we switch the rotations for A->B and B->A to find X and Y. returning the number of squares we are a part of.
ll in_squares(set<point> const& pos, point A, point B){
  ll res{0};
  point AtoB = B-A;
  point BtoA = A-B;
  
  if(pos.contains(A+point{-AtoB.second, AtoB.first}) && pos.contains(B+point{BtoA.second, -BtoA.first})) 
    ++res;
  if(pos.contains(A+point{AtoB.second, -AtoB.first}) && pos.contains(B+point{-BtoA.second, BtoA.first})) 
    ++res;

  return res;
}

int main(){
  set<point> pos{};
  string line; 

  for(ull i{0}; cin >> line; ++i){
    for(ull j{0}; j<line.size(); ++j){
      if(line[j] == '#') pos.insert({{i,j}});
    } 
  }

  ll ans{0};
  for(auto p=pos.begin(); p!=pos.end(); p = next(p)){
    for(auto q = next(p); q!=pos.end(); q = next(q)){
      ans += in_squares(pos, *p, *q);
    }
  }

  // A - B
  // |   |
  // C - D
  // the loop doesnt repeat vertices, so in a square with ABCD it gets AB and AC (same distance)
  // then BD then DC, so a square is counted 4 times
  println("{}", ans/4);
}

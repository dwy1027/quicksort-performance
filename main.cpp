#include <algorithm>
#include <vector>
#include <random>
#include <chrono>
#include <iostream>
#include <cassert>
void quick(std::vector<int>&a,int l,int r){if(l>=r)return;int p=a[r],i=l;for(int j=l;j<r;j++)if(a[j]<p)std::swap(a[i++],a[j]);std::swap(a[i],a[r]);quick(a,l,i-1);quick(a,i+1,r);}
int main(){std::mt19937 rng(42);std::vector<int>a(100000);for(auto&x:a)x=rng()%100000;auto b=a;auto t=std::chrono::steady_clock::now();quick(a,0,int(a.size())-1);auto m=std::chrono::steady_clock::now();std::sort(b.begin(),b.end());auto e=std::chrono::steady_clock::now();assert(a==b);std::cout<<"quicksort ms: "<<std::chrono::duration<double,std::milli>(m-t).count()<<"\nstd::sort ms: "<<std::chrono::duration<double,std::milli>(e-m).count()<<'\n';}

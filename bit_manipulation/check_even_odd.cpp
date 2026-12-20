#include<bits/stdc++.h>
using namespace std;
class solution{
public:
   string check(int n){
    if(n & 1) return "no";
    return "yes";
   }
};
int main(){
    int n;
    cin>>n;
    solution sol;
    cout<<sol.check(n)<<endl;
    return 0;
}
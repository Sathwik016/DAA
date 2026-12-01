#include<iostream>
#include<vector>
#include<utility>
using namespace std;

int main(){
    int n;
    cout<<"enter the total items:";
    cin>>n;

    vector<pair<int, int>> items(n);
    for(int i=0;i<items.size();i++){
        cin>>items[i].first;
        cin>>items[i].second;
    }
    int w;
    cout<<"enter the knapsack capacity:";
    cin>>w;
     vector<vector<int>>dp(n + 1, vector<int>(w + 1, 0));
    for(int i=1;i<=n;i++){
        for(int j=1;j<=w;j++){
            if(items[i-1].first>j){
                dp[i][j] = dp[i-1][j];
            }
            else{
                dp[i][j] = max(dp[i-1][j], items[i-1].second+dp[i-1][j-items[i-1].first]);
            }
        }

    }
    cout<<"maximum value that can be obtained:"<<dp[n][w]<<endl;
}
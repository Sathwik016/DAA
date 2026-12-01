#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
struct Activity{
	int id;
	int start;
	int finish;
};
bool compare(const Activity& a, const Activity& b){
	return a.finish<b.finish;	
}
void activitySelection(vector<Activity>& act){
	if(act.empty()){
		cout<<"No activities to select."<<endl;
		return;
	}
	sort(act.begin(), act.end(),compare)	;
	int j = 0;
	cout<<"activity selected: "<<act[0].id<<endl;	
	for(size_t i = 1; i < act.size(); i++){
		if(act[i].start >= act[j].finish){
			cout<<"activity selected: "<<act[i].id<<endl;	
			j = i;
		}
	}	
}
int main(){
	vector<Activity> activites={
	{1,1,2},
	{2,3,4},
	{3,0,6},
	{4,5,7},
	{5,8,9},
	{6,5,9}
	};
	activitySelection(activites);
	return 0;
}
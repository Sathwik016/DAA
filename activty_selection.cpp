#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
struct Activity{
	int id;
	int start;
	int finish;
};
bool compare(Activity& a, Activity& b){
	return a.finish < b.finish;
}
void actSelect(vector<Activity> & act){
	sort(act.begin(), act.end(),compare);
	int j = 0;
	cout<<endl<<"Activity: "<<act[0].id;
	for(int i = 1; i<act.size();i++){
		if(act[i].start>= act[j].finish){
			cout<<endl<<"Activity: "<<act[i].id;
			j = i;
		}	
	}
}
int main(){
	vector<Activity> act = {
		{1,3,4},
		{2,0,3},
		{3,1,2},
		{4,5,7},
		{5,7,9}
	};
	actSelect(act);
	return 0;

}
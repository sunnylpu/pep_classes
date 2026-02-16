#include <iostream> 
#include <map>
using namespace std;

int twosum(int arr[],int n,int target){
    map<int,int>mpp;
    for(int i=0;i<n;i++){
        int a=arr[i];
        int required=target-a;
        if(mpp.find(required)!=mpp.end()){
            return {mpp[required],i};
        }
        mpp[a]=i;
    }
    return {};
}

int main(){
    int target;
    cin>>target;

    int arr[1000000];
    int n;
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    twosum(arr,n,target);
}
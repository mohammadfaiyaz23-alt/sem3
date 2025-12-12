#include<iostream>
using namespace std;
void insert(int arr[],int x){
    int y=x%5;
    arr[y]=x;
}
void show(int arr[],int a){
    cout<<arr[a]<<endl;
}
int main(){
    int arr[5];
    int x;
    insert(arr,10);
    insert(arr,23);
    show(arr,0);
    show(arr,2);
    show(arr,3);
    return 0;

}
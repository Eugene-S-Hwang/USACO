#include <iostream>
#include <vector>

using namespace std;

int n;
//Version 1: Naive
//Creating the union takes O(n)
/*
int root(vector<int> arr, int i){
    while(arr[i] != i){
        i = arr[i];
    }
    return i;
}

bool find(vector<int> arr, int a, int b){
    if(arr[a] == arr[b]){
        return 1;
    }
    return 0;
}

void dsunion(vector<int> arr, int n, int a, int b){
    int tmp = arr[a];
    for(int i = 0; i < n; i++){
        if(tmp == arr[i]){
            arr[i] = arr[b];
        }
    }
}
*/

//Version 2: Replacing root only
//Slow in finding the root
/*
int root(vector<int> arr, int i){
    while(arr[i] != i){
        i = arr[i];
    }
    return i;
}
bool find(vector<int> arr, int a, int b){
    if(root(arr, a) == root(arr, b)){
        return 1;
    }
    return 0;
}
void dsunion(vector<int> arr, int n, int a, int b){
    int roota = root(arr, a);
    int rootb = root(arr, b);
    arr[roota] = rootb;
}
*/

//Version 3: 
//Weighted union operation: connecting the root of subset with less elements to the root of subset with more elements --> makes it faster
vector<int> sz(n, 1);
/*
int root(vector<int> arr, int i){
    while(arr[i] != i){
        i = arr[i];
    }
    return i;
}
bool find(vector<int> arr, int a, int b){
    if(root(arr, a) == root(arr, b)){
        return 1;
    }
    return 0;
}
void dsunion(vector<int> arr, int n, int a, int b){
    int roota = root(arr, a);
    int rootb = root(arr, b);

    if(sz[roota] > sz[rootb]){
        arr[rootb] = arr[roota];
        sz[roota] += sz[rootb];
    }
    else{
        arr[roota] = arr[rootb];
        sz[rootb] += sz[roota]; 
    }
}
*/

//Version 4: Path compression
//Halve the path length by pointing to the grandparent instead of the direct parent
int root(vector<int> arr, int i){
    while(arr[i] != i){
        arr[i] = arr[arr[i]];
        i = arr[i];
    }
    return i;
}
bool find(vector<int> arr, int a, int b){
    if(root(arr, a) == root(arr, b)){
        return 1;
    }
    return 0;
}
void dsunion(vector<int> arr, int n, int a, int b){
    int roota = root(arr, a);
    int rootb = root(arr, b);

    if(sz[roota] > sz[rootb]){
        arr[rootb] = arr[roota];
        sz[roota] += sz[rootb];
    }
    else{
        arr[roota] = arr[rootb];
        sz[rootb] += sz[roota]; 
    }
}

int main(){
    vector<int> arr;
    for(int i = 0; i < n; i++){
        arr.push_back(i);
    }

    dsunion(arr, n, 2,1);
    dsunion(arr, n, 4,3);
    dsunion(arr, n, 8,4);
    dsunion(arr, n, 9,3);
    dsunion(arr, n, 6,5);
    for (auto x: arr) {
        cout << x << " ";
    }
    cout << endl;

    cout << find(arr, 0, 7) << endl;
    cout << find(arr, 8,9) << endl;
    dsunion(arr, n, 5,2);
    for (auto x: arr) {
        cout << x << " ";
    }
}
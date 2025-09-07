#include <iostream>
#include <vector>

using namespace std;

vector<int> lst {1, 2, 3, 4, 0, 6, 7, 8, 3};

int succ(int a){
    return lst[a];
}

int main(){
    int x = 0;
    int a = succ(x);
    int b = succ(succ(x));
    //Finding the cycle
    while(a != b){
        a = succ(a);
        b = succ(succ(b));
    }

    //Finding what the beginning of the cycle is
    a = x;
    while(a != b){
        a = succ(a);
        b = succ(b);
    }
    int first = a;
    cout << first << endl;

    //Finding the length of the cycle
    b = succ(a);
    int length = 1;
    while(a != b){
        b = succ(b);
        length++;
    }
    cout << length << endl;

    return 0;
}
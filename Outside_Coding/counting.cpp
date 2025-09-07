#include <iostream>

using namespace std;

int main(){
    int t;
    cin >> t;

    for(int _ = 0; _ < t; _++){
        int n;
        cin >> n;

        int result = 0;

        for(int i = 1; i * i <= n; i++){
            if(n % i == 0 && i * i != n){
                result+=2;
            }
            else if(n % i == 0 && i * i == n){
                result++;
            }
        }

        cout << result << endl;
    }
}
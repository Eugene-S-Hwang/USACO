#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef pair<int, int> pii;

int n;
vector<pii> pass;

int main(){
    // setIO("mooroute");
    cin >> n;
    pass.resize(n + 1);
    for(int i = 0; i < n; i++){
        int a;
        cin >> a;
        pass[i].first = a/2;
        pass[i + 1].second = a/2;
    }

    int indx = 0;
    int direction = 1;
    string result = "";
    while(!(indx == 0 && pass[indx].first == 0)){
        if(direction == 1){
            if(pass[indx].first > 0){
                pass[indx].first--;
                indx += direction;
                result += "R";
            }
            else{
                direction = -1;
            }
        }
        else{
            if(indx != 0 && pass[indx].second > 0 && !(pass[indx - 1].first == 0 && pass[indx].first > 0)){
                pass[indx].second--;
                indx += direction;
                result += "L";
            }
            else{
                direction = 1;
            }
        }
    }

    cout << result << endl;
}
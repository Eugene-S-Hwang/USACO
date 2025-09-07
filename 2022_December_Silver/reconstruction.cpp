// #include <iostream>
// #include <vector>
// #include <climits>

// using namespace std;

// void setIO(string s) {
// 	freopen((s + ".in").c_str(), "r", stdin);
// 	freopen((s + ".out").c_str(), "w", stdout);
// }

// int n;
// vector<int> nums;
// vector<vector<int>> difs;

// bool check(int i){
//     int mx = INT_MIN, mn = INT_MAX;
//     for(int j = i; j < n; j++){
//         mx = nums[j] > mx ? nums[j] : mx;
//         mn = nums[j] < mn ? nums[j] : mn;

//         if(mx - mn != difs[i][j - i]){
//             return 0;
//         }
//     }
//     return 1;
// }

// int main(){
//     // setIO("reconstruction");
//     cin >> n;
//     nums.resize(n, 0);

//     for(int i= 0; i < n; i++){
//         vector<int> line;
//         for(int j = i; j < n; j++){
//             int a;
//             cin >> a;
//             line.push_back(a);
//         }

//         difs.push_back(line);
//     }

//     int mn = 0;
//     for(int i = n - 2; i >= 0; i--){
//         nums[i] = nums[i + 1] + difs[i][1];
//         if(!check(i)){
//             nums[i] = nums[i + 1] - difs[i][1];
//         }

//         mn = nums[i] < mn ? nums[i] : mn;
//     }

//     int add = mn < 0 ? -mn : 0;
//     for(int i = 0; i < n; i++){
//         cout << nums[i] + add;
//         if(i != n - 1){
//             cout << " ";
//         }
//     }

//     return 0;
// }

#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
vector<vector<int>> qs;
vector<int> nums;

int main(){
    // setIO("reconstruction");
    cin >> n;
    qs.resize(n);
    nums.resize(n, 0);

    for(int i = 0; i < n; i++){
        for(int j = i; j < n; j++){
            int a;
            cin >> a;
            qs[i].push_back(a);
        }
    }

    
    for(int i = n - 2; i >= 0; i--){
        int mx = -1e9, mn = 1e9;

        nums[i] = nums[i + 1] + qs[i][1];
        for(int j = i; j < n; j++){
            mx = nums[j] > mx ? nums[j] : mx;
            mn = nums[j] < mn ? nums[j] : mn;

            if(mx - mn != qs[i][j - i]){
                nums[i] = nums[i + 1] - qs[i][1];
                break;
            }
        }   
    }

    for(int i = 0; i < n; i++){
        cout << nums[i];
        if(i != n - 1){
            cout << " ";
        }
    }
}
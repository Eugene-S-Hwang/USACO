#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>

using namespace std;
typedef pair<int, int> pii;
typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("napsort");
    int t;
    cin >> t;
    
    for(int _ = 0; _ < t; _++){
        ll n;
        cin >> n;

        vector<ll> nums;
        for(int i = 0; i < n; i++){
            ll a;
            cin >> a;
            nums.push_back(a);
        }
        sort(nums.begin(), nums.end());

        vector<ll> h, b;
        for(int i = 0; i < n; i++){
            if(nums[i] < ((n - h.size() - 1) * 2 - (b.size() - 1))/2 || (i != n - 1 && nums[i] == nums[i + 1])){
                h.push_back(nums[i]);
            }
            else{
                b.push_back(nums[i]);
            }
        }

        ll result = h.size() == 0 || b.size() * (b.size() + 1) / 2 > h[h.size() - 1] ? b.size() * (b.size() + 1) / 2  : h[h.size() - 1];
        cout << result << endl;
    }
}
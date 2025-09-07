#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("2");
    int t;
    cin >> t;
    while(t--){
        int n, m;
        cin >> n >> m;
        vector<ll> arr(n);
        for(int i = 0; i < n; i++){
            cin >> arr[i];
            arr[i] %= m;
        }
        sort(arr.begin(), arr.end());
        
        vector<ll> rem(2 * n), prefrem(2 * n + 1, 0);
        for(int i = 0; i < 2*n; i++){
            if(i < n){
                rem[i] = arr[i] % m;
                prefrem[i + 1] = prefrem[i] + rem[i];
            }
            else{
                rem[i] = rem[i - n] + m;
                prefrem[i + 1] = prefrem[i] + rem[i];
            }
        }

        ll result = (ll)n * m;
        for(int i = n - 1; i < 2 * n; i++){
            int l = i - n + 1, r = i;
            if(rem[r] - rem[l] > m){
                continue;
            }

            int mid = n/2 + l;
            ll left = rem[mid] * (mid - l + 1) - (prefrem[mid + 1] - prefrem[l]);
            ll right = (prefrem[r + 1] - prefrem[mid + 1]) - (r - mid) * rem[mid];
            ll tmpcost = left + right;
            result = min(tmpcost, result);

            if(n % 2 == 0){
                mid++;
                left = rem[mid] * (mid - l + 1) - (prefrem[mid + 1] - prefrem[l]);
                right = (prefrem[r + 1] - prefrem[mid + 1]) - (r - mid) * rem[mid];
                tmpcost = left + right;
                result = min(tmpcost, result);
            }
        }

        cout << result << '\n';
    }

}
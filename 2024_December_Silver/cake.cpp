#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
typedef pair<int, int> pii;
typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    ios_base::sync_with_stdio(false);
	cin.tie(0);
	// setIO("cake");

	int t;
	cin >> t;
	while(t--){
		int n;
		cin >> n;

		vector<int> c(n);
		vector<ll> ps(n + 1);
		ps[0] = 0;
		for(int i = 0; i < n; i++){
			cin >> c[i];
			ps[i + 1] = ps[i] + (ll)c[i];
		}
		
		int bl = n/2 - 1, br = n/2; 
		int el = 0, er = n;
		ll e = 0, b = 0;
		for(int i = 0; i < n/2 - 1; i++){
			ll lsum = ps[bl] - ps[el], rsum = ps[er] - ps[br + 1];
			if(lsum >= rsum){
				e += c[el];
				el++;
				br++;
			}
			else if(rsum > lsum){
				e += c[er - 1];
				er--;
				bl--;
			}
		}
		b = ps[n] - e;

		cout << b << " " << e << '\n';
		
	}
}


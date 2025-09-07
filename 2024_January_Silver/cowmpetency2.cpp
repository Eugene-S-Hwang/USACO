#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}



int main(){
    // setIO("cowmpetency");
    int t;
    cin >> t;

    for(int _ = 0; _ < t; _++){
        int n, q, c;
        cin >> n >> q >> c;
        vector<int> cows, assigned, indx;
        
        assigned.resize(n, 1);
        indx.resize(n, 0);
        for(int i = 0; i < n; i++){
            int a;
            cin >> a;
            if(a == 0){
                assigned[i] = 0;
                a = 1;
            }
            cows.push_back(a);
        }

        for(int i = 0; i < q; i++){
            int a, b;
            cin >> a >> b;
            a--;
            b--;
            indx[a] = b;
        }

        int curind = 0;
        int na = 0;
        while(curind < n){
            int i = curind;
            while(curind < indx[i]){
                if(indx[curind] != 0 && indx[curind] != indx[i]){
                    na = -1;
                    break;
                }
                indx[curind] = indx[i];
                curind++;
            }
            curind = curind > i + 1 ? curind : i + 1;

            if(na == -1){
                break;
            }
        }

        int mx_before = 0, mx_after = 0;
        int i = 0;
        while(i < n){
            mx_before = mx_before > cows[i] ? mx_before : cows[i];
            mx_after = mx_after > cows[i] ? mx_after : cows[i];
            if(indx[i] == 0){
                i++;
                continue;
            }

            for(int j = i; j < indx[i]; j++){
                mx_after = mx_after > cows[j] ? mx_after : cows[j];
            }

            if(mx_after > mx_before){
                na = -1;
                for(int j = i; j >= 0; j--){
                    if(indx[j] != 0 && indx[j] < indx[i]){
                        break;
                    }
                    if(!assigned[j]){
                        na = 0;
                        cows[j] = mx_after;
                        break;
                    }
                }
                if(na == -1){
                    break;
                }
                mx_before = mx_after;
            }

            if(!assigned[indx[i]]){
                cows[indx[i]] = mx_before + 1;
            }
            if(cows[indx[i]] <= mx_before){
                na = -1;
                break;
            }

            i = indx[i];
        }

        for(int i = 0; i < n; i++){
            if(cows[i] > c){
                na = -1;
                break;
            }
        }

        if(na == -1){
            cout << na << endl;
        }
        else{
            for(int i = 0; i < n; i++){
                cout << cows[i];
                if(i != n - 1){
                    cout << " ";
                }
            }
            cout << endl;
        }
    }   
}
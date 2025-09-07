#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
vector<int> cows;
vector<int> visited;
vector<vector<int>> connected;

void fill_radj(int x) {
	for (auto &child : connected[x]) {
		/*
		 * As all nodes in the cycle are processed in function floyd,
		 * the recursive call will only start at the nodes which
		 * combine the cycle with the acyclic part of the connected component
		 * where one of its outgoing arrows points to the node that is not
		 * processed yet.
		 */
		if (!visited[child]) {
			visited[child] = visited[x];
			fill_radj(child);
		}
	}
}


int succ(int c){
    return cows[c];
}

int main(){
    setIO("shuffle");
    cin >> n;
    visited.resize(n, 0);
    connected.resize(n);

    for(int i = 0; i < n; i++){
        int c;
        cin >> c;
        c--;
        cows.push_back(c);
    }

    for(int i = 0; i < n; i++){
        connected[cows[i]].push_back(i);
    }

    int result = 0;
    for(int i = 0; i < n; i++){
        if(!visited[i]){
            int a = succ(i);    
            int b = succ(succ(i));
            // int add = 1;
            while(a != b){
                // if((visited[a] != -1 && visited[a] != i) || (visited[b] != -1 && visited[b] != i)){
                //     add = 0;
                //     break;
                // }
                // visited[a] = i;
                // visited[b] = i;
                a = succ(a);
                b = succ(succ(b));
            }
            // if(add){
            // int a = i;
            int length = 0;
            visited[a] = 1;
            length++;
            fill_radj(a);
            a = succ(a);
            while(a != b){
                visited[a] = 1;
                length++;
                fill_radj(a);
                a = succ(a);
                // b = succ(b);
            }
            // b = succ(a);
            // int length = 1;
            // while(a != b){
            //     b = succ(b);
            //     length++;
            // }

            result += length;
            
        }
    }
    
    cout << result << endl;
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
typedef long long ll;
void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

struct post{
    ll x, y;
    int id;
    
    friend int operator-(post a, post b){
        return abs(b.x - a.x) + abs(b.y - a.y);
    }
    post(ll a, ll b, int i){
        x = a;
        y = b;
        id = i;
    }
};

bool sortbyx(const post &a, const post &b){
    if(a.x == b.x){
        return a.y < b.y;
    }
    return a.x < b.x;
}

bool sortbyy(const post &a, const post &b){
    if(a.y == b.y){
        return a.x < b.x;
    }
    return a.y < b.y;
}

int n, p;
vector<post> xs, ys, ps;
vector<vector<int>> adj;
vector<ll> dist, diff, id_pos;
ll total_dist = 0;

void build(){
    for(int i = 0; i < p - 1; i += 2){
        adj[xs[i].id].push_back(xs[i + 1].id);
        adj[xs[i + 1].id].push_back(xs[i].id);
    }
    for(int i = 0; i < p - 1; i += 2){
        adj[ys[i].id].push_back(ys[i + 1].id);
        adj[ys[i + 1].id].push_back(ys[i].id);
    }
}

void dfs(){
    int prev = 0, next = 0, distcount = 0;
    for(int i = 0; i < 2 * p; i++){
        id_pos[next] = i % p;
        distcount += ps[prev] - ps[next];
        prev = next;
        next = adj[next][i%2];
        dist[i] = distcount;
    }
    total_dist = dist[p];
}

int main(){
    setIO("posts");
    cin >> n >> p;

    adj.resize(p);
    dist.resize(2 * p, 0);
    diff.resize(2 * p, 0);
    id_pos.resize(p);
    for(int i = 0; i < p; i++){
        ll x, y;
        cin >> x >> y;
        post p(x, y, i);
        xs.push_back(p);
        ys.push_back(p);
        ps.push_back(p);
    }
    
    sort(xs.begin(), xs.end(), sortbyx);
    sort(ys.begin(), ys.end(), sortbyy);

    build();
    
    dfs();

    for(int i = 0; i < n; i++){
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        post startloc(x1, y1, i + p), endloc(x2, y2, i + p + 1);

        int startuid, startlid, enduid, endlid;

        vector<post>::iterator test1, test2;
        test1 = upper_bound(xs.begin(), xs.end(), startloc, sortbyx);
        test2 = lower_bound(xs.begin(), xs.end(), startloc, sortbyx);
        if(ps[xs[test2-xs.begin()].id] - startloc == 0){
            test1--;
        }
        else{
            test2--;
        }
        if(find(adj[xs[test1 - xs.begin()].id].begin(), adj[xs[test1 - xs.begin()].id].end(), xs[test2-xs.begin()].id) != adj[xs[test1 - xs.begin()].id].end() && xs[test1 - xs.begin()].x == xs[test2 - xs.begin()].x && xs[test1 - xs.begin()].x == x1){
            startuid = xs[test1 - xs.begin()].id;
            startlid = xs[test2 - xs.begin()].id;
        }
        else{
            startuid = ys[upper_bound(ys.begin(), ys.end(), startloc, sortbyy) - ys.begin()].id;
            startlid = ys[lower_bound(ys.begin(), ys.end(), startloc, sortbyy) - ys.begin()].id;
            if(ps[startlid] - startloc == 0){
                startuid = ys[upper_bound(ys.begin(), ys.end(), startloc, sortbyy) - ys.begin() - 1].id;
            }
            else{
                startlid = ys[lower_bound(ys.begin(), ys.end(), startloc, sortbyy) - ys.begin() - 1].id;
            }
        }

        test1 = upper_bound(xs.begin(), xs.end(), endloc, sortbyx);
        test2 = lower_bound(xs.begin(), xs.end(), endloc, sortbyx);
        if(ps[xs[test2-xs.begin()].id] - endloc == 0){
            test1--;
        }
        else{
            test2--;
        }
        if(find(adj[xs[test1 - xs.begin()].id].begin(), adj[xs[test1 - xs.begin()].id].end(), xs[test2-xs.begin()].id) != adj[xs[test1 - xs.begin()].id].end() && xs[test1 - xs.begin()].x == xs[test2 - xs.begin()].x && xs[test1 - xs.begin()].x == x2){
            enduid = xs[test1 - xs.begin()].id;
            endlid = xs[test2 - xs.begin()].id;
        }
        else{
            enduid = ys[upper_bound(ys.begin(), ys.end(), endloc, sortbyy) - ys.begin()].id;
            endlid = ys[lower_bound(ys.begin(), ys.end(), endloc, sortbyy) - ys.begin()].id;
            if(ps[endlid] - endloc == 0){
                enduid = ys[upper_bound(ys.begin(), ys.end(), endloc, sortbyy) - ys.begin() - 1].id;
            }
            else{
                endlid = ys[lower_bound(ys.begin(), ys.end(), endloc, sortbyy) - ys.begin() - 1].id;
            }
        }

        int startid, endid;
        int startdistindx;
        if(id_pos[startuid] == 0 && id_pos[startlid] == p - 1){
            startdistindx = 0;
            startid = startuid;
        }
        else if(id_pos[startlid] == 0 && id_pos[startuid]== p - 1){
            startdistindx = 0;
            startid = startlid;
        }
        else if(id_pos[startuid] < id_pos[startlid]){
            startdistindx = id_pos[startlid];
            startid = startlid;
        }
        else{
            startdistindx = id_pos[startuid];
            startid = startuid;
        }

        int enddistindx;
        if(id_pos[enduid] == 0 && id_pos[endlid] == p - 1){
            enddistindx = p - 1;
            endid = endlid;
        }
        else if(id_pos[endlid] == 0 && id_pos[enduid] == p - 1){
            enddistindx = p - 1;
            endid = enduid;
        }
        else if(id_pos[enduid] < id_pos[endlid]){
            enddistindx = id_pos[enduid];
            endid = enduid;
        }
        else{
            enddistindx = id_pos[endlid];
            endid = endlid;
        }
        ll dist1 = 0;
        // if(startdistindx != enddistindx){
        if(enddistindx >= startdistindx){
            
            dist1 += dist[enddistindx] - dist[startdistindx];
            dist1 += ps[startid] - startloc;
            dist1 += ps[endid] - endloc;

            if(2 * dist1 < total_dist){
                diff[startdistindx]++;
                diff[enddistindx + 1]--;
            }
            else{
                if(ps[endid] - endloc == 0){
                    diff[enddistindx]++;
                }
                else{
                    diff[enddistindx + 1]++;
                }
                if(ps[startid] - startloc == 0){
                    diff[startdistindx + p + 1]--;
                }
                else{
                    diff[startdistindx + p]--;
                }
            }
        }
        else{
            dist1 += dist[enddistindx + p] - dist[startdistindx];
            dist1 += ps[startid] - startloc;
            dist1 += ps[endid] - endloc;

            if(2 * dist1 < total_dist){
                diff[startdistindx]++;
                diff[enddistindx + p + 1]--;
            }
            else{
                if(ps[endid] - endloc == 0){
                    diff[enddistindx]++;
                }
                else{
                    diff[enddistindx + 1]++;
                }
                if(ps[startid] - startloc == 0){
                    diff[startdistindx + 1]--;
                }
                else{
                    diff[startdistindx]--;
                }
            }
        }
        // }
    }

    ll tmp = 0;
    for(int i= 0; i < 2 * p; i++){
        tmp += diff[i];
        diff[i] = tmp;
    }

    for(int i = 0; i < p; i++){
        cout << diff[id_pos[i]] + diff[id_pos[i] + p] << endl;
    }
    return 0;
}
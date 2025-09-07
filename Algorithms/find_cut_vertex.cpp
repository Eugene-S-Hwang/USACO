#include <iostream>
#include <vector>

using namespace std;    
vector<vector<int> > adj { {1},\
                            {0,2, 3},\
                            {1, 3, 5},\
                            {2,4, 5},\
                            {3},\
                            {2, 3, 6, 7},\
                            {2},\
                            {2}\
                            };


vector<int> discovered(8, -1);
vector<bool> isCutVertex(8, false);

int counter=0;

int findCutVertex(int here, bool isRoot) {
    // 반환값은 해당 서브트리에서 역방향 간선으로 갈 수 있는 정점중
    // 가장 일찍 발견된 정점의 발견 시점. 처음 호출 할때는 isRoot=true 로 호출한다.
    discovered[here] = counter++;

    int ret = discovered[here];
    // 루트인 경우 절단점 판정을 위해 자손 서브트리의 갯수를 센다
    int children = 0;
    for (int i=0; i<adj[here].size(); i++) {
        int there = adj[here][i];
        if (discovered[there] ==-1) {
            ++children;
            // 이 서브트리에서 갈 수 있는 가장 높은(작은 수) 정점의 번호
            int subtree = findCutVertex(there, false);
            // 그 노드가 자기 자신 이하에 있다면 현재 위치는 절단점이다.
            if (!isRoot && subtree >= discovered[here]) {
                isCutVertex[here] = true;
            }
            ret = min(ret, subtree);
        }
        else
            ret = min(ret, discovered[there]);
    }

    if (isRoot) {
        isCutVertex[here] = (children >= 2);
    }

    return ret;

 
}


int main() {

    findCutVertex(0, true);
   
    for (int i=0; i<isCutVertex.size(); i++) {
        if (isCutVertex[i]) {
            cout << i << " is a cut vertex" << endl;
        }
    }

   

    return 0;
}
#include <iostream>
#include <vector>
#include<cmath>
using namespace std;


static vector<long> tree;
long getSum(int s, int e) { //getting the sum of the leaves between s and e
    long partSum = 0;
    while (s <= e) {
        if (s % 2 == 1) { //check if it the starting node is the right child --> if it is, you have to add it because you will be adding the sum of the nodes next to it
            partSum = partSum + tree[s];
            s++;
        }
        if (e % 2 == 0) { //check if it the ending node is the left child
            partSum = partSum + tree[e];
            e--;
        }
        s = s / 2; //go to node above
        e = e / 2; //go to node above
    }
    return partSum;
}

void changeVal(int index, long val) {   //change the value of the leaf and the nodes above it
    long diff = val - tree[index];
    while (index > 0) {
        tree[index] = tree[index] + diff;
        index = index / 2;
    }
}

void setTree(int i) { //making the tree
    while (i != 1) {
        tree[i / 2] += tree[i]; //for finding the sum
        i--;
    }

}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N, M, K;
    cin >> N >> M >> K; // number of leaves, number of changes, number of queries

    int treeHeight = 0;
    int length = N;
    while (length != 0) {
        length /= 2;
        treeHeight++;
    }
    int treeSize = int(pow(2, treeHeight + 1)); //smallest 2^k that is > n
    int leftNodeStartIndex = treeSize / 2 - 1;
    tree.resize(treeSize + 1);

    // getting the values for the nodes of the leaves
    for (int i = leftNodeStartIndex + 1; i <= leftNodeStartIndex + N; i++) {
        cin >> tree[i];
    }
    setTree(treeSize - 1);

    for (int i = 0; i < M + K; i++) {
        long a, s, e;
        cin >> a >> s >> e;
        
        if (a == 1) {
            changeVal(leftNodeStartIndex + s, e);
        }

        else if (a == 2) {
            s = s + leftNodeStartIndex;
            e = e + leftNodeStartIndex;
            cout << getSum(s, e) << "\n";
        }
    }

    return 0;
}
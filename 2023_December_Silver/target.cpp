#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}
int t, c;
vector<int> ts;
vector<int> currenthit, whenhit; //currenhit: list of all the targets that are hit and at which command it is hit | whenhit: the same thing as currenthit but reverse order (which command, target hit)
string coms;
vector<unordered_set<int>> rightside, tobeadded; //rightisde: amount of targets that are hit on the right side of that moment

int main(){
    // setIO("target");
    cin >> t >> c;
    ts.resize(2 * c + 1, 0);
    currenthit.resize(2 * c + 1, -1);
    whenhit.resize(c, -1);
    rightside.resize(5);
    tobeadded.resize(5);

    for(int i = 0; i < t; i++){
        int tar;
        cin >> tar;
        ts[tar + c] = 1;
    }
    cin >> coms;

    int indx = c;
    int result = 0;
    int whenhitcount = 0, currenthitcount = 0;
    for(int i = 0; i < c; i++){
        char com = coms[i];
        if(com == 'L'){
            indx--;
        }
        if(com == 'R'){
            indx++;
        }
        if(com=='F'){
            if(ts[indx] && currenthit[indx] == -1){
                currenthit[indx] = i;
                whenhit[i] = indx;
                result++;
                whenhitcount++;
                currenthitcount++;
            }
        }
    }

    for(int i = c - 1; i >= 0; i--){
        if(whenhit[i] != -1){
            currenthit[whenhit[i]] = -1;
            whenhit[i] = -1;
            currenthitcount--;
            whenhitcount--;
            for(int j = 0; j < 5; j++){
                if(tobeadded[j].find(indx) != tobeadded[j].end()){
                    rightside[j].insert(indx);
                    tobeadded[j].erase(indx);
                }
            }
        }
        if(coms[i] == 'L'){
            indx++;
        }
        else if(coms[i] == 'R'){
            indx--;
        }

        if(coms[i] =='L'){
            //L --> F --> displaced by +1
            int addL = ts[indx] && currenthit[indx] == -1 && rightside[3].find(indx) == rightside[3].end() ? 1: 0; //add one if not hit before without displacement and with displacement up to this point
            result = whenhitcount + addL + rightside[3].size() > result ? whenhitcount + addL + rightside[3].size() : result;

            //L --> R --> displaced by +2
            result = whenhitcount + rightside[4].size() > result ? whenhitcount + rightside[4].size() : result;
        }
        else if(coms[i] == 'R'){
            //R --> F --> displaced by -1
            int addR = ts[indx] && currenthit[indx] == -1 && rightside[1].find(indx) == rightside[1].end() ? 1 : 0;
            result = whenhitcount + addR + rightside[1].size() > result ? whenhitcount + addR + rightside[1].size() : result;

            //R --> L --> displaced by -2
            result = whenhitcount + rightside[0].size() > result ? whenhitcount + rightside[0].size() : result;
        }
        else if(coms[i] == 'F'){
            //F --> L --> displaced by -1
            result = whenhitcount + rightside[1].size() > result ? whenhitcount + rightside[1].size() : result;

            //F --> R --> displaced by +1
            result = whenhitcount + rightside[3].size() > result ? whenhitcount + rightside[3].size() : result;
        }

        if(coms[i] == 'F'){
            for(int j = indx -2; j <= indx + 2; j++){
                if(j < 0 || j >= ts.size()){
                    continue;
                }
                if(ts[j]){
                    if(currenthit[j] != -1){
                        tobeadded[j - indx + 2].insert(j); //to be added to the nondisplaced list since it hasnt be visited yet
                    }
                    else{
                        rightside[j - indx + 2].insert(j);
                    }
                }
            }
        }
    }

    // indx = c - 2;
    // tmp = 0;
    // for(int i = 0; i < c; i++){
    //     char com = coms[i];
    //     if(com == 'L'){
    //         indx--;
    //     }
    //     if(com == 'R'){
    //         indx++;
    //     }
    //     if(com == 'F'){
    //         if(!(i > 0 && coms[i - 1] == 'F') && indx >= 0 && ts[indx]){
    //             tmp++;
    //         }
    //     }
    //     disneg2[i] = tmp;
    // }

    // indx = c + 2;
    // tmp = 0;
    // for(int i = 0; i < c; i++){
    //     char com = coms[i];
    //     if(com == 'L'){
    //         indx--;
    //     }
    //     if(com == 'R'){
    //         indx++;
    //     }
    //     if(com == 'F'){
    //         if(!(i > 0 && coms[i - 1] == 'F') && indx < 2 * c + 1 && ts[indx]){
    //             tmp++;
    //         }
    //     }
    //     dis2[i] = tmp;
    // }

    // indx = c - 1;
    // tmp = 0;
    // for(int i = 0; i < c; i++){
    //     char com = coms[i];
    //     if(com == 'L'){
    //         indx--;
    //     }
    //     if(com == 'R'){
    //         indx++;
    //     }
    //     if(com == 'F'){
    //         if(!(i > 0 && coms[i - 1] == 'F') && indx < 2 * c + 1 && ts[indx]){
    //             tmp++;
    //         }
    //     }
    //     disneg1[i] = tmp;
    // }

    // indx = c + 1;
    // tmp = 0;
    // for(int i = 0; i < c; i++){
    //     char com = coms[i];
    //     if(com == 'L'){
    //         indx--;
    //     }
    //     if(com == 'R'){
    //         indx++;
    //     }
    //     if(com == 'F'){
    //         if(!(i > 0 && coms[i - 1] == 'F') && indx < 2 * c + 1 &&ts[indx]){
    //             tmp++;
    //         }
    //     }
    //     dis1[i] = tmp;
    // }

    // int result = og[c - 1];
    // indx = c;
    // for(int i = 0; i < c; i++){
    //     int tmp = 0;
    //     if(coms[i] == 'L'){
    //         int prev = 0;
    //         if(i != 0){
    //             prev = og[i - 1];
    //         }
    //         int tmp1 = prev + ts[indx] + dis1[c - 1] - dis1[i];
    //         int tmp2 = prev + dis2[c - 1] - dis2[i];
    //         if(i != 0 && coms[i - 1] == 'F'){
    //             tmp1--;
    //         }
    //         if(i < c && coms[i + 1] == 'F'){
    //             tmp1--;
    //         }
    //         tmp = tmp1 > tmp2 ? tmp1 : tmp2;
    //         indx--;
    //     }
    //     if(coms[i] == 'F'){
    //         int prev = 0;
    //         if(i != 0){
    //             prev = og[i - 1];
    //         }
    //         int tmp1 = prev + dis1[c - 1] - disneg1[i];
    //         int tmp2 = prev + disneg1[c - 1] - dis1[i];
    //         if(i < c && coms[i + 1] == 'F' && indx > 0&& ts[indx - 1]){
    //             tmp1++;
    //         }
    //         if(i < c && coms[i + 1] == 'F' && indx < 2 * c && ts[indx + 1]){
    //             tmp2++;
    //         }
    //         tmp = tmp1 > tmp2 ? tmp1 : tmp2;
    //     }
    //     if(coms[i] == 'R'){
    //         int prev = 0;
    //         if(i != 0){
    //             prev = og[i - 1];
    //         }
    //         int tmp1 = prev + ts[indx] + disneg1[c - 1] - disneg1[i];
    //         int tmp2 = prev + disneg2[c - 1] - disneg2[i];
    //         if(i != 0 && coms[i - 1] == 'F'){
    //             tmp1--;
    //         }
    //         if(i < c && coms[i + 1] == 'F'){
    //             tmp1--;
    //         }
    //         tmp = tmp1 > tmp2 ? tmp1 : tmp2;
    //         indx++;
    //     }
    //     result = tmp > result ? tmp : result;
    // }



    cout << result << endl;
}
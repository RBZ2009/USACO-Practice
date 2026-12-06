#include <iostream>
#include <vector>
using namespace std;
vector<vector<int>> tasks(5,vector<int> {});
vector<int> s(5,0);
int minsubtime;
int subject;
int myindex;//科目内部的作业序号
int subtime;
int lefttime;
int righttime;
int ans;

void dfs(int choose) {
    if (max(lefttime,righttime) >= minsubtime) {
        return;
    }
    myindex += 1;
    if (choose == 1) {
        lefttime += tasks[subject][myindex];
    } else {
        righttime += tasks[subject][myindex];
    }
    if(myindex == s[subject]) {
        minsubtime = min(minsubtime,max(lefttime,righttime));
        if (choose == 1) {
            lefttime -= tasks[subject][myindex];
        } else {
            righttime -= tasks[subject][myindex];
        }
        myindex -= 1;
        return;
    }

    dfs(1);
    dfs(2);

    if (choose == 1) {
        lefttime -= tasks[subject][myindex];
    } else {
        righttime -= tasks[subject][myindex];
    }
    myindex -= 1;
}
int main() {
    for (int i = 1; i <= 4; i++) {
        cin >> s[i];
        tasks[i].assign(s[i]+1,0);
    }
    for (int i = 1; i <= 4; i++) {
        for (int j = 1; j <= s[i]; j++) {
                cin >> tasks[i][j];
            }
    }
    for (subject = 1; subject <= 4; subject++) {
        myindex = 0;
        minsubtime = 1000000;
        lefttime = 0;
        righttime = 0;
        dfs(1);
        dfs(2);
        ans += minsubtime;
    }
    cout << ans;
    return 0;
}
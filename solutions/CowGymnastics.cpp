// Source: https://usaco.guide/general/io

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

int main() {
	ifstream fin("gymnastics.in",ios::in);
    ofstream fout("gymnastics.out",ios::out);
    int K, N, cow, ans, bigger_cow, smaller_cow;
    bool skip;
    fin >> K >> N;
    vector<vector<int>>places(K + 1,vector<int>(N + 1,0));
    //填一下名词表格，places[i][j]指的是在第i次训练中，编号为j的牛获得名次
    for (int i = 1; i <= K; i++) {
        for (int j = 1; j <= N; j++) {
            fin >> cow;
            places[i][cow] = j;
        };
    };
    //枚举所有的可能组合并判断是否是“一致”的
    ans = 0;
    for (int cow1 = 1; cow1 < N; cow1++) {
        for (int cow2 = cow1 + 1; cow2 <= N; cow2++) {
            //按照第一轮比赛来决定这对牛的大小关系
            if (places[1][cow1] > places[1][cow2]) {
                bigger_cow = cow1;
                smaller_cow = cow2;
            } else {
                bigger_cow = cow2;
                smaller_cow = cow1;
            };
            //开始检查
            skip = false;
            for (int i = 2; i <= K; i++) {
                if (places[i][bigger_cow] < places[i][smaller_cow]) {
                    skip = true;
                    break;
                }
            };
            if(! skip) {
                ans += 1;
            };
        };
    };
    //结算
    fout << ans;
};
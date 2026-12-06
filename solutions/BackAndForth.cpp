/*
dfs搜索每一天（一共四天）的可能的奶桶
不存在奶罐空的情况，因为各1000单位，最多运送情况是200加仑
运送动作可以理解为奶移动+桶移动
*/
#include <iostream>
#include <vector>
#include <set>
using namespace std;
int day; //第几天，周一为1，但是周一不运奶
set<int> possible; //记录可能的最后奶量情况
vector<vector<int>> buckets(2,vector<int> (10,0));//两个奶棚的桶，buckets[0]是第一个奶棚的桶，buckets[1]是第二个奶棚的桶
vector<int> jars(2,1000); //两个奶罐
//dfs搜索每一天可能选择的桶，dir=0表示从1到2，dir=1表示从2到1
void dfs(int bucket_index) {
    day += 1;
    int init = day % 2;
    int dest = (day+1) % 2;
    int volume = buckets[init][bucket_index];
    //运奶
    jars[init] -= volume;
    jars[dest] += volume;
    //移动桶
    buckets[init].erase(buckets[init].begin() + bucket_index);
    buckets[dest].push_back(volume);
    //如果到了周五就结算、回溯并返回
    if (day == 5) {
        //结算
        possible.insert(jars[0]);
        //回溯
        buckets[dest].pop_back();
        buckets[init].insert(buckets[init].begin() + bucket_index,volume);
        jars[dest] -= volume;
        jars[init] += volume;
        day -= 1;
        return;
    }

    //搜索下面的桶
    for (int next_bucket_index = 0;  next_bucket_index < buckets[dest].size(); next_bucket_index++) {
        dfs(next_bucket_index);
    }

    //回溯
    buckets[dest].pop_back();
    buckets[init].insert(buckets[init].begin() + bucket_index,volume);
    jars[dest] -= volume;
    jars[init] += volume;
    day -= 1;
    return;
}

int main () {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 10; j++) {
            cin >> buckets[i][j];
        }
    }
    possible.clear();
    day = 1;
    for (int start_bucket_index = 0; start_bucket_index < 10;  start_bucket_index++) {
        dfs(start_bucket_index);
    }
    cout << possible.size();
    return 0;
}
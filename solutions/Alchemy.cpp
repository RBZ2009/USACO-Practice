/*
输入格式：
1.金属种类数量
2.各金属初始量
3.合成配方数量
4-4+N：
每一行： 目标金属 配方金属数量 配方金属列表
最后要尽可能多的合成最重金属（N号金属）
二分答案
*/
#include <iostream>
#include <vector>
using namespace std;
int N; // 金属种类数量
int K; // 配方数量
vector<int> a;
vector<vector<int>> formula;
vector<int> ta; //用于操作的临时数组，每一轮二分用a重置
//递归补足需要的材料，返回能否补足，过程中直接扣减
bool get_material(int my_index, int quantity) {
    //优先直接获取，没有了就去按配方配
    if (ta[my_index] >= quantity) {
        //存量足够，直接扣减
        ta[my_index] -= quantity;
        return true;
    } else {
        //存量不足，先用存量
        quantity -= ta[my_index];
        ta[my_index] = 0;
    }
    //不足的情况就找配方并递归
    vector<int> this_formula = formula[my_index];
    //如果没有配方则直接返回false
    if (this_formula.size() == 0) {
        return false;
    }
    for (int required : this_formula) {
        if (! get_material(required, quantity)) {
            return false;
        }
    }
    return true;
}
int main() {
    cin >> N;
    a.assign(N+1, 0);
    ta.assign(N+1, 0);
    for (int n = 1; n <= N; n++) {
        cin >> a[n];
    }
    cin >> K;
    formula.assign(N+1,vector<int> {});
    
    for (int k = 1; k <= K; k++) {
        int target;
        cin >> target;
        int M;
        cin >> M; 
        for (int m = 0; m < M; m++) {
            int element;
            cin >> element;
            formula[target].push_back(element);
        }
    }
    ta = a;
    //二分答案
    int left = 0;
    int right = 100000000;
    int mid;
    while (right != left + 1) {
        //重置原列表
        ta = a;
        mid = (left + right) / 2;
        if (get_material(N,mid)) {
            //可行情况
            left = mid;
        } else {
            //不可行情况
            right = mid;
        }
    }
    cout << left;
}
/*
从下到上考虑每一个横向牛，尝试寻找停下他的纵向牛，该纵向牛需要满足以下几个条件：
1.纵向牛没有在到这行之前被停下
2.横向牛x < 纵向牛x and 横向牛y > 纵向牛y （确保有交点）
3.横向牛y - 纵向牛y < 纵向牛x - 横向牛x（纵向牛先到达两线交点）
考虑两牛关系的四种情况：
1.无交点：不管，横向牛继续寻找纵向牛
2.横向牛被纵向牛停下：结算横向牛，不管纵向牛，继续下一个横向牛
3.纵向牛被横向牛停下：结算纵向牛，横向牛继续寻找纵向牛
4.两牛刚好同时到达交点：不管纵向牛，横向牛继续寻找纵向牛
对于结算，从牛集合里面移除牛（这样就不用再判定是否提前停下），因为是从下到上考虑横向牛，所以一个横向牛可见的所有纵向牛一定没有被停下过（被停下过的已经移除了）
结算的时候把牛的结算结果送到结算列表中
什么时候判定INF:
横向牛对比了最后一个纵向牛仍然没有停下
纵向牛在考虑完所有横向牛以后仍然没有被移出列表
程序架构：
定义牛结构体
创建两个列表来记录横向和纵向牛，横向牛列表按照y从小到大排列，纵向牛按x从小到大排列
从横向牛列表里面依次取出牛，依次和当前纵向牛做停止判定
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
struct cow {
    int cindex;
    long long x;
    long long y;
    long long grass;
};
vector<cow> hcows = {};//横向牛列表
vector<cow> vcows = {};//纵向牛列表
vector<long long> grasses; //grasses[i]表示编号i的牛的结算数据，-1表示无限
int main() {
    int N;
    cin >> N;
    grasses.assign(N+1,0);
    for (int n = 1; n <= N; n++) {
        char cclass;
        int x,y;
        cin >> cclass >> x >> y;
        if (cclass == 'E') {
            hcows.push_back(cow {n,x,y,0});
        } else {
            vcows.push_back(cow {n,x,y,0});
        }
    }
    //分别给两个列表排序
    sort(hcows.begin(), hcows.end(), [](cow c1, cow c2){return c1.y < c2.y;});
    sort(vcows.begin(), vcows.end(), [](cow c1, cow c2){return c1.x < c2.x;});
    //从下到上对于每一个横向牛，考虑停止他的纵向牛
    for (cow this_hcow : hcows) {
        bool stoped = false;
        vector<int> delete_indexs = {};
        for (cow this_vcow : vcows) {
            //判断两牛轨迹是否有交点
            if (this_hcow.x < this_vcow.x && this_hcow.y > this_vcow.y) {
                //判断属于哪种碰撞情况
                if (this_hcow.y - this_vcow.y < this_vcow.x - this_hcow.x) {
                    //当前横向牛被截断，结算横向牛
                    grasses[this_hcow.cindex] = this_vcow.x - this_hcow.x;
                    stoped = true;
                    break;
                } else {
                    if (this_hcow.y - this_vcow.y > this_vcow.x - this_hcow.x) {
                        //当前纵向牛被横向牛截断，结算纵向牛并移出列表
                        grasses[this_vcow.cindex] = this_hcow.y - this_vcow.y;
                        //移出列表，为了避免在循环中改变被迭代数组长度，出循环后再执行移除操作，先记录要移除的cindex
                        delete_indexs.push_back(this_vcow.cindex);
                    }
                }
                //同时过交点则不管
            }
        }
        //统一移除一波vcow
        for (int dcindex : delete_indexs) {
            vcows.erase(remove_if(vcows.begin(),vcows.end(),[dcindex](cow the_cow){return the_cow.cindex == dcindex;}),vcows.end());
        }
        //如果不是提前截止，那就可以无限吃草
        if (! stoped) {grasses[this_hcow.cindex] = -1;}
    }
    //对于剩下的纵向牛，全部为无限吃草
    for (cow this_vcow : vcows) {
        grasses[this_vcow.cindex] = -1;
    }
    //按顺序输出答案
    for (int i = 1; i <= N; i++) {
        if (grasses[i] == -1) {
            cout << "Infinity";
        } else {
            cout << grasses[i];
        }
        cout << '\n';
    }
}

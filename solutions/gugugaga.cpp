#include <iostream>
#include <vector>
#include <set>
using namespace std;
struct Node {
    int id;
    int pid;
    long long quantity;
    Node(int this_id, int this_pid, long long this_q) {
        id = this_id;
        pid = this_pid;
        quantity = this_q;
    }
};

vector<Node> tree;
set<long long> my_set;
//反向标记
void mk(int end_id, int this_id, long long k) {
    tree[this_id].quantity = tree[this_id].quantity*k;
    if (this_id == end_id) {
        return;
    } else {
        mk(end_id, tree[this_id].pid, k);
    }
}

void cs(int x) {
    my_set.insert(tree[x].quantity);
    if (x == 1) {
        return;
    }
    cs(tree[x].pid);
}
long long sd(int x) {
    long long num;
    my_set.clear();
    cs(x);
    num = 0;
    while (true) {
        if (my_set.find(num) == my_set.end()) {
            return num;
        }
        num++;
    }

}
int main() {
    int n,q;
    tree.push_back(Node(0,-1,0));
    cin >> n >> q;
    //创建节点，并附初始数量
    for (int i = 1; i <= n; i++) {
        long long num;
        cin >> num;
        tree.push_back(Node(i,-1,num));
    }
    //创建树形结构，给节点标记前驱和后驱
    for (int i = 0; i < n-1; i++) {
        int x,y;
        cin >> x >> y;
        tree[y].pid = x;
    }
    vector<long long> answers = {};
    for (int command = 0; command < q; command++) {
        int selection;
        cin >> selection;
        if (selection == 1) {
            int x,y;
            long long k;
            cin >> x >> y >> k;
            mk(x,y,k);
        } else {
            int x;
            cin >> x;
            answers.push_back(sd(x));
        }
    }
    for (int i = 0; i < answers.size(); i++) {
        cout << answers[i] << '\n';
    }
    return 0;
}

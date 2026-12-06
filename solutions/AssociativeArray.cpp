#include <iostream>
#include <vector>
#include <cmath>
#include <map>
using namespace std;
int main() {
    long long instruction,Q, k, v;
    map<long long, long long> a;
    vector<long long> answers;
    answers = {};
    cin >> Q;
    for (int i = 0; i < Q; i++) {
        cin >> instruction;
        if (instruction == 0) {
            cin >> k >> v;
            a[k] = v;
        } else {
            cin >> k;
            answers.push_back(a[k]);
        };
    };
    for (int i = 0; i < answers.size(); i++) {
        cout << answers[i] << '\n';
    };
    return 0;
};
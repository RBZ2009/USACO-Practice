#include <iostream>
#include <vector>
using namespace std;
int main() {
    int i = 0;
    int j = 0;
    int count = 0;
    vector<int> m = {0,0,0};
    vector<int> c = {0,0,0};
    for (i = 0; i < 3; i++) {
        cin >> c[i] >> m[i];
    };
    for (count = 1; count <= 100; count++) {
        i = (count-1) % 3;
        j = (i + 1) % 3;
        m[j] += m[i];
        if (m[j] > c[j]){
            m[i] = m[j] - c[j];
            m[j] = c[j];
        } else {
            m[i] = 0;
        };
    };
    for (i = 0; i < 3; i++) {
        cout << m[i] << '\n';
    };
    return 0;
};

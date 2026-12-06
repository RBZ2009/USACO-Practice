#include <iostream>
#include <vector>
using namespace std;
int main() {
    int n,m,i,j;
    vector<long long> cows;
    vector<long long> canes;
    long long lbound;
    long long ubound;
    long long eaten;
    cin >> n >> m;
    for (i = 0; i < n; i++) {
        cows.push_back(0);
        cin >> cows[i];
    };
    for (i = 0; i < m; i++) {
        canes.push_back(0);
        cin >> canes[i];
    };
    for (i = 0; i < m; i++) {
        lbound = 0;
        ubound = canes[i] - 1;
        for (j = 0; j < n; j++) {
            if (cows[j] > lbound) {
                if (cows[j] <= ubound) {
                    eaten = cows[j] - lbound;
                    cows[j] += eaten;
                    lbound += eaten;
                } else {
                    eaten = ubound - lbound + 1;
                    cows[j] += eaten;
                    break;
                };
            };
        };
    };
    for (i = 0; i < n; i++) {
        cout << cows[i] << '\n';
    };
    return 0;
};

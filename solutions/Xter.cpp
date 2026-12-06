#include <iostream>
#include <vector>
#include <set>
using namespace std;
int main() {
    long long T, n;
    vector<bool> answers;
    cin >> T;
    for (int t = 0; t < T; t++) {
        cin >> n;
        vector<long long> A(n,0);
        vector<long long> B(n,0);
        set<long long> g1, g2, g3, g4;
        long long odd_count;
        for (int i = 0; i < n; i++) {
            cin >> A[i];
        }
        for (int i = 0; i < n; i++) {
            cin >> B[i];
        }
        odd_count = 0;
        for (long long num : A) {
            if (num % 2 == 1) {
                odd_count++;
            } else {
                if (odd_count % 2 == 0) {
                    g1.insert(num);
                } else {
                    g2.insert(num);
                }
            }
        }
        odd_count = 0;
        for (long long num : B) {
            if (num % 2 == 1) {
                odd_count++;
            } else {
                if (odd_count % 2 == 0) {
                    g3.insert(num);
                } else {
                    g4.insert(num);
                }
            }
        }
        if (g1 == g3 && g2 == g4) {
            answers.push_back(true);
        } else {
            answers.push_back(false);
        }
    }
    for (int t = 0; t < T; t++) {
        if(answers[t]) {
            cout << "Yes" << '\n';
        } else {
            cout << "No" << '\n';
        }
    }

    return 0;
}
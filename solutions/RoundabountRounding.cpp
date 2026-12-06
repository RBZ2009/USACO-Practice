#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;
int main() {
    long long T, N, i, j, t, P, min, max , ans;
    string temp;
    vector<long long> result_under_given_P;
    vector<long long> answers;
    temp = "";
    result_under_given_P = {0,0};
    for (i = 0; i < 10; i++) {
        temp = temp + '5';
        result_under_given_P.push_back(stoll(temp));
    };
    cin >> T;
    for (t = 0; t < T; t++) {
        ans = 0;
        cin >> N;
        i = 0;
        while (true) {
            if (pow(10,i) > N) {
                P = i;
                break;
            };
            i += 1;
        };
        for (i = 0; i < P; i++) {
            ans += result_under_given_P[i];
        };
        temp = "";
        for (i = 0; i < P - 1; i++) {
            temp = temp + "4";
        };
        temp = temp + "5";
        min = stoll(temp);
        temp = "4";
        for (i = 0; i < P - 1; i++) {
            temp = temp + "9";
        };
        max = stoll(temp);
        if (N > max) {
            ans += max - min + 1;
        } else {
            if (N >= min) {
                ans += N - min + 1;
            };
        };
        answers.push_back(ans);
    };
    for (t = 0; t < T; t++) {
        cout << answers[t] << '\n';
    };
    return 0;
};
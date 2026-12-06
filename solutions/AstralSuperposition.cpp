#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main() {
    int T, t, N, i, j, A, B, ans;
    string this_line;
    char this_char;
    bool impossible;

    vector<int> answers;
    answers = {};
    cin >> T;
    for (t=0; t < T; t++) {
        impossible = false;
        ans = 0;
        cin >> N >> A >> B;
        vector<vector<int>> p1(N, vector<int>(N,0));
        vector<vector<int>> combined(N, vector<int>(N,0));

        for (i = 0; i < N; i++) {
            cin >> this_line;
            for (j=0; j < N; j++) {
                this_char = this_line[j];
                if (this_char == 'B') {
                    combined[i][j] = 2;
                } else {
                    if (this_char == 'G' ) {
                        combined[i][j] = 1;
                    } else {
                        combined[i][j] = 0;
                    };
                };
            };
        };
        if (A == 0 && B == 0) {
            for (i = 0; i < N; i++) {
                for (j = 0; j < N; j++) {
                    if (combined[i][j] != 0) {
                        p1[i][j] = 1;
                        ans += 1;
                    };
                };
            };
            answers.push_back(ans);
            continue;
        };
        //先处理黑色
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                if (combined[i][j] == 2) {
                    p1[i][j] = 1;
                    if(i - B < 0 || j - A < 0 || combined[i - B][j - A] == 0) {
                        impossible = true;
                        break;
                    } else {
                        p1[i - B][j - A] = 1;
                    };
                };
            };
            if (impossible) {
                break;
            };
        };
        //处理灰色
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                if (combined[i][j] == 1) {
                    if (p1[i][j] == 0) {
                        if (i - B < 0 || j - A < 0) {
                            p1[i][j] = 1;
                        }else {
                            if (p1[i - B][j - A] == 1){
                                p1[i][j] = 0;
                            } else {
                                if (p1[i - B][j - A] == 0) {
                                    p1[i][j] = 1;
                                };
                            };
                        };
                    };
                };
            };
        };

        if (impossible) {
            ans = -1;
            answers.push_back(ans);
            continue;
        };

        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                ans += p1[i][j];
            };
        };
        answers.push_back(ans);
    };
    for (t = 0; t < T;t++) {
        cout << answers[t] << '\n';
    };
    return 0;
};
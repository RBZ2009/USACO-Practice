#include <iostream>
#include <vector>
using namespace std;
int main() {
    int start_position, stone_position, n, i, highest_score, score;
    vector<int> a;
    vector<int> b;
    vector<int> guess;
    highest_score = 0;
    cin >> n;
    for (i = 0; i < n; i++) {
        a.push_back(0);
        b.push_back(0);
        guess.push_back(0);
        cin >> a[i] >> b[i] >> guess[i];
    };
    for (start_position = 1;start_position <= 3; start_position++) {
        score = 0;
        stone_position = start_position;
        for (i = 0; i < n; i++) {
            if (a[i] == stone_position) {
                stone_position = b[i];
            }else {
                if (b[i] == stone_position) {
                    stone_position = a[i];
                };
            };
            if (guess[i] == stone_position) {
                score += 1;
            };
        };
        if (score > highest_score) {
            highest_score = score;
        };
    };
    cout << highest_score;
    return 0;
};
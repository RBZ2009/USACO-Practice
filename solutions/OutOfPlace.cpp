#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    int N = 0;
    cin >> N;
    vector<int> heights(N+1,0);
    for (int n = 1; n <= N ;n++) {
        cin >> heights[n];
    }
    vector<int> new_heights = heights;
    sort(new_heights.begin(),new_heights.end());
    int count = 0;
    for (int n = 1; n <= N; n++) {
        if (heights[n] != new_heights[n]) {count++;}
    }
    cout << max(count-1,0);
}


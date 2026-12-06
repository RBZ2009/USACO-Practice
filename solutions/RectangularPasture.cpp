#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
struct Point {
    long long x;
    long long y;
    Point(long long this_x, long long this_y) {
        x = this_x;
        y = this_y;
    }
};

int main() {
    long long N,ans;
    ans = 0;
    cin >> N;
    vector<Point> p;
    vector<long long> xs,ys;
    for (int i = 0; i < N; i++) {
        long long x,y;
        cin >> x >> y;
        p.push_back(Point(x,y));
        xs.push_back(x);
        ys.push_back(y);
    }
    sort(xs.begin(),xs.end());
    sort(ys.begin(),ys.end());
    for (auto& a : p) {
        a.x = lower_bound(xs.begin(),xs.end(),a.x) - xs.begin() + 1;
        a.y = lower_bound(ys.begin(),ys.end(),a.y) - ys.begin() + 1;
    }
    vector<vector<int>> grid(N+1,vector<int>(N+1,0));
    vector<vector<int>> presum(N+1, vector<int>(N+1,0));
    for (auto& a : p) {
        grid[a.x][a.y] = 1;
    }
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            presum[i][j] = presum[i-1][j] + presum[i][j-1] - presum[i-1][j-1] + grid[i][j];
        }
    }
    for (auto& a : p) {
        for (auto& b : p) {
            long long x1,x2,y1,y2,left_count,right_count;
            if (a.x > b.x) {
                continue;
            }
            x1 = min(a.x,b.x);
            x2 = max(a.x,b.x);
            y1 = min(a.y,b.y);
            y2 = max(a.y,b.y);
            left_count = presum[x1-1][y2] - presum[x1-1][y1-1];
            right_count = presum[N][y2] - presum[x2][y2] - presum[N][y1-1] + presum[x2][y1-1];
            ans += (left_count + 1) * (right_count + 1);
        }
    }
    ans += 1;
    cout << ans;
    return 0;
}
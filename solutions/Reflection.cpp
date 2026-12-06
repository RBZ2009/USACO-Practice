#include <iostream>
#include <vector>
using namespace std;
int main() {
    int N,U;
    cin >> N >> U;
    vector<vector<int>> grid(N+1,vector<int> (N+1,0));
    vector<vector<int>> sharp_num(N/2 + 1,vector<int> (N/2 + 1,0));
    vector<int> r(U+1,0);
    vector<int> c(U+1,0);
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            char this_p;
            cin >> this_p;
            if (this_p == '#') {
                grid[i][j] = 1;
            }
        }
    }
    for (int t = 1; t <= U; t++) {
        cin >> r[t] >> c[t];
    }
    for (int i = 1; i <= N/2; i++) {
        for (int j = 1; j <= N/2; j++) {
            sharp_num[i][j] = grid[i][N/2 - j + 1] + grid[i][N/2 + j] + grid[N - i + 1][N/2 + j] + grid[N - i + 1][N/2 - j + 1]; 
        }
    }
    int ans = 0;
    for (int i = 1; i <= N/2; i++) {
        for (int j = 1; j <= N/2; j++) {
            ans += min(sharp_num[i][j], 4 - sharp_num[i][j]);
        }
    }
    cout << ans << '\n';
    for (int t = 1; t <= U; t++) {
        int maped_r = r[t] <= N/2 ? r[t] : N - r[t] + 1;
        int maped_c = c[t] <= N/2 ? N/2 - c[t] + 1 : c[t] - N/2;
        int original = min(sharp_num[maped_r][maped_c], 4 - sharp_num[maped_r][maped_c]);
        grid[r[t]][c[t]] = grid[r[t]][c[t]] == 1 ? 0 : 1;
        sharp_num[maped_r][maped_c] = grid[maped_r][N/2 - maped_c + 1] + grid[maped_r][N/2 + maped_c] + grid[N - maped_r + 1][N/2 + maped_c] + grid[N - maped_r + 1][N/2 - maped_c + 1];
        int d =  min(sharp_num[maped_r][maped_c], 4 - sharp_num[maped_r][maped_c]) - original;
        ans += d;
        cout << ans << '\n';
    }
    return 0;
}
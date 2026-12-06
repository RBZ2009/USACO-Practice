#include <iostream>
#include <vector>
#include <string>
#include <set>
using namespace std;
struct state {
    int row_1;
    int col_1;
    int dir_1;
    int row_2;
    int col_2;
    int dir_2;
    state(int row_1_1, int col_1_1, int dir_1_1, int row_2_1, int col_2_1, int dir_2_1) {
        row_1 = row_1_1;
        col_1 = col_1_1;
        dir_1 = dir_1_1;
        row_2 = row_2_1;
        col_2 = col_2_1;
        dir_2 = dir_2_1;
    };
    bool operator<(const state& other) const {
        return tie(row_1, col_1, dir_1,
                   row_2, col_2, dir_2)
             < tie(other.row_1, other.col_1, other.dir_1,
                   other.row_2, other.col_2, other.dir_2);
    };
};
int main() {
    vector<vector<int>> grid(12,vector<int>(12,-1));
    int F_row, F_col, C_row, C_col, F_dir, C_dir, F_row_d, F_col_d, C_row_d, C_col_d;
    int i,j, time;
    set<state> my_set;
    char temp;
    time = 0;
    F_dir = 1;
    C_dir = 1;
    for (i = 1; i < 11; i++) {
        for (j = 1; j < 11; j++) {
            cin >> temp;
            if (temp == '.') {
                grid[i][j] = 0;
            } else {
                if (temp == 'F') {
                    F_row = i;
                    F_col = j;
                    grid[i][j] = 0;
                } else {
                    if (temp == 'C') {
                        C_row = i;
                        C_col = j;
                        grid[i][j] = 0;
                    };
                };
            };
        };
    };
    while (true) {
        time += 1;
        F_row_d = 0;
        F_col_d = 0;
        C_row_d = 0;
        C_col_d = 0;
        if (F_dir == 1) {
            F_row_d = -1;
        } else {
            if (F_dir == 2) {
                F_col_d = 1;
            } else {
                if (F_dir == 3) {
                    F_row_d = 1;
                } else {
                    if (F_dir == 4) {
                        F_col_d = -1;
                    };
                };
            };
        };
        if (grid[F_row + F_row_d][F_col + F_col_d] == 0) {
            F_row = F_row + F_row_d;
            F_col = F_col + F_col_d;
        } else {
            F_dir = (F_dir) % 4 + 1;
            
        };

        if (C_dir == 1) {
            C_row_d = -1;
        } else {
            if (C_dir == 2) {
                C_col_d = 1;
            } else {
                if (C_dir == 3) {
                    C_row_d = 1;
                } else {
                    if (C_dir == 4) {
                        C_col_d = -1;
                    };
                };
            };
        };
        if (grid[C_row + C_row_d][C_col + C_col_d] == 0) {
            C_row = C_row + C_row_d;
            C_col = C_col + C_col_d;
        } else {
            C_dir = (C_dir) % 4 + 1;
        };
        if (my_set.find(state(F_row,F_col,F_dir,C_row,C_col,C_dir)) == my_set.end()) {
            my_set.insert(state(F_row,F_col,F_dir,C_row,C_col,C_dir));
        } else {
            cout << 0;
            break;
        };
        if (F_row == C_row && F_col == C_col){
            cout << time;
            break;
        };
        
    }; 
    return 0;
};
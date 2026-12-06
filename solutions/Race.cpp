#include <iostream>
#include <fstream>
using namespace std;
int main() {
    ifstream fin("race.in",ios::in);
    ofstream fout("race.out",ios::out);
    int K, N, X, length1, length2, time1,time2,speed;
    bool skip;
    fin >> K >> N;
    for (int t = 0; t < N; t++) {
        fin >> X;
        length1 = 0;
        length2 = 0;
        speed = 0;
        skip = false;
        time1 = 0;
        time2 = 0;
        //排除到达限速前就到达终点的情况，如果不是，那么就得到第一次到达限速的时间
        while (true) {
            time1 += 1;
            speed += 1;
            length1 += speed;
            if (speed == X) {
                break;
            };
            if (length1 >= K) {
                fout <<  time1 << '\n';
                skip = true;
                break;
            };
        };
        if (skip) {
            continue;
        };
        //到达限速以后，限速往前长（先加距离再加速），前面的向后长（先加速再加距离）
        while (length1 + length2 < K) {
            time2 += 1;
            length2 += speed;
            if (length1 + length2 >= K) {
                break;
            }
            time1 += 1;
            speed += 1;
            length1 += speed;
        };
        //结算
        fout << time1 + time2 << '\n';
    };
	return 0;
}
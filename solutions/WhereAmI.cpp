#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
	ifstream fin("whereami.in",ios::in);
    ofstream fout("whereami.out",ios::out);
    int N;
    bool next;
    string my_string, this_string;
    fin >> N;
    fin >> my_string;
    //枚举可能的所有k,i为枚举的子字符串长度
    for (int i = 1; i < N; i++) {
        next = false;
        //枚举再长度为i的子字符串的所有可能，j为起始索引
        for (int j = 0; j < (my_string.length() - i + 1); j++) {
            this_string = my_string.substr(j,i);
            for (int l = j+1; l < my_string.length() - i + 1; l++) {
                if (this_string == my_string.substr(l,i)) {
                    next = true;
                    break;
                };
            };
            if (next) {
                break;
            };
        };
        //当没有中途跳出时，证明子字符串没有相同，此时i就是答案
        if (! next) {
            fout << i;
            break;
        };
    };
	return 0;
};
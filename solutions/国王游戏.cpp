//比较a1b1和a2b2，小的排在前面
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#define ll long long
using namespace std;
struct person {
    int a;
    int b;
};
// 大整数乘以普通正整数，从个位开始计算并进位。
string multiply(string s, int x) {
    long long carry = 0;

    for (int i = (int)s.size() - 1; i >= 0; i--) {
        long long value = (s[i] - '0') * 1LL * x + carry;
        s[i] = char('0' + value % 10);
        carry = value / 10;
    }

    string prefix;
    while (carry > 0) {
        prefix += char('0' + carry % 10);
        carry /= 10;
    }
    reverse(prefix.begin(), prefix.end());

    return prefix + s;
}

// 大整数除以普通正整数，模拟从高位开始的竖式除法。
string divide(const string& s, int x) {
    string result;
    long long remainder = 0;

    for (char c : s) {
        remainder = remainder * 10 + (c - '0');
        int digit = remainder / x;
        remainder %= x;

        // 跳过商开头多余的零。
        if (digit != 0 || !result.empty()) {
            result += char('0' + digit);
        }
    }

    return result.empty() ? "0" : result;
}

// 比较没有多余前导零的非负大整数：先比较位数，再比较字典序。
bool greaterNumber(const string& a, const string& b) {
    if (a.size() != b.size()) return a.size() > b.size();
    return a > b;
}
int main () {
    int n;
    cin >> n;
    int ka,kb;
    cin >> ka >> kb;
    vector<person> persons(n); 
    for (int i = 0; i < n; i++) {
        cin >> persons[i].a >> persons[i].b;
    }
    sort(persons.begin(),persons.end(),[](person A, person B) {return A.a * A.b < B.a * B.b;});
    string p = to_string(ka);
    string max_m = "0";

    for (int i = 0; i < n; i++) {
        string money = divide(p, persons[i].b);

        if (greaterNumber(money, max_m)) {
            max_m = money;
        }

        p = multiply(p, persons[i].a);
    }

cout << max_m << '\n';
    cout << max_m << '\n';
    return 0;
}
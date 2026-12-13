#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

using namespace std;

typedef int (*FuncCmp) (int, int);

int most(int a, int b) {
    return a > b;
}

int least(int a, int b) {
    return a < b;
}

int often_template(vector<int> &vec, int base_r, FuncCmp cmp) {
    int r = base_r;
    int n = 0;

    for (size_t i = 0; i < vec.size(); i++) {
        size_t j = i;
        for (; j < vec.size() && vec[i] == vec[j]; j++);
    
        int local_r = (int)(j - i);
        if (cmp(local_r, r)) {
            r = local_r;
            n = vec[i];
        }
        i = j - 1;
    }

    erase(vec, n);
    return n;
}

int m_often(vector<int> &vec) {
    return often_template(vec, 0, most);
}

int l_often(vector<int> &vec) {
    return often_template(vec, INT_MAX, least);
}

int main(void) {
    vector<int> numbers;
    long int m_result = 1;
    long int l_result = 1;
    
    int n;
    for (;;) {
        cin >> n;
        if (cin.eof()) break;
        numbers.push_back(n);
    }

    // Part 1 + 2
    sort(numbers.begin(), numbers.end());
    for (int i = 0; i < 3; i++) {
        m_result *= m_often(numbers);
        l_result *= l_often(numbers);
    }

    cout << m_result << '\n';
    cout << l_result << '\n';
    return 0;
}
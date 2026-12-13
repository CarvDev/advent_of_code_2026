#include <cstddef>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Only used for debugging
void print_matrix(const vector <string> &matrix) {
    for (string line: matrix) {
        cout << line << '\n';
    }

}

int main() {
    vector <string> matrix;

    string line;
    while (getline(cin, line)) {
        matrix.push_back(line);
    }

    // Part 1
    int squares = 0;
    for (size_t i = 0; i < matrix.size(); i++) {
        for (size_t j = 0; j < matrix[i].size() - 1; j++) {
            if (matrix[i][j] != '#') continue;

            for (size_t k = j + 1; k < matrix[i].size(); k++) {
                if (matrix[i][k] != '#') continue;

                size_t d = k - j;
                if (i + d >= matrix.size()) continue;
                if (matrix[i + d][j] != '#') continue;
                if (matrix[i + d][k] != '#') continue;

                squares++;
            }
        }
    }

    cout << squares << '\n';
    
    return 0;
}
#include <iostream>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

map<char, int> m = {
    {'r', 0},
    {'v', 1},
    {'b', 2},
    {'g', 3},
    {'y', 4},
    {'o', 5},
};

bool cmp(char a, char b) {
    return m[a] < m[b];
}

class Robot {
    public:
    string waypoints = "roygbv";
    const char *ptr = waypoints.c_str();

    void reset() {
        ptr = waypoints.c_str();
    }

    void next() {
        ptr++;
        if (*ptr == '\0') reset();
    }

    int find(char w) {
        int i = 0;
        do {
            next();
            i++;
        } while (*ptr != w);
    
        return i;
    }

    int distance(const string &program) {
        int d = 0;
        for (char c : program) {
            d += find(c);
        }
        
        reset();
        return d;
    }
};

int main() {
    Robot robot;
    string program;
    std::getline(cin, program);
    
    // Part 1
    int distance = robot.distance(program);
    cout << distance << '\n';

    // Part 2
    sort(program.begin(), program.end(), cmp);
    distance = robot.distance(program);
    cout << distance << '\n';

    return 0;
}
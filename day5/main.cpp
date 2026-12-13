#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <string>
#include <regex>
#include <unordered_set>

using std::string, std::cin, std::cout, std::size_t;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

#define OPERATION(f) void f(unsigned int& val, unsigned int arg1, unsigned int arg2)

// [A]
OPERATION(append) {
    if (val == 0) {
        val = arg1;
        return;
    } 
    
    val *= 10;
    val += arg1;
}

// [*A]
OPERATION(multiply) {
    val *= arg1;
}

// [/A]
OPERATION(divide) {
    val /= arg1;
}

// [A->B]
OPERATION(replace) {
    string s = std::to_string(val);
    char a = '0' + (char)arg1;
    char b = '0' + (char)arg2;
    std::replace(s.begin(), s.end(), a, b);
    val = strtoul(s.c_str(), NULL, 10);
}

// [oct]
OPERATION(octal) {
    unsigned int tmp = 0;
    unsigned int multiplier = 1;

    do {
        tmp += (val % 8) * multiplier;
        multiplier *= 10;
        val /= 8;
    } while (val > 0);

    val = tmp;
}

// [bksp]
OPERATION(backspace) {
    val /= 10;
}

#pragma GCC diagnostic pop

class Button { 
public:
    unsigned int arg1;
    unsigned int arg2;
    using p_operation = void (*)(unsigned int&, unsigned int, unsigned int);
    p_operation operation;

    Button(string s) {
        operation= nullptr;

        std::regex r(R"([0-9])");
        if (std::regex_match(s, r)) {
            arg1 = s[0] - '0';
            operation = append;
        }

        r = R"(\*[0-9])";
        if(std::regex_match(s, r))  {
            arg1 = s[1] - '0';
            operation = multiply;
        }

        r = R"(\/[0-9])";
        if (std::regex_match(s, r)) {
            arg1 = s[1] - '0';
            operation = divide;
        }

        r = R"([0-9]->[0-9])";
        if (std::regex_match(s, r)) {
            arg1 = s[0] - '0';
            arg2 = s[3] - '0';
            operation = replace;
        }

        r = R"(oct)";
        if (std::regex_match(s, r)) {
            operation = octal;
        }

        r = R"(bksp)";
        if (std::regex_match(s, r)) {
            operation = backspace;
        }

        assert(operation != nullptr);
    }

    void execute_op(unsigned int& val) {
        operation(val, arg1, arg2);
    }
};

int main() {
    string line;
    std::getline(cin, line);
    std::vector<Button> buttons;

    for (size_t i = 0; i < line.size(); i++) {
        while(line[i++] != '[');
        size_t begin = i;

        while(line[++i] != ']');
        size_t len = i - begin;

        Button new_button(line.substr(begin, len));
        buttons.push_back(new_button);
    }

    std::unordered_set<unsigned int> values;
    values.insert(0); // base case

    // Part 1
    // pressing a single button
    for (size_t i = 0; i < buttons.size(); i++) {
        unsigned int val = 0;
        buttons[i].execute_op(val);
        values.insert(val);
    }

    // pressing two buttons
    for (size_t i = 0; i < buttons.size() * buttons.size(); i++) {
        unsigned int val = 0;
        size_t j = i / buttons.size();
        buttons[i % buttons.size()].execute_op(val);
        buttons[j].execute_op(val);
        values.insert(val);
    }

    // pressing threee buttons
    for (size_t i = 0; i < buttons.size() * buttons.size() * buttons.size(); i++) {
        unsigned int val = 0;
        size_t j = i / buttons.size();
        size_t k = j / buttons.size();
        buttons[i % buttons.size()].execute_op(val);        
        buttons[j % buttons.size()].execute_op(val);        
        buttons[k].execute_op(val);        
        values.insert(val);
    }

    unsigned int result = 0;
    for (unsigned int x : values) {
        result += x;
    }

    cout << result << '\n';
    return 0;
}
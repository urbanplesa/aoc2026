#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

int add(int n, int v) {
    return n * 10 + v;
}

int multiply(int n, int v) {
    return n * v;
}

int divide(int n, int v) {
    return n / v;
}

int replace(int n, int from, int to) {
    if (n == 0 && from == 0) {
        return to;
    }

    int log = std::log10(n);
    int shortend = n;
    for (int i = 0; i < log + 1; i++) {
        int newer = shortend / 10;
        if (shortend - newer * 10 == from) {
            n -= from * std::pow(10, i);
            n += to * std::pow(10, i);
        }
        shortend = newer;
    }

    return n;
}

int oct(int n) {
    int shortend = n;
    int i = 0;
    int newer = 0;
    while (shortend > 0) {
        int temp = shortend / 8;
        newer += (shortend - temp * 8) * std::pow(10, i);
        shortend = temp;
        i++;
    }

    return newer;
}

int bksp(int n) {
    return n / 10;
}

int main() {
    std::string line;
    std::getline(std::cin, line);

    std::vector<std::function<int(int)>> operations;

    while (true) {
        int i = line.find(' ');

        std::string inter;
        if (i == -1) {
            inter = line.substr(1, line.size() - 2);
        } else {
            inter = line.substr(1, i - 2);
            line = line.substr(i + 1);
        }

        if (inter == "oct") {
            operations.push_back(oct);
        } else if (inter == "bksp") {
            operations.push_back(bksp);
        } else if (inter.size() == 1) {
            int v = std::stoi(inter);
            operations.push_back([=](int n) -> int {
                return add(n, v);
            });
        } else if (inter[0] == '*') {
            int v = std::stoi(inter.substr(1, 1));
            operations.push_back([=](int n) -> int {
                return multiply(n, v);
            });
        } else if (inter[0] == '/') {
            int v = std::stoi(inter.substr(1, 1));
            operations.push_back([=](int n) -> int {
                return divide(n, v);
            });
        } else {
            int from = std::stoi(inter.substr(0, 1));
            int to = std::stoi(inter.substr(3, 1));
            operations.push_back([=](int n) -> int {
                return replace(n, from, to);
            });
        }

        if (i == -1) {
            break;
        }
    }

    int count = 0;
    std::vector<int> numbers;

    for (int i = 0; i < operations.size(); i++) {
        int first = operations[i](0);

        if (!std::binary_search(numbers.begin(), numbers.end(), first)) {
            count += first;
            bool stop = false;
            for (int l = 0; l < numbers.size(); l++) {
                if (numbers[l] > first) {
                    numbers.insert(numbers.begin() + l, first);
                    stop = true;
                    break;
                }
            }
            if (!stop) {
                numbers.push_back(first);
            }
        }

        for (int j = 0; j < operations.size(); j++) {
            int second = operations[j](first);

            if (!std::binary_search(numbers.begin(), numbers.end(), second)) {
                count += second;
                bool stop = false;
                for (int l = 0; l < numbers.size(); l++) {
                    if (numbers[l] > second) {
                        numbers.insert(numbers.begin() + l, second);
                        stop = true;
                        break;
                    }
                }
                if (!stop) {
                    numbers.push_back(second);
                }
            }

            for (int k = 0; k < operations.size(); k++) {
                int third = operations[k](second);
                if (!std::binary_search(numbers.begin(), numbers.end(), third)) {
                    count += third;
                    bool stop = false;
                    for (int l = 0; l < numbers.size(); l++) {
                        if (numbers[l] > third) {
                            numbers.insert(numbers.begin() + l, third);
                            stop = true;
                            break;
                        }
                    }
                    if (!stop) {
                        numbers.push_back(third);
                    }
                }
            }
        }
    }

    std::cout << count << '\n';
    return 0;
}

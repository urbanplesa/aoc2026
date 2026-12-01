#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<int> numbers(900, 10000);

    std::string line;
    while (std::getline(std::cin, line)) {
        int number = std::stoi(line) - 100;
        if (numbers[number] >= 10000) {
            numbers[number] = 0;
        }
        numbers[number] += 1;
    }

    int first = 0;
    int second = 0;
    int third = 0;
    if (numbers[0] <= numbers[1]) {
        if (numbers[0] <= numbers[2]) {
            if (numbers[1] <= numbers[2]) {
                second = 1;
                third = 2;
            } else {
                second = 2;
                third = 1;
            }
        } else {
            first = 2;
            third = 1;
        }
    } else {
        if (numbers[0] <= numbers[2]) {
            first = 1;
            third = 2;
        } else {
            if (numbers[1] <= numbers[2]) {
                first = 1;
                second = 2;
            } else {
                first = 2;
                second = 1;
            }
        }
    }

    for (int i = 3; i < numbers.size(); i++) {
        if (numbers[i] < numbers[third]) {
            if (numbers[i] < numbers[second]) {
                if (numbers[i] < numbers[first]) {
                    third = second;
                    second = first;
                    first = i;
                } else {
                    third = second;
                    second = i;
                }
            } else {
                third = i;
            }
        }
    }

    int result = (first + 100) * (second + 100) * (third + 100);
    std::cout << result << '\n';

    return 0;
}

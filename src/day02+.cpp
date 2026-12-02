#include <iostream>
#include <string>

int main() {
    int r = 0;
    int o = 0;
    int y = 0;
    int g = 0;
    int b = 0;
    int v = 0;

    std::string line;
    std::getline(std::cin, line);

    for (int i = 0; i < line.size(); i++) {
        char c = line[i];
        int k;
        switch (c) {
            case 'r':
                r += 1;
                break;
            case 'o':
                o += 1;
                break;
            case 'y':
                y += 1;
                break;
            case 'g':
                g += 1;
                break;
            case 'b':
                b += 1;
                break;
            case 'v':
                v += 1;
                break;
        }
    }

    int count = 0;
    count += r * 6;

    int current = 0;

    if (v != 0) {
        count += ((5 + 6 - current) % 6) + (v - 1) * 6;
        current = 5;
    }

    if (b != 0) {
        count += ((4 + 6 - current) % 6) + (b - 1) * 6;
        current = 4;
    }

    if (g != 0) {
        count += ((3 + 6 - current) % 6) + (g - 1) * 6;
        current = 3;
    }

    if (y != 0) {
        count += ((2 + 6 - current) % 6) + (y - 1) * 6;
        current = 2;
    }

    if (o != 0) {
        count += ((1 + 6 - current) % 6) + (o - 1) * 6;
        current = 1;
    }

    std::cout << count << '\n';

    return 0;
}

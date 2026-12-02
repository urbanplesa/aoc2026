#include <iostream>
#include <string>

int main() {
    int r = 0;
    int o = 1;
    int y = 2;
    int g = 3;
    int b = 4;
    int v = 5;

    std::string line;
    std::getline(std::cin, line);

    int count = 0;
    int current = 0;
    for (int i = 0; i < line.size(); i++) {
        char c = line[i];
        int k;
        switch (c) {
            case 'r':
                k = r;
                break;
            case 'o':
                k = o;
                break;
            case 'y':
                k = y;
                break;
            case 'g':
                k = g;
                break;
            case 'b':
                k = b;
                break;
            case 'v':
                k = v;
                break;
        }

        int next = (k + 6 - current) % 6;
        if (next == 0) {
            count += 6;
        } else {
            count += next;
        }

        current = k;
    }

    std::cout << count << '\n';

    return 0;
}

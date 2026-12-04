#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<int> forest;

    int width = 0;
    int height = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        height += 1;
        width = line.size();
        for (int i = 0; i < width; i++) {
            bool is_tree = line[i] == '#';
            forest.push_back(is_tree);
        }
    }

    int count = 0;
    for (int y = 0; y+1 < height; y++) {
        for (int x = 0; x+1 < width; x++) {
            if (!forest[x + y * width]) {
                continue;
            }

            for (int i = 1; i < std::min(width - x, height - y); i++) {
                if (forest[x+i + y * width] && forest[x + (y+i) * width] && forest[x+i + (y+i) * width]) {
                    count += 1;
                }
            }
        }
    }

    std::cout << count << '\n';
    return 0;
}

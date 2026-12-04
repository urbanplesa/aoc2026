#include <iostream>
#include <string>
#include <vector>

int main() {
    int count = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<int> unique;
        for (int i = 0; i < line.size(); i++) {
            if (line[i] == '?') {
                continue;
            }

            bool found = false;
            for (int j = 0; j < unique.size(); j++) {
                if (unique[j] == line[i]) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                unique.push_back(line[i]);
            }
        }

        if (unique.size() == 0) {
            count += 1;
            continue;
        }

        unsigned long mod = unique.size();
        while (true) {
            std::string barcode = line;
            bool not_possible = false;
            for (int c = 1; c < (barcode.size() + mod - 1) / mod; c++) {
                for (int i = 0; i < std::min(mod, barcode.size() - c * mod); i++) {
                    if (barcode[i] == '?') {
                        barcode[i] = barcode[i + c * mod];
                    } else if (barcode[i + c * mod] != '?' && barcode[i] != barcode[i + c * mod]) {
                        not_possible = true;
                        break;
                    }
                }

                if (not_possible) {
                    mod += 1;
                    break;
                }
            }

            if (!not_possible) {
                break;
            }
        }

        count += mod;
    }

    std::cout << count << '\n';
    return 0;
}

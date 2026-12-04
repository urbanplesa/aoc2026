#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string line;
    std::string full_line;
    while (std::getline(std::cin, line)) {
        full_line.append(line);
    }

    std::vector<int> unique;
    for (int i = 0; i < full_line.size(); i++) {
        if (full_line[i] == '?') {
            continue;
        }

        bool found = false;
        for (int j = 0; j < unique.size(); j++) {
            if (unique[j] == full_line[i]) {
                found = true;
                break;
            }
        }

        if (!found) {
            unique.push_back(full_line[i]);
        }
    }

    if (unique.size() == 0) {
        std::cout << "1\n";
        return 0;
    }

    unsigned long mod = unique.size();
    while (true) {
        std::string barcode = full_line;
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

    std::cout << mod << '\n';
    return 0;
}

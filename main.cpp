
#include <vector>
#include <string>
#include <sstream>
#include <print>
#include <thread>
#include <chrono>
int main() {
    using namespace std;
    char buffer[50000] = {0};
    FILE* f = std::fopen("../input.txt", "r");
        std::fread(buffer, 1, sizeof(buffer), f);
    fclose(f);
    std::stringstream ss(buffer);
    std::string line;
    std::vector<std::string> lines;
    while (getline(ss, line, '\n')) {
        lines.emplace_back(line);
    }
    lines.pop_back();
    int bale = 1;
    int pickedUp = 0;
    while (bale > 0) {
        for (int row = 0; row < lines.size(); ++row) {
            for (int col = 0; col < lines.at(row).size(); ++col) {
                const char &c = lines.at(row).at(col);
                int count = 0;
                if (c == '@') {
                    // V
                    if (col - 1 >= 0) {
                        if (lines.at(row).at(col - 1) == '@') {
                            count++;
                        }
                    }
                    // Ö
                    if (col + 1 < lines.at(row).size()) {
                        if (lines.at(row).at(col + 1) == '@') {
                            count++;
                        }
                    }
                    // N
                    if (row - 1 >= 0) {
                        if (lines.at(row - 1).at(col) == '@') {
                            count++;
                        }
                    }
                    // S
                    if (row + 1 < lines.size()) {
                        if (lines.at(row + 1).at(col) == '@') {
                            count++;
                        }
                    }
                    // NV
                    if (row - 1 >= 0 && col - 1 >= 0) {
                        if (lines.at(row - 1).at(col - 1) == '@') {
                            count++;
                        }
                    }
                    // NO
                    if (row - 1 >= 0 && col + 1 < lines.at(row).size()) {
                        if (lines.at(row - 1).at(col + 1) == '@') {
                            count++;
                        }
                    }
                    // SV
                    if (row + 1 < lines.size() && col - 1 >= 0) {
                        if (lines.at(row + 1).at(col - 1) == '@') {
                            count++;
                        }
                    }
                    // SO
                    if (row + 1 < lines.size() && col + 1 < lines.at(row).size()) {
                        if (lines.at(row + 1).at(col + 1) == '@') {
                            count++;
                        }
                    }
                    if (count < 4) {
                        lines.at(row).at(col) = '.';
                        bale++;
                        pickedUp++;
                    }
                }
            }
        }
        bale--;
        for (auto &line: lines) {
            std::println("{}", line);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        std::print("\033");
    }

    std::printf("sum = %d\n", pickedUp);
    return 0;
}

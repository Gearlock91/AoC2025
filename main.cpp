
#include <vector>
#include <ranges>
#include <string>
#include <sstream>
#include <print>
#include <algorithm>
int main() {
    char buffer[30000] = {0};
    FILE* f = std::fopen("../input.txt", "r");
        std::fread(buffer, 1, sizeof(buffer), f);
    std::fclose(f);
    int dial = 50;
    int count = 0;
    std::stringstream ss(buffer);
    std::string line;
    while (std::getline(ss, line)) {
        const int next = std::stoi (line.substr(1, line.size()));
        switch (line[0]) {
            case 'L':
                for (int i = 0; i < next; i++) {
                    dial = --dial < 0 ? 99 : dial;
                }
                break;
            case 'R':
                for (int i = 0; i < next; i++) {
                    dial = ++dial > 99 ? 0 : dial;
                }
                break;
            default: exit(1);
        }
        if (dial == 0) {
            count++;
        }
    }
    std::print("Count: {}", count);
    return 0;
}

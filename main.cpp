
#include <vector>
#include <ranges>
#include <string>
#include <sstream>
#include <print>
#include <algorithm>
int main() {
    char buffer[1024] = {0};
    FILE* f = std::fopen("../input.txt", "r");
        std::fread(buffer, 1, sizeof(buffer), f);
    std::fclose(f);
    auto r = std::ranges::views::iota (0,100);
    std::vector<int> dial(r.begin(), r.end());
    int pos = 50;
    int count = 0;
    std::stringstream ss(buffer);
    std::string line;
    while (std::getline(ss, line)) {
        int next = std::stoi (line.substr(1, line.size()));
        switch (line[0]) {
            case 'L':
                pos -= next;
                pos = pos < 0 ? 100 - std::abs(pos) : pos;
                break;
            case 'R':
                pos += next;
                pos = pos > 99 ? pos % 100 : pos;
                break;
            default: exit(1);
        }
        if (pos == 0) {
            count++;
        }
    }
    std::print("Count: {}", count);
    return 0;
}


#include <algorithm>
#include <vector>
#include <string>
#include <sstream>
#include <print>
#include <chrono>
#include <ranges>
#include <numeric>
#include <cinttypes>
#include <iostream>
#include <unordered_map>
#include <boost/algorithm/string/trim.hpp>


static bool columnEmpty(const std::string& column) {
    std::cout << column << std::endl;
    return false;
}

int main() {
    using namespace std;
    FILE* f = fopen("../input.txt", "r");
    char buffer[30000] = {0};
    fread(buffer, 1, sizeof(buffer), f);
    fclose(f);
    std::stringstream input (buffer);
    std::vector<std::string> lines;
    std::string l;
    int width = 0;
    while (getline(input,l)) {
        lines.push_back(l);
    }
    size_t start = lines[0].find('S');
    lines[1].replace(start, 1, "|");
    for (int i = 2; i < lines.size(); i++) {
        auto& line = lines[i];
        size_t pos = 0;
        for (pos = line.find('^');pos != std::string::npos; pos = line.find('^', pos + 1)) {
            if (lines[i - 1].at(pos) == '|') {
                line.replace(pos + 1, 1, "|");
                line.replace(pos - 1, 1, "|");
            }
        }

        pos = 0;
        if (i != lines.size() - 1) {
            for (pos = line.find('|'); pos != std::string::npos; pos = line.find('|', pos + 1)) {
                if (lines[i + 1].at(pos) == '.') {
                    lines[i+1].replace(pos , 1, "|");
                }
            }
        }
    }
    std::ranges::for_each(lines, [](const string& line){ std::cout << line << '\n'; });
    int count = 0;
    for (int i = 2; i < lines.size(); i++) {
        auto& line = lines[i];
        for (size_t pos = line.find('^'); pos != string::npos; pos = line.find('^', pos + 1)) {
            if (lines[i - 1].at(pos) == '|') {
                count++;
            }
        }
    }
    std::cout << count << std::endl;
    return 0;
}

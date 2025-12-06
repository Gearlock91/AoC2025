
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
    char buffer[20000] = {0};
    fread(buffer, 1, sizeof(buffer), f);
    fclose(f);
    std::stringstream input (buffer);
    std::vector<std::string> lines;
    std::string l;
    int width = 0;
    while (getline(input,l)) {
        lines.push_back(l);
    }
    for (auto& r : lines) width = max(width, (int)r.size());
    for (auto& r : lines) r.resize(width, ' ');
    for (auto& r : lines) std::cout << r << '\n';



    uint64_t sum = 0;
    uint64_t mult = 1;
    uint64_t add = 0;
    std::vector<string> resultCorrected;
    int i = 0;

    bool done = false;
    for (int column = 0; column < width;) {
        std::string res;
        if (done) {
            if (resultCorrected[0].contains('*')) {
                resultCorrected[0].replace(resultCorrected[0].size() - 1, 1, "");
                for (auto re: resultCorrected) {
                    if (!re.empty()) {
                        boost::trim(re);
                        mult *= stoi(re);
                    }
                }
                sum += mult;
                mult = 1;
                resultCorrected.clear();
            }
            if (resultCorrected[0].contains('+')) {
                resultCorrected[0].replace(resultCorrected[0].size() - 1, 1, "");
                for (auto re: resultCorrected) {
                    if (!re.empty()) {
                        boost::trim(re);
                        add += stoi(re);
                    }
                }
                sum += add;
                add = 0;
                resultCorrected.clear();
            }
            done = false;
            column++;
        } else {
            for (int row = 0; row < lines.size(); ++row) {
                if (lines[row][column] != ' ')
                    res += lines[row][column];
            }
            if (!res.empty()) {
                resultCorrected.push_back(res);
                column++;
            }
            else {
                done = true;
            }
        }
    }

    if (resultCorrected[0].contains('*')) {
        resultCorrected[0].replace(resultCorrected[0].size() - 1, 1, "");
        for (auto re: resultCorrected) {
            if (!re.empty()) {
                boost::trim(re);
                mult *= stoi(re);
            }

        }
        sum += mult;
        mult = 1;
        resultCorrected.clear();
    }
    if (resultCorrected[0].contains('+')) {
        resultCorrected[0].replace(resultCorrected[0].size() - 1, 1, "");
        for (string& re: resultCorrected) {
            if (!re.empty()) {
                boost::trim(re);
                add += stoi(re);
            }

        }
        sum += add;
        add = 0;
        resultCorrected.clear();
    }
    std::cout << sum << '\n';

    return 0;
}

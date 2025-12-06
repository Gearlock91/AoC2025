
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


int main() {
    using namespace std;
    FILE* f = fopen("../input.txt", "r");
    char buffer[20000] = {0};
    fread(buffer, 1, sizeof(buffer), f);
    fclose(f);
    std::stringstream input (buffer);
    std::vector<std::vector<std::string>> data;
    std::string l;
    while (getline(input,l)) {
        std::stringstream ss(l);
        std::string res;
        std::vector<std::string> v;
        while (getline(ss, res, ' ')) {
            if (!res.empty())
                v.push_back(res);
        }
        data.push_back(v);
    }

    std::span<std::vector<std::string>> rows (data.begin(), data.end());

    std::vector<std::vector<std::string>> results;

    for (int64_t i = 0; i < 1000; ++i) {
        std::vector<std::string> column;
        std::ranges::for_each(rows, [&column](auto& row) {
            column.push_back(row.front());
            row.erase(row.begin());
        });
        results.push_back(column);
    }
    int64_t sum = 0;
    std::ranges::for_each(results, [&](const std::vector<std::string>& item) {
        bool mOp = false;
        bool addOp = false;
        int64_t mult = 1;
        int64_t add = 0;
        for (int64_t i = 0; i < item.size() - 1; ++i) {
            if (item[item.size() - 1].contains('*')) {
                mult *= stoi(item[i]);
                mOp = true;
            }
            if (item[item.size() - 1].contains('+')) {
                add += stoi(item[i]);
                addOp = true;
            }
        }
        if (mOp) {
            std::cout << mult << std::endl;
            sum += mult;
        }

        if (addOp) {
            sum += add;
            std::cout << add << std::endl;
        }


    });
    std::print("Sum {}", sum);
    return 0;
}

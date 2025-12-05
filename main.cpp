
#include <algorithm>
#include <vector>
#include <string>
#include <sstream>
#include <print>
#include <thread>
#include <chrono>
#include <ranges>
#include <numeric>
#include <boost/multiprecision/cpp_int.hpp>
using namespace boost::multiprecision;

static void parseRange(const std::string &input, std::vector<cpp_int> &ingredients, int& count) {
    std::string res;
    std::vector<cpp_int> ranges;
    std::stringstream ssRange(input);
    while (getline(ssRange, res, '-')) {
        ranges.push_back(std::stoll(res));
    };
    auto r = std::ranges::views::iota(ranges[0], ranges[1] + 1);
    bool outOfRange = false;
    for (auto re: ingredients) {
        if (re < r[0]) {
            outOfRange = true;
            break;
        }
        if (re > r[r.size() - 1]) {
            outOfRange = true;
            break;
        }
    }
    if (!outOfRange) {
        for (const auto &n: r) {
            std::printf("%lld\033[H", n);
            if (auto it = std::ranges::find(ingredients, n); it != ingredients.end()) {
                std::print("Found! {}\n", *it);
                count++;
                ingredients.erase(it);
            };
        }
    }

}

int main() {
    using namespace std;
    FILE* f = fopen("../input.txt", "r");
    char buffer[16000] = {0};
    fread(buffer, 1, sizeof(buffer), f);
    fclose(f);
    std::stringstream input (buffer);
    std::vector<string> rows;
    std::string l;
    while (getline(input,l, '\n')) {
        rows.push_back(l);
    }
    FILE* fa = fopen("../input2.txt", "r");
    buffer[0] = {0};
    fread(buffer, 1, sizeof(buffer), fa);
    fclose(fa);
    std::stringstream i (buffer);
    std::vector<cpp_int> ingredients;

    while (getline(i,l, '\n')) {
        ingredients.push_back(stoll(l));
    }

    ranges::sort(ingredients);
    int count = 0;
    // Parse ranges


    for (const auto & row: rows) {
        parseRange(row,ingredients, count);
    }
    print("Counter {}", count);
    return 0;
}

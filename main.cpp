
#include <algorithm>
#include <vector>
#include <string>
#include <sstream>
#include <print>
#include <chrono>
#include <ranges>
#include <numeric>
#include <cinttypes>

static bool parseRange(const std::string &input, const uint64_t& ingredient, int& count) {
    std::string res;
    std::vector<uint64_t> ranges;
    std::stringstream ssRange(input);
    while (getline(ssRange, res, '-')) {
        ranges.push_back(std::stoll(res));
    };
    const auto r = std::ranges::views::iota(ranges[0], ranges[1] + 1);

    // Find range
    if (ingredient >= ranges[0] && ingredient <= ranges[1]) {
        count++;
        return true;
    }
    return false;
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
    char b[30000] = {0};
    fread(b, 1, sizeof(b), fa);
    fclose(fa);
    std::stringstream i (b);
    std::vector<uint64_t> ingredients;

    while (getline(i,l, '\n')) {
        ingredients.push_back(stoll(l));
    }

    ranges::sort(ingredients);
    int count = 0;
    // Parse ranges


    for (const auto & ingredient: ingredients) {
        for (const auto& row: rows) {
           if ( parseRange(row, ingredient, count)) {
               break;
           };
        }
    }
    print("Counter {}", count);
    return 0;
}

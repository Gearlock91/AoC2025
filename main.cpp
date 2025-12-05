
#include <algorithm>
#include <vector>
#include <string>
#include <sstream>
#include <print>
#include <chrono>
#include <ranges>
#include <numeric>
#include <cinttypes>
#include <map>
#include <thread>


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
    std::vector<uint32_t> ingredients;

    while (getline(i,l, '\n')) {
        ingredients.push_back(stoll(l));
    }
    // Pair start & end
    std::vector<pair<uint64_t, uint64_t>> ranges;
    for (const auto& r : rows) {
        std::string res;
        std::stringstream ssRange(r);
        pair <uint64_t, uint64_t> p;
        getline(ssRange,res,'-');
        p.first = stoll(res);
        getline(ssRange,res);
        p.second = stoll(res);
        ranges.push_back(p);
    }

    // Merge ranges
    sort(begin(ranges), end(ranges)); // intervals is vector<pair<int, int>>
    auto j = 0u;
    for (auto i=1u; i<ranges.size(); ++i)
    {
        if (ranges[j].second >= ranges[i].first) // overlap?
        {
            ranges[j].second = max(ranges[i].second, ranges[j].second); // keep merging into the current one
        }
        else
        {
            ++j; // next "assignable" spot
            ranges[j] = ranges[i]; // next interval is the new current one
        }
    }
    ranges.resize(j + 1);

    uint64_t count = 0;
    for (const auto& row: ranges) {
        auto r = std::ranges::views::iota(row.first, row.second + 1);
        count += r.size();
    }
    std::print("Result {}\n", count);
    return 0;
}


#include <vector>
#include <ranges>
#include <string>
#include <sstream>
#include <print>
#include <algorithm>
#include <unordered_map>
int main() {
    using namespace std;
    char buffer[30000] = {0};
    FILE* f = std::fopen("../input.txt", "r");
        std::fread(buffer, 1, sizeof(buffer), f);
    fclose(f);
    stringstream input(buffer);
    // Parse ranges
    string parsed;
    vector<string> ranges;
    while (std::getline(input,parsed, ',')) {
        ranges.push_back(parsed);
    }
    // Traverse ranges
    vector<array<long long,2>> all;
    int i = 0;
    for (string& range: ranges ) {
        const auto first = stoll(range.substr(0,range.find('-')));
        const auto last = stoll(range.substr(range.find('-') + 1,range.size()));
        all.push_back({first, last});
    }
    vector<int> invalids;
    // Find all equally lines
    ranges::for_each(all,[&invalids](array<long long, 2>& v) {
        auto r = ranges::views::iota (v[0], v[1] + 1);
        for (const auto& i : r) {
            const std::string number (to_string(i));
            // Even
            if (number[0] == '0') {
               invalids.push_back(i);
                break;
           }
            if (number.size() % 2 == 0) {
                const auto first = number.substr(0, number.size() / 2);
                if (first.compare(number.substr(number.size()/2, number.size())) == 0) {
                    invalids.push_back(i);
                };
            }
        }
    });
    // Sum all uniques
    long long sum = 0;
    ranges::for_each(invalids, [&sum](long long i) {
        sum += i;
    });
    print("Sum: {}", sum);
    return 0;
}

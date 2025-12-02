
#include <vector>
#include <ranges>
#include <string>
#include <sstream>
#include <print>
#include <algorithm>
#include <unordered_map>
#include <boost/multiprecision/cpp_int.hpp>
int main() {
    using namespace std;
    using namespace boost::multiprecision;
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
    vector<array<unsigned long long ,2>> all;
    int i = 0;
    for (string& range: ranges ) {
        const auto first = stoull(range.substr(0,range.find('-')));
        const auto last = stoull(range.substr(range.find('-') + 1,range.size()));
        all.push_back({first, last});
    }
    vector<unsigned long long> invalids;
    // Find all equally lines
    ranges::for_each(all,[&invalids](array<unsigned long long, 2>& v) {
        auto r = ranges::views::iota (v[0], v[1] + 1);
        for (const auto& i : r) {
            const std::string number (to_string(i));
            // Even numbers
            if (number.size() % 2 == 0) {
                const auto first = number.substr(0, number.size() / 2);
                if (first.compare(number.substr(number.size()/2, number.size())) == 0) {
                    invalids.push_back(i);
                };
            }
        }
    });
    // Sum all uniques
    cpp_int sum = 0;
    ranges::for_each(invalids, [&sum](const unsigned long long i) {
       sum += i;
    });
    std::cout << "sum: " << sum << std::endl;
    return 0;
}

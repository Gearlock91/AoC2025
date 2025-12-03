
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

    std::stringstream ss(buffer);
    std::string line;
    std::vector<cpp_int> numbers;
    while (getline(ss, line)) {

        cpp_int lVal = 0;
        int lPos = 0, lMaxPos = 0;
        cpp_int rVal = 0;
        int rPos = 0, rMaxPos = line.length() - 1;

        for (int i = 0; i < line.size(); i++) {
            lPos = i;
            rPos = ((line.size()) - 1) - i;

            cpp_int lTemp = stoll(line.substr(lPos, 1));
            if (lTemp > lVal && lPos != rMaxPos && lPos < rMaxPos) {
                lVal = lTemp;
                lMaxPos = lPos;
            }

            int rTemp = stoi(line.substr(rPos, 1));
            if (rTemp > rVal && rPos != lMaxPos && rPos > lMaxPos) {
                rVal = rTemp;
                rMaxPos = rPos;
            }
        }
        numbers.push_back(std::stoi(std::string(line.substr(lMaxPos, 1) + line.substr(rMaxPos, 1))));
    }
    cpp_int sum = 0;
    for (const auto& number: numbers) {
        sum += number;
    }
    std::cout << "Sum is" << sum << std::endl;
    return 0;
}


#include <vector>
#include <ranges>
#include <string>
#include <sstream>
#include <print>
#include <algorithm>
int main() {
    using namespace std;
    char buffer[30000] = {0};
    FILE* f = std::fopen("../input.txt", "r");
        std::fread(buffer, 1, sizeof(buffer), f);
    fclose(f);

    std::stringstream ss(buffer);
    std::string line;
    std::vector<int> numbers;
    while (getline(ss, line)) {
        int lVal = 0;
        int lPOs = 0;
        int rPos = 0;
        int rVal = 0;
        for (int i = 0; i < line.size(); i++) {
            int temp = stoi(line.substr(i, 1));
            if (i + 1 == line.size()) {
                break;
            }
            if (temp > lVal) {
                lVal = temp;
                lPOs = i;
            }
        }
        for (int i = line.size() - 1; i > 0; i--) {
            if (i < lPOs || i == lPOs) {
                break;
            }
            int temp = stoi(line.substr(i, 1));
            if (temp > rVal) {
                rVal = temp;
                rPos = i;
            }
        }
        numbers.push_back(stoi(line.substr(lPOs, 1) + line.substr(rPos, 1)));
    }
    int sum = 0;
    for (const auto& number: numbers) {
        sum += number;
    }
    std::printf("sum = %d\n", sum);
    return 0;
}

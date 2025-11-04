#include <print>
#include <vector>
int main() {
    std::printf("Hello World\n");
    for (const std::vector<int> ints {1,2,3,4,5,6}; const auto element: ints) {
        std::printf("%d ", element);
    }
    return 0;
}

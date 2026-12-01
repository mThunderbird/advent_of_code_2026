#include "util.h"

#include <ranges>
#include <algorithm>
#include <unordered_map>

int main() {

    std::vector<std::string> lines = read_lines("data/day1.txt");

    std::unordered_map<int, int> counter;

    for (const std::string& line : lines) {
        counter[std::stoi(line)]++; // Automatically inserts 0 then increments
    }

    auto entries = counter | std::ranges::to<std::vector<std::pair<int, int>>>(); 
    std::ranges::sort(entries, std::greater{}, &std::pair<int, int>::second);

    long top_product = 1L * entries[0].first * entries[1].first * entries[2].first;
    std::println("The product of the top 3 entries is {}", top_product);

    int n = entries.size();
    long bot_product = 1L * entries[n-1].first * entries[n-2].first * entries[n-3].first;
    std::println("The product of the bottom 3 entries is {}", bot_product);

    return 0;
}
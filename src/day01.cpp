#include "util.h"

#include <ranges>
#include <algorithm>
#include <unordered_map>

int main() {

    std::vector<std::string> lines = read_lines("data/day1.txt");

    std::unordered_map<std::string, int> counter;

    for (const std::string& line : lines) {
        counter[line]++; // Automatically inserts 0 then increments
    }

    auto entries = counter | std::ranges::to<std::vector<std::pair<std::string, int>>>(); 
    std::ranges::sort(entries, std::greater{}, &std::pair<std::string, int>::second);

    long top_product = std::stoi(entries[0].first) * std::stoi(entries[1].first) * std::stoi(entries[2].first);
    std::println("The product of the top 3 entries is {}", top_product);

    int n = entries.size();
    long bot_product = std::stoi(entries[n-1].first) * std::stoi(entries[n-2].first) * std::stoi(entries[n-3].first);
    std::println("The product of the bottom 3 entries is {}", bot_product);

    return 0;
}
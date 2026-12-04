#include "util.h"
#include <unordered_map>
#include <ranges>

using namespace std;

vector<char> calculate_barcode_price(const vector<char> &barcode)
{

    for (int i = 1; i <= barcode.size(); ++i)
    {

        vector<char> pattern(barcode.begin(), barcode.begin() + i);
        bool is_passing = true;

        for (int j = i; j < barcode.size(); j = j + i)
        {

            int end = min(j + i, static_cast<int>(barcode.size()));

            for (int k = 0; j + k < end; ++k)
            {
                if (pattern[k] != barcode[j + k])
                {
                    if (pattern[k] == '?')
                    {
                        pattern[k] = barcode[j + k];
                    }
                    else if (barcode[j + k] != '?')
                    {
                        is_passing = false;
                        break;
                    }
                }
            }

            if (is_passing == false)
            {
                break;
            }
        }

        if (is_passing)
        {
            return pattern;
        }
    }

    return barcode;
}

int main()
{

    vector<string> barcodes = read_lines("data/day4.txt");

    int total_cost = 0;
    for (const auto &line : barcodes)
    {
        vector<char> chars(line.begin(), line.end());
        total_cost += calculate_barcode_price(chars).size();
    }
    println("Total cost for all barcodes is {}", total_cost);

    auto joined = barcodes | views::join;
    vector<char> chars_all(joined.begin(), joined.end());
    println("The cost for the concatenated barcode is {}", calculate_barcode_price(chars_all).size());

    return 0;
}
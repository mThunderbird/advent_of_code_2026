#include "util.h"

#include <algorithm>
#include <iostream>
#include <memory>
#include <print>
#include <queue>
#include <ranges>
#include <regex>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

class Button
{
public:
    virtual ~Button() = default;
    virtual int execute(int number) const = 0;
};

class AddButton : public Button
{
public:
    int increment = 0;
    explicit AddButton(int increment) : increment(increment) {}
    int execute(int number) const override
    {
        return number * 10 + increment;
    }
};

class MulButton : public Button
{
public:
    int factor = 1;
    explicit MulButton(int factor) : factor(factor) {}
    int execute(int number) const override
    {
        return number * factor;
    }
};

class DelButton : public Button
{
public:
    int factor = 1;
    explicit DelButton(int factor) : factor(factor) {}
    int execute(int number) const override
    {
        return number / factor;
    }
};

class ReplaceButton : public Button
{
public:
    int a = 0;
    int b = 0;
    explicit ReplaceButton(int a, int b) : a(a), b(b) {}
    int execute(int number) const override
    {
        string str = to_string(number);
        ranges::replace(str, static_cast<char>(a + '0'), static_cast<char>(b + '0'));
        return stoi(str);
    }
};

class OctButton : public Button
{
public:
    int execute(int number) const override
    {
        int octal = 0;
        int place = 1;
        while (number > 0)
        {
            int remainder = number % 8;
            number /= 8;
            octal += place * remainder;
            place *= 10;
        }
        return octal;
    }
};

vector<unique_ptr<Button>> parse_buttons(const string &input)
{
    regex token_re(R"(\[([^\]]+)\])");
    regex range_re(R"(^(\d+)->(\d+)$)");
    regex op_re(R"(^([*/])(\d+)$)");
    regex num_re(R"(^(\d+)$)");

    vector<unique_ptr<Button>> buttons;
    smatch match;
    smatch sub;

    auto search_start = input.cbegin();
    while (regex_search(search_start, input.cend(), match, token_re))
    {
        string inner = match[1].str();

        if (regex_match(inner, sub, range_re))
        {
            int a = stoi(sub[1].str());
            int b = stoi(sub[2].str());
            buttons.push_back(make_unique<ReplaceButton>(a, b));
        }
        else if (regex_match(inner, sub, op_re))
        {
            int val = stoi(sub[2].str());
            if (sub[1].str() == "*")
            {
                buttons.push_back(make_unique<MulButton>(val));
            }
            else
            {
                buttons.push_back(make_unique<DelButton>(val));
            }
        }
        else if (regex_match(inner, sub, num_re))
        {
            int val = stoi(sub[1].str());
            buttons.push_back(make_unique<AddButton>(val));
        }
        else if (inner == "bksp")
        {
            buttons.push_back(make_unique<DelButton>(10));
        }
        else if (inner == "oct")
        {
            buttons.push_back(make_unique<OctButton>());
        }

        search_start = match.suffix().first;
    }

    return buttons;
}

unordered_set<int> reachable_up_to_three_presses(const vector<unique_ptr<Button>> &buttons)
{
    unordered_set<int> results;
    size_t n = buttons.size();

    for (size_t i = 0; i <= n; ++i)
    {
        for (size_t j = 0; j <= n; ++j)
        {
            for (size_t k = 0; k <= n; ++k)
            {
                int number = 0;
                if (i != n)
                    number = buttons[i]->execute(number);
                if (j != n)
                    number = buttons[j]->execute(number);
                if (k != n)
                    number = buttons[k]->execute(number);

                results.insert(number);
            }
        }
    }

    return results;
}

unordered_set<int> reachable_with_limit(const vector<unique_ptr<Button>> &buttons, int max_value)
{
    unordered_set<int> results;
    queue<int> to_explore;

    results.insert(0);
    to_explore.push(0);

    while (!to_explore.empty())
    {
        int current = to_explore.front();
        to_explore.pop();

        for (const auto &button : buttons)
        {
            int next_val = button->execute(current);
            if (next_val > max_value)
            {
                next_val = current;
            }
            if (!results.contains(next_val))
            {
                results.insert(next_val);
                to_explore.push(next_val);
            }
        }
    }

    return results;
}

int report_results(const unordered_set<int> &results)
{
    int sum = 0;
    for (int res : results)
    {
        sum += res;
    }
    println("Sum of possibles numbers: {}", sum);
    return sum;
}

int main()
{
    string input = read_all("data/day5.txt");
    vector<unique_ptr<Button>> buttons = parse_buttons(input);

    println("Created {} buttons!", buttons.size());

    unordered_set<int> part1 = reachable_up_to_three_presses(buttons);
    report_results(part1);

    unordered_set<int> part2 = reachable_with_limit(buttons, 9999);
    report_results(part2);

    return 0;
}
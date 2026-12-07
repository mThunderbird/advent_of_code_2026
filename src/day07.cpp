#include "util.h"
#include <Eigen/Dense>
#include <charconv>
#include <cmath>
#include <ranges>
#include <unordered_map>

using namespace std;

pair<int, int> parse_coordinates(const string_view &sv) {
    auto vec = sv 
        | views::split(',') 
        | views::transform([](const auto &rng) {
            auto first = ranges::data(rng);
            auto last = first + ranges::size(rng);
            if (*first == '+')
                ++first;

            int value;
            from_chars(first, last, value);
            return value; 
        }) 
        | ranges::to<vector<int>>();
        
    return make_pair(vec[0], vec[1]);
}

vector<vector<string_view>> parse_instructions(const vector<string> &lines) {
    vector<vector<string_view>> instructions;

    for (const string &line : lines) {
        auto parts = line 
            | views::split(' ') 
            | views::transform([](const auto &rng) { 
                return string_view(ranges::data(rng), ranges::data(rng) + ranges::size(rng)); 
            }) 
            | ranges::to<vector<string_view>>();
        
        instructions.push_back(parts);
    }
    return instructions;
}

// It is just a linear system of equations like this one:
//            A   B   C   D   E   G   H  SHOVEL   F          x        y
// A at       1   0   0   0   0   0   0    0     0     10606    13707
// B from A  -1   1   0   0   0   0   0    0     0        17     -161
// C from D   0   0   1  -1   0   0   0    0     0       -91       60
// E at       0   0   0   0   1   0   0    0     0     10379    13888
// G from H   0   0   0   0   0   1  -1    0     0         0        0
// SHOVEL     0   0  -1   0   0   0   0    2    -1         0        0
// F at       0   0   0   0   0   0   0    0     1      9960    13817
// D between  0  -1   0   2  -1   0   0    0     0         0        0

int main()
{
    vector<string> lines = read_lines("data/day7.txt");
    vector<vector<string_view>> instructions = parse_instructions(lines);

    unordered_map<string_view, int> column;
    auto index = [&](string_view name)
    {
        auto [it, inserted] = column.emplace(name, (int)column.size());
        return it->second;
    };

    vector<tuple<int, int, double>> terms;
    vector<double> bx, by;
    auto add = [&](int row, string_view name, double coeff)
    {
        terms.emplace_back(row, index(name), coeff);
    };

    for (const auto &line : instructions)
    {
        for (int j = 0; j < (int)line.size(); ++j)
        {
            if (line[j] == "at")
            {
                int row = (int)bx.size();
                auto [x, y] = parse_coordinates(line[j + 1]);
                add(row, line[0], 1);
                bx.push_back(x);
                by.push_back(y);
                break;
            }
            if (line[j] == "between")
            {
                int row = (int)bx.size();
                add(row, line[0], 2);
                add(row, line[j + 1], -1);
                add(row, line[j + 3], -1);
                bx.push_back(0);
                by.push_back(0);
                break;
            }
            if (line[j] == "from")
            {
                int row = (int)bx.size();
                auto [dx, dy] = parse_coordinates(line[j - 1]);
                add(row, line[0], 1);
                add(row, line[j + 1], -1);
                bx.push_back(dx);
                by.push_back(dy);
                break;
            }
        }
    }

    int variables = (int)column.size();
    int equations = (int)bx.size();
    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(equations, variables);
    Eigen::MatrixXd B(equations, 2);
    for (auto [row, col, coeff] : terms)
        A(row, col) += coeff;
    for (int row = 0; row < equations; ++row)
    {
        B(row, 0) = bx[row];
        B(row, 1) = by[row];
    }

    Eigen::MatrixXd solution = A.completeOrthogonalDecomposition().solve(B);

    auto show = [&](string_view name)
    {
        int col = column.at(name);
        println("{}: ({}, {})", name, llround(solution(col, 0)), llround(solution(col, 1)));
    };
    show("SHOVEL");
    show("X");
    return 0;
}
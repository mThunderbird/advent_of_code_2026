#include "util.h"
#include <cassert>
#include <ranges>
#include <unordered_map>
#include <functional>
#include <stack>

using namespace std;

int hash_key(const string_view &key)
{
    return static_cast<int>(hash<string_view>{}(key));
}

pair<int, int> parse_coordinates(const string_view &sv)
{
    auto vec = sv | views::split(',') | views::transform([](const auto &rng)
                                                         {
            auto first = ranges::data(rng);
            auto last = first + ranges::size(rng);
            if(*first == '+')
                ++first;

            int value;
            from_chars(first, last, value);
            return value; }) |
               ranges::to<vector<int>>();
    return make_pair(vec[0], vec[1]);
}

unordered_map<int, vector<vector<string_view>>> parse_instructions(const vector<string> &lines)
{
    unordered_map<int, vector<vector<string_view>>> instructions;

    for (const string &line : lines)
    {
        auto parts = line | views::split(' ') | views::transform([](const auto &rng)
                                                                 { return string_view(ranges::data(rng), ranges::data(rng) + ranges::size(rng)); }) |
                     ranges::to<vector<string_view>>();

        int key = hash_key(parts[0]);
        instructions[key].push_back(parts);
    }

    return instructions;
}

pair<int, int> find_symbol(const unordered_map<int, vector<vector<string_view>>> &instr_map, const string &symbol)
{
    int SHOVEL = hash_key(symbol);
    stack<int> st;
    unordered_map<int, pair<int, int>> coord_map;

    st.push(SHOVEL);
    while (!st.empty())
    {

        int curr = st.top();
        if (coord_map.contains(curr))
        {
            st.pop();
            continue;
        }

        for (const vector<string_view> &instr : instr_map.at(curr))
        {
            for (int i = 1; i < instr.size(); i++)
            {
                if (instr[i] == "at")
                {
                    // The i+1 token is the coordinates

                    // curr is now determined
                    coord_map[curr] = parse_coordinates(instr[i + 1]);
                    st.pop();

                    break;
                }
                else if (instr[i] == "between")
                {
                    // the i+1 and i+3 tokens are the 2 dependencies

                    int dep1 = hash_key(instr[i + 1]);
                    int dep2 = hash_key(instr[i + 3]);
                    int is_determined = true;
                    if (coord_map.contains(dep1) == false)
                    {
                        st.push(dep1);
                        is_determined = false;
                    }
                    if (coord_map.contains(dep2) == false)
                    {
                        st.push(dep2);
                        is_determined = false;
                    }

                    if (is_determined)
                    {
                        // Both dependencies are known so the coordinates of curr can be computed
                        auto &[x1, y1] = coord_map[dep1];
                        auto &[x2, y2] = coord_map[dep2];

                        coord_map[curr] = make_pair((x1 + x2) / 2, (y1 + y2) / 2);

                        st.pop();
                    }

                    break;
                }
                else if (instr[i] == "from")
                {
                    // the i-1 token is the transformation and the i+1 token is the dependency

                    int dep = hash_key(instr[i + 1]);
                    if (coord_map.contains(dep) == false)
                    {
                        st.push(dep);
                    }
                    else
                    {
                        const auto &[dx, dy] = parse_coordinates(instr[i - 1]);
                        const auto &[x, y] = coord_map[dep];
                        coord_map[curr] = make_pair(x + dx, y + dy);

                        st.pop();
                    }

                    break;
                }
            }
        }
    }

    return coord_map[SHOVEL];
}


int main()
{

    const vector<string> lines = read_lines("data/day7.txt");
    const auto instr_map = parse_instructions(lines);

    const auto &[x, y] = find_symbol(instr_map, "SHOVEL");
    println("The shovel is at [{}, {}]", x, y);

    // And of course the name "quantum uncertainty" suggest it doesn't work for X
    // HAHAHAHA



    return 0;
}
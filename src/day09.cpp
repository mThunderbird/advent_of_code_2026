#include <unordered_map>

#include "util.h"

using namespace std;

const int Up = 1, Right = 2, Down = 4, Left = 8;
const tuple<int, int, int> sides[] = {{-1, 0, Up}, {1, 0, Down}, {0, -1, Left}, {0, 1, Right}};
const string traces = "|-F7LJ";

int opposite(int bit)
{
    switch (bit)
    {
    case Up:
        return Down;
    case Right:
        return Left;
    case Down:
        return Up;
    case Left:
        return Right;
    }
    return 0;
}

int connections(char tile)
{
    switch (tile)
    {
    case '|':
        return Up | Down;
    case '-':
        return Left | Right;
    case 'F':
        return Right | Down;
    case '7':
        return Left | Down;
    case 'L':
        return Up | Right;
    case 'J':
        return Up | Left;
    }
    return 0;
}

bool fits(char s, int required, int blocked)
{
    int cons = connections(s);
    return (cons & required) == required && (cons & blocked) == 0;
}

long long calculate_price(const vector<string> &grid)
{
    unordered_map<char, long long> prices = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};

    long long total_price = 0;
    for (int i = 0; i < grid.size(); ++i)
    {
        for (int j = 0; j < grid[0].size(); ++j)
        {
            if (prices.contains(grid[i][j]))
            {
                total_price += prices[grid[i][j]] * (1 + i + 1000 * j);
            }
        }
    }

    return total_price;
}

int early_loop_block(const vector<string> &grid, int si, int sj, int required, int total_traces)
{
    if (required == 0)
        return 0;

    int step = required & -required;

    int traces = 0;
    int i = si, j = sj;

    while (traces < total_traces)
    {
        for (auto [di, dj, bit] : sides)
        {
            if (step == bit)
            {
                i += di;
                j += dj;
                traces += 1;
                break;
            }
        }

        if (grid[i][j] == '.')
        {
            if (traces + 1 == total_traces)
            {
                return 0;
            }

            for (auto [di, dj, bit] : sides)
            {
                if (si + di == i && sj + dj == j)
                {
                    return bit;
                }
            }

            return 0;
        }

        int nconns = connections(grid[i][j]);
        step = nconns ^ opposite(step);
    }

    return 0;
}

pair<int, int> required_and_blocked(const vector<string> &grid, int i, int j)
{
    int required = 0, blocked = 0;
    for (auto [di, dj, bit] : sides)
    {
        int ni = i + di;
        int nj = j + dj;
        if (ni < 0 || nj < 0 || ni >= grid.size() || nj >= grid[0].size() ||
            grid[ni][nj] == '#')
        {
            blocked |= bit;
            continue;
        }
        char neighbour = grid[ni][nj];
        if (neighbour == '.')
            continue;

        if (connections(neighbour) & opposite(bit))
        {
            required |= bit;
        }
        else
        {
            blocked |= bit;
        }
    }
    return {required, blocked};
}

void deduce_part1(vector<string> &grid)
{
    while (true)
    {
        bool has_anything_changed = false;
        for (int i = 0; i < grid.size(); ++i)
        {
            for (int j = 0; j < grid[0].size(); ++j)
            {
                if (grid[i][j] != '.')
                {
                    continue;
                }
                auto [required, blocked] = required_and_blocked(grid, i, j);

                vector<char> candidates;
                for (char s : traces)
                {
                    if (fits(s, required, blocked))
                        candidates.push_back(s);
                }
                if (candidates.size() == 1)
                {
                    grid[i][j] = candidates[0];
                    has_anything_changed = true;
                }
            }
        }

        if (has_anything_changed == false)
        {
            break;
        }
    }
}

void deduce_part2(vector<string> &grid)
{
    int total_traces = 0;
    for (const auto &line : grid)
        for (char c : line)
            if (c != '#')
                total_traces += 1;

    while (true)
    {
        bool has_anything_changed = false;
        for (int i = 0; i < grid.size(); ++i)
        {
            for (int j = 0; j < grid[0].size(); ++j)
            {
                if (grid[i][j] != '.')
                {
                    continue;
                }
                auto [required, blocked] = required_and_blocked(grid, i, j);
                blocked |= early_loop_block(grid, i, j, required, total_traces);

                vector<char> candidates;
                for (char s : traces)
                {
                    if (fits(s, required, blocked))
                        candidates.push_back(s);
                }
                if (candidates.size() == 1)
                {
                    grid[i][j] = candidates[0];
                    has_anything_changed = true;
                }
            }
        }

        if (has_anything_changed == false)
        {
            break;
        }
    }
}

int main()
{
    vector<string> grid = read_lines("data/day9.txt");

    deduce_part1(grid);
    println("The partial reconstruction price is: {}", calculate_price(grid));
    deduce_part2(grid);
    println("The full reconstruction price is: {}.", calculate_price(grid));

    return 0;
}
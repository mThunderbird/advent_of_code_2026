#include "util.h"
#include <unordered_map>
#include <unordered_set>
#include <ranges>
#include <cmath>
#include <queue>
#include <list>

using namespace std;

unordered_map<int, unordered_set<int>> parse_graph(string filename)
{
    vector<string> lines = read_lines(filename);
    unordered_map<int, unordered_set<int>> graph;

    for (const string &line : lines)
    {
        auto parts = line | views::split('-') | views::transform([](const auto &rng)
                                                                 { return string(ranges::data(rng), ranges::size(rng)); }) |
                     ranges::to<vector<string>>();
        auto neighbours = parts[1] | views::split(',') | views::transform([](const auto &rng)
                                                                          { return string(ranges::data(rng), ranges::size(rng)); }) |
                          ranges::to<vector<string>>();

        int id = stoi(parts[0]);

        for (const string &neighbour : neighbours)
        {
            int n_id = stoi(neighbour);
            graph[id].insert(n_id);
            graph[n_id].insert(id);
        }
    }

    return graph;
}

int fast_middle_element(unordered_map<int, unordered_set<int>> &graph)
{
    while (graph.size() > 1)
    {
        auto to_remove = graph | views::filter([](const auto &entry)
                                               { return entry.second.size() <= 2; }) |
                         views::transform([](const auto &entry)
                                          { return entry.first; }) |
                         ranges::to<vector<int>>();

        for (const auto &id : to_remove)
        {
            for (const auto &neighbour : graph[id])
            {
                graph[neighbour].erase(id);
            }
            graph.erase(id);
        }
    }

    return (*graph.begin()).first;
}

pair<unordered_map<int, pair<int, int>>, vector<vector<int>>> reconstruct_coordinates(unordered_map<int, unordered_set<int>> &graph)
{

    int n = static_cast<int>(sqrt(static_cast<float>(graph.size())));

    unordered_map<int, pair<int, int>> node_coordinates;
    vector<vector<int>> grid(n, vector<int>(n, -1));

    queue<int> to_place;
    vector<pair<int, int>> to_fill;

    for (const auto &[k, v] : graph)
    {
        if (v.size() == 2)
        {
            to_place.push(k);
            break;
        }
    }
    to_fill.push_back(make_pair(0, 0));

    while (to_place.empty() == false)
    {
        int node = to_place.front();
        to_place.pop();

        for (const auto &pos : to_fill)
        {
            auto [y, x] = pos;

            bool can_place = true;
            // Check if each placed neighbour of this node is adjacent to the candidate position
            for (const auto &neighbour : graph[node])
            {
                if (node_coordinates.contains(neighbour))
                {
                    auto [ny, nx] = node_coordinates[neighbour];

                    if (((y == ny && abs(x - nx) == 1) || (x == nx && abs(y - ny) == 1)) == false)
                    {
                        can_place = false;
                        break;
                    }
                }
            }

            if (can_place)
            {
                // candidate position is valid so we assign it
                node_coordinates[node] = make_pair(y, x);
                grid[x][y] = node;
                to_fill = to_fill 
                        | views::filter([pos](const auto &x) { return x != pos; }) 
                        | ranges::to<vector<pair<int, int>>>();

                for (const auto &neighbour : graph[node])
                {
                    if (node_coordinates.contains(neighbour) == false)
                    {
                        to_place.push(neighbour);
                    }
                }

                if (x + 1 < n && grid[x+1][y] == -1)
                    to_fill.push_back(make_pair(y, x + 1));
                if (y + 1 < n && grid[x][y+1] == -1)
                    to_fill.push_back(make_pair(y + 1, x));

                break;
            }
        }
    }

    return make_pair(node_coordinates, grid);
}

int main()
{
    string input = "data/day6.txt";

    unordered_map<int, unordered_set<int>> graph = parse_graph(input);
    println("The last remaining node is the middle one and it is [{}]", fast_middle_element(graph));

    graph = parse_graph(input);
    auto [coord_map, grid] = reconstruct_coordinates(graph);

    println("The coordinates of the important lights are [1: ({}, {})], [2: ({}, {})], [3: ({}, {})], and [2026: ({}, {})]",
            coord_map[1].first, coord_map[1].second, coord_map[2].first, coord_map[2].second, coord_map[3].first, coord_map[3].second, coord_map[2026].first, coord_map[2026].second);

    return 0;
}
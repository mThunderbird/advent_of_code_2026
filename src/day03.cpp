#include "util.h"

using namespace std;


int count_squares(const vector<string>& grid) {
    int rows = grid.size();
    int cols = grid[0].size();
    int count = 0;
    for(int i = 0; i < rows; i ++) {
        for(int j = 0; j < cols; j ++) {
            if(grid[i][j] != '#') {
                continue;
            }
            for(int k = 1; k <= min(i, j); k ++) {
                if(grid[i-k][j] == '#' && grid[i][j-k] == '#' && grid[i-k][j-k] == '#') {
                    count ++;
                }
            }
        }
    }

    return count;

    // This is O(n^3)
}

int count_squares_rotated(const vector<string>& grid) {
    int rows = grid.size();
    int cols = grid[0].size();
    int count = 0;
    
    vector<pair<int, int>> squares;
    for(int i = 0; i < rows; i ++) {
        for(int j = 0; j < cols; j ++) {
            if(grid[i][j] == '#') {
                squares.push_back(make_pair(i, j));
            }
        }
    }

    for(int i = 0; i < squares.size(); i ++) {
        for(int j = i + 1; j < squares.size(); j ++) {
            if(squares[i].second >= squares[j].second) {
                continue;
            }

            const auto& A = squares[i];
            const auto& B = squares[j];
            int dj = B.second - A.second; // always >= 0
            int di = B.first - A.first; // always > 0
            
            int left_j = A.second - di;
            int left_i = A.first + dj;

            int bottom_j = left_j + dj;
            int bottom_i = left_i + di;

            if(left_i >= 0 && left_i < rows && left_j >= 0 && left_j < cols && grid[left_i][left_j] == '#' &&
                bottom_i >= 0 && bottom_i < rows && bottom_j >= 0 && bottom_j < cols && grid[bottom_i][bottom_j] == '#') {
                count ++;
            }
        }
    }

    return count;
}

int main() {
 
    vector<string> lines = read_lines("data/day3.txt");
    int count = count_squares(lines);
    int count_with_rotations = count_squares_rotated(lines);

    println("Sample count of squares is {}", count);
    println("Sample count of squares with rotations is {}", count_with_rotations);

    return 0;
}
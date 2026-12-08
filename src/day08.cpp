#include "util.h"

using namespace std;

char find_symbol_of_password(const string &seed, long long idx) {
    if(idx < seed.size()) {
        return seed[idx];
    }

    long long size = seed.size();
    long long step = 0;
    while(idx >= size) {
        step += 1;
        size += step;
    }

    long long offset = (size - 1) - idx;
    long long old_idx = (step - 1) + offset;

    return find_symbol_of_password(seed, old_idx);
}

void find_password_optimized(const string &seed, long long start, long long len) {

    string result;
    result.reserve(len);
    for(long long i = start - 1; i < start - 1 + len; ++i) {
        result += find_symbol_of_password(seed, i);
    }
    println("The password is: {}", result);

    return;
}

int main() {


    vector<string> lines = read_lines("data/day8.txt");

    const string seed = string(lines[0].begin() + lines[0].find(": ") + 2, lines[0].end());
    const long long start = stoll(string(lines[1].begin() + lines[1].find(": ") + 2, lines[1].end()));
    const long long len = stoll(string(lines[2].begin() + lines[2].find(": ") + 2, lines[2].end()));
    
    find_password_optimized(seed, start, len);
    find_password_optimized(seed, start + 100000000000000, len);

    return 0;
}
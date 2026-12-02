#include "util.h"
#include <unordered_map>

std::vector<int> to_codes(std::string program) {
    std::unordered_map<char, int> letterCodeMap {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    std::vector<int> codes(program.size());
    for(int i = 0; i < program.size(); i ++) {
        codes[i] = letterCodeMap[program[i]] - letterCodeMap['r'];
    }
    return codes;
}

std::string to_letters(std::vector<int> program) {
    std::vector<char> letters(program.size());
    std::vector<char> codeLetterMap {'r', 'o', 'y', 'g', 'b', 'v'};

    for(int i = 0; i < program.size(); i ++) {
        letters[i] = codeLetterMap[program[i]];
    }

    return std::string(letters.begin(), letters.end());
}

int position_after_program(std::vector<int> program) {
    int position = 0;
    for(int code : program) {        
        position += 1;
        while(position % 6 != code)
            position ++;
    }
    return position;
}

std::vector<int> optimize_program(std::vector<int> program) {
    std::unordered_map<int, int> freq;
    std::vector<int> optimized_program(program.size());
    int p = 0;

    for(int code : program) {
        freq[code] += 1;
    }

    int current = 0;
    while(true) {
        bool should_continue = false;
        for(const auto& pair : freq) {
            if(pair.second > 0) {
                should_continue = true;
                break;
            }
        }
        if(should_continue == false)
            break;
        
        int selected = current;
        for(int i = 1; i <= 6; i ++) {
            if(freq[(current + i) % 6] > 0) {
                selected = (current + i) % 6;
            }
        }

        for(int i = 0; i < freq[selected]; i ++) {
            optimized_program[p] = selected;
            p++;
        }

        freq[selected] = 0;
    }

    return optimized_program;
}

int main() {

    std::string input = read_all("data/day2.txt");
    // std::string input = "roygbvroygbvroygbv";

    std::vector<int> program = to_codes(input);
    int position = position_after_program(program);

    std::println("Part 1: Position after program: {} with program {}", 
        position, to_letters(program));

    std::vector<int> optimized_program = optimize_program(program);
    int optimized_position = position_after_program(optimized_program);

    std::println("Part 2: Position after optimized program {} with optimized program {}", 
        optimized_position, to_letters(optimized_program));

    return 0;
}
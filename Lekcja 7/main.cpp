#include <iostream>
#include <vector>
#include <string>
#include <cassert>
#include "onp.hpp"

int main() {
    // (2 + 3) * 6 = 30
    std::vector<std::string> input1 { "2", "3", "+", "6", "*" };
    assert(onp(input1) == 30);

    // 6 / 2 = 3
    std::vector<std::string> input2 { "6", "2", "/" };
    assert(onp(input2) == 3);

    // -6 / +2 = -3
    std::vector<std::string> input3 { "-6", "+2", "/" };
    assert(onp(input3) == -3);

    // +4 - (-2) = 6
    std::vector<std::string> input4 { "+4", "-2", "-" };
    assert(onp(input4) == 6);

    // Pojedyncza liczba
    std::vector<std::string> input5 { "42" };
    assert(onp(input5) == 42);

    // Bardziej zlozone wyrazenie: ((15 / (7 - (1 + 1))) * 3) - (2 + (1 + 1)) = 5
    std::vector<std::string> input6 { "15", "7", "1", "1", "+", "-", "/", "3", "*", "2", "1", "1", "+", "+", "-" };
    assert(onp(input6) == 5);

    std::cout << "Wszystkie testy ONP zakonczone powodzeniem!\n";
    return 0;
}
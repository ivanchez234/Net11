#include <iostream>
#include "extended_array.h"

int main() {
    ExtArray<int> empty_array({});
    std::cout << "Mean: " << empty_array.mean() << std::endl; 
    std::cout << "Median: " << empty_array.median() << std::endl; 
    auto mode_result_empty = empty_array.mode();
    std::cout << "Mode: (" << mode_result_empty.first << ", " << mode_result_empty.second << ")" << std::endl; 
    return 0;
}
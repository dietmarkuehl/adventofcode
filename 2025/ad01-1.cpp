#include <iostream>

int main() {
    char dir{};
    int steps{};
    int current{50};
    int count{};
    while (std::cin >> dir >> steps) {
        if (dir == 'L') {
            current -= steps;
            while (current < 0) {
                current += 100;
            }
        }
        else {
            current += steps;
            while (99 < current) {
                current -= 100;
            }
        }
        if (current == 0) {
            ++count;
        }

    }
    std::cout << count << "\n";
}

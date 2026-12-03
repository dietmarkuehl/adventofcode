#include <iostream>

int main() {
    char dir{};
    int steps{};
    int current{50};
    int count{};
    while (std::cin >> dir >> steps) {
        count += steps / 100;
        steps = steps % 100;
        int prev = current;
        if (dir == 'L') {
            if (current - steps <= 0 && prev != 0)
                ++count;
            current -= steps;
            if (current < 0)
                current += 100;
        }
        else {
            current += steps;
            if (99 < current) {
                current -= 100;
                ++count;
            }
        }
    }
    std::cout << count << "\n";
}

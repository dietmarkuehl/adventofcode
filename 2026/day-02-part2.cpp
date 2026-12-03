#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>

int main(int ac, char* av[]) {
    std::string      colors("roygbv");
    std::string_view waypoints("roygbvroygbv");

    std::unordered_map<char, std::size_t> counts;
    for (char c; std::cin >> c; ) {
        ++counts[c];
    }

    std::size_t distance{colors.size()};
    char current{'r'};
    while (counts[current]--) {
        if (counts[current]) {
            distance += colors.size();
        }
        else {
            auto start = std::find(waypoints.begin(), waypoints.end(), current);
            if (start != waypoints.end()) {
                auto next = start + colors.size();
                while (next != start && counts[*next] == 0u) {
                    --next;
                }
                if (start == next) {
                    break;
                }
                distance += std::distance(start, next);
                current = *next;
            }
        }
    }
    std::cout << distance << "\n";
}

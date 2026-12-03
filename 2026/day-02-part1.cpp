#include <iostream>
#include <string_view>

int main(int ac, char* av[]) {
    std::string_view waypoints("roygbvroygbv");

    std::size_t distance{};
    char current{'r'};
    for (char c; std::cin >> c; ) {
        auto start = std::find(waypoints.begin(), waypoints.end(), current);
        if (start != waypoints.end()) {
            auto next  = std::find(start + 1, waypoints.end(), c);
            std::cout << "c=" << c << " dist=" << std::distance(start, next) << "\n";
            distance += std::distance(start, next);
            current = c;
        }
    }
    std::cout << distance << "\n";
}

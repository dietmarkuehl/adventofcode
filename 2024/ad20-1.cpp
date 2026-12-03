#include <algorithm>
#include <iostream>
#include <sstream>
#include <iterator>
#include <string>
#include <unordered_map>
#include <map>
#include <vector>

struct dir { int x; int y; };
dir dirs[]{ { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
struct pos { int x; int y; int len{}; };

std::size_t traverse(auto const& map, auto sx, auto sy) {
    std::vector<std::vector<int>> flags(map.size(), std::vector<int>(map[0].size()));
    std::queue<pos> q;
    q.emplace(sx, sy);
    flags[sy][sx] = 1;
    while (!q.empty()) {
        auto[x, y, len] = q.front();
        q.pop();
        for (auto[dx, dy]: dirs) {
            auto tx = x + dx;
            auto ty = y + dy;
            if (map[ty][tx] == 'E') {
                return len + 1;
            }
            if (map[ty][tx] == '.' && flags[ty][tx] == 0) {
                q.emplace(tx, ty, len + 1);
                flags[ty][tx] = 1;
            }
        }
    }
    return 0;
}

int main() {
    std::vector<std::string> map(std::istream_iterator<std::string>(std::cin), {});
    auto yit(std::find_if(map.begin(), map.end(), [](auto const& l){ return l.find('S') != std::string::npos; }));
    auto xit(std::find(yit->begin(), yit->end(), 'S'));
    auto sx(xit - yit->begin());
    auto sy(yit - map.begin());
    auto len = traverse(map, sx, sy);

    std::size_t count{};
    for (std::size_t y{1}; y < map.size() - 1u; ++y) {
        for (std::size_t x{1}; x < map[0].size() - 1u; ++x) {
            if (map[y][x] == '#') {
                map[y][x] = '.';
                auto l = traverse(map, sx, sy);
                if (l < len) {
                    if (100 <= len - l) {
                        ++count;
                    }
                }
                map[y][x] = '#';
            }
        }
    }

    std::cout << count << "\n";
}

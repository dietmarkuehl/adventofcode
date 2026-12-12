#include <iostream>
#include <sstream>
#include <functional>
#include <unordered_map>

int main() {
    std::cout << std::unitbuf;
    using fun = std::function<std::pair<int, int>()>;
    using map = std::unordered_map<std::string, fun>;
    map names;
    auto lookup{[&names](auto n){
        auto it{names.find(n)};
        if (it == names.end()) {
            std::cout << "name='" << n << "' not found\n";
        }
        auto[x, y] = it->second();
        it->second = [x, y]{ return std::pair(x, y); };
        return std::pair(x, y);
    }};
    for (std::string line; std::getline(std::cin, line); ) {
        line.erase(std::remove(line.begin(), line.end(), '+'), line.end());
        std::istringstream lin(line);
        std::string name, dummy;
        char cdummy;
        lin >> name >> dummy;
        if (!lin) {
            std::cout << "FAILED to ready name/dummy from '" << line << "'\n";
        }
        if (line.npos != line.find(" from ")) {
            int x{}, y{};
            std::string ref;
            if (lin >> x >> cdummy >> y >> dummy >> ref) {
                names[name] = [&lookup, x, y, ref]{
                    auto[x0, y0] = lookup(ref);
                    return std::pair(x0 + x, y0 + y);
                };
            }
            else {
                std::cout << "FAILED to read '" << line << "'\n";
            }
        }
        else if (line.npos != line.find(" between ")) {
            std::string ref1, ref2;
            if (lin >> dummy >> ref1 >> dummy >> ref2) {
                names[name] = [&lookup, ref1, ref2]{
                    auto[x1, y1] = lookup(ref1);
                    auto[x2, y2] = lookup(ref2);
                    return std::pair((x1 + x2) / 2, (y1 + y2) / 2);
                };
            }
            else {
                std::cout << "FAILED to read '" << line << "'\n";
            }
        }
        else if (line.npos != line.find(" at ")) {
            int x, y; 
            if (lin >> dummy >> x >> cdummy >> y) {
                names[name] = [x, y]() {
                    return std::pair(x, y);
                };
            }
            else {
                std::cout << "FAILED to read '" << line << "'\n";
            }
        }
        else {
            std::cout << "unknown format: '" << line << "\n";
        }
    }
    auto[x, y] = lookup("SHOVEL");
    std::cout << "(" << x << ", " << y << ")\n";
}
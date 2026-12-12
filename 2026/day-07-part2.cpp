#include <iostream>
#include <sstream>
#include <functional>
#include <unordered_map>
#include <cstdlib>
#include <vector>
#include <set>
#include <map>
#include <tuple>
#include <algorithm>
#include <array>
#include <utility>
#include <fstream>

int main() {
    std::cout << std::unitbuf;
    using fun = std::function<std::pair<int, int>()>;
    using map = std::unordered_map<std::string, fun>;
    map names;
    auto lookup{[&names](auto n){
        auto it{names.find(n)};
        if (it == names.end()) {
            //std::cout << "name='" << n << "' not found\n";
            throw 0;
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
    std::vector<std::string> remove;
    for (auto const& n: names) {
        try { n.second(); } catch (...) { remove.push_back(n.first); }
    }
    for (auto n: remove) {
        names.erase(names.find(n));
    }
    std::cout << names.size() << "\n";
    std::ofstream out("day-07.html");
    out << "<html><head><title>Day 07</title><script>\n";
    out << "function draw() {\n"
        << "var c = document.getElementById(\"canvas\");\n"
        << "var ctx = c.getContext(\"2d\");\n";
    int xmax{}, ymax{}, xmin{10000000}, ymin{10000000};
    for (auto const& n: names) {
        auto[x, y] = n.second();
        xmax = std::max(x, xmax);
        ymax = std::max(y, ymax);
        ymin = std::min(y, ymin);
        xmin = std::min(x, xmin);
    }
    std::cout << "(" << xmin << ", " << ymin << ")x(" << xmax << ", " << ymax << ")\n";
    std::cout << "(" << (xmax - xmin) << ", " << (ymax - ymin) << ")\n";
    int size{400};
    double scale = double(size) / std::max(xmax - xmin, ymax - ymin);
    std::cout << "scale: " << scale << "\n";
    auto line{[&out, scale, xmin, ymin](int x0, int y0, int x1, int y1){
        out << "ctx.moveTo(" << ((x0 - xmin) * scale + 10) << ", " << ((y0 - ymin) * scale + 10) << ");"
            << "ctx.lineTo(" << ((x1 - xmin) * scale + 10) << ", " << ((y1 - ymin) * scale + 10) << ");"
            << "ctx.stroke();\n";
    }};

    using point = std::array<int, 2>;
    std::map<std::pair<int, int>, std::array<point, 2>> mps;
    for (auto const& n1: names) {
        auto[x1, y1] = n1.second();
        for (auto const& n2: names) {
            auto[x2, y2] = n2.second();
            line(x1, y1, x2, y2);
            if (true) { // (std::abs(x1 - x2) == std::abs(y1 - y2)) {
                std::pair mp{(x1 + x2) / 2, (y1 + y2) / 2};
                std::array<point, 2> arr{point{x1, y1}, point{x2, y2}};
                //std::sort(arr[0].begin(), arr[0].end());
                //std::sort(arr[1].begin(), arr[1].end());
                std::sort(arr.begin(), arr.end());
                auto res = mps.insert({mp, arr});
                if (!res.second && (res.first->second != arr)) {
                    auto[mx, my] = mp;
                    auto[px1, py1] = res.first->second[0];
                    auto[px2, py2] = res.first->second[1];
                    auto[ax1, ay1] = arr[0];
                    auto[ax2, ay2] = arr[1];
                    //if (x1 == px2 && y1 == py2)
                    {
                        //std::cout << "(" << px1 << ", " << py1 << ")x(" << px2 << ", " << py2 << ")->"
                        //          << "(" << (px1 - px2) << ", " << (py1 - py2) << ")\n";
                        //std::cout << "(" << ax1 << ", " << ay1 << ")x(" << ax2 << ", " << ay2 << ")->"
                        //    "(" << (ax1 - ax2) << ", " << (ay1 - ay2) << ")\n";
                        //std::cout << "(" << mx << ", " << my << ")\n";
                    }
                }
            }
        }
    }
    out << "}\n</script></head><body onload='draw()'>\n";
    out << "<h1>Day 07</h1>\n"
        << "<canvas id='canvas' width='" << (size + 20) << "' height='" << (size + 20) << "'/>\n"
        << "</body></html>\n";

}
#include <iostream>
#include <string>

int main() {
    std::size_t cost{};
    auto question{[](auto c){ return c != '?'; }};
    auto rev{[](auto it){ return std::reverse_iterator<decltype(it)>{it}; }};
    std::string line;
    for (std::string l; std::getline(std::cin, l); ) {
        line += l;
    }

    {
        auto first = std::find_if(line.begin(), line.end(), question);
        auto last  = std::find_if(rev(line.end()), rev(first), question).base();
        std::string s(first, last);
        if (s.size() < 2u) {
            cost += 1;
        }
        else {
            std::string tmp;
            auto check{[&](auto size){
                for (decltype(size) i{}; i != size; ++i) {
                    tmp.clear();
                    for (auto j{i}; j < s.size(); j += size) {
                        tmp.push_back(s[j]);
                    }
                    tmp.erase(std::remove(tmp.begin(), tmp.end(), '?'), tmp.end());
                    tmp.erase(std::unique(tmp.begin(), tmp.end()), tmp.end());
                    if (1 < tmp.size()) {
                        return false;
                    }
                }
                return true;
            }};
            std::size_t size{};
            for (auto it{s.begin() + 1}; ; it = std::find_if(it + 1, s.end(),
                     [&](auto c){ return c == '?' || c == s.front(); })) {
                size = std::distance(s.begin(), it);
                if (check(size)) {
                    cost += size;
                    break;
                }
                if (it == s.end()) {
                    break;
                }
            }
            std::cout << "line='" << line << "' -> '" << s << "' -> " << size << "\n";
        }
    }
    std::cout << cost << "\n";
}

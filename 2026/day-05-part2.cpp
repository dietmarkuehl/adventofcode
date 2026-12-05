#include <functional>
#include <iostream>
#include <numeric>
#include <set>
#include <stack>
#include <string>

int main() {
    using sz = std::string;
    std::vector<std::function<sz(sz)>> buttons;

    for (std::string line;
         std::getline(std::cin.ignore(10, '['), line, ']'); ) {
         if (line == "bksp") {
             buttons.emplace_back([](sz v){
                 v.pop_back();
                 return v.empty()? sz("0"): v;
             });
         }
         else if (line == "oct") {
             buttons.emplace_back([](sz s){
                 sz rc{};
                 std::size_t v(std::stoul(s));
                 for (; v; v /= 8) {
                     rc.push_back('0' + (v % 8));
                 }
                 std::reverse(rc.begin(), rc.end());
                 return rc.empty()? sz("0"): (rc.size() < 5? rc: s);
             });
         }
         else if (line[0] == '*') {
             buttons.emplace_back([f=std::size_t(line[1] - '0')](sz v){
                 sz rc = std::to_string(std::stoul(v) * f);
                 return rc.empty()? sz("0"): (rc.size() < 5? rc: v);
             });
         }
         else if (line[0] == '/') {
             buttons.emplace_back([f=std::size_t(line[1] - '0')](sz v){
                 sz rc = std::to_string(std::stoul(v) / f);
                 return rc.empty()? sz("0"): rc;
             });
         }
         else if (line.find("->") != std::string::npos) {
             buttons.emplace_back([f=line[0], t=line[3]](sz v){
                 std::replace(v.begin(), v.end(), f, t);
                 return v;
             });
         }
         else if (line.size() == 1 && std::string("0123456789").find(line[0])) {
             buttons.emplace_back([d=line[0]](sz v){
                 if (v.size() < 4) {
                     v.push_back(d);
                 }
                 return v;
             });
         }
         else {
             std::cout << "unprocessed='" << line << "'\n";
         }
    }

    std::stack<sz> q;
    q.push("0");
    std::set<std::size_t> results;
    while (!q.empty()) {
        auto v{q.top()};
        q.pop();
        for (auto const& b: buttons) {
            auto n{b(v)};
            if (results.insert(std::stoul(n)).second) {
                q.push(n);
            }
        }
    }
    std::cout << std::accumulate(results.begin(), results.end(), std::size_t{})  << "\n";
}

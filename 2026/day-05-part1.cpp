#include <iostream>
#include <functional>
#include <numeric>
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
                 return rc.empty()? sz("0"): rc;
             });
         }
         else if (line[0] == '*') {
             buttons.emplace_back([f=std::size_t(line[1] - '0')](sz v){
                 sz rc = std::to_string(std::stoul(v) * f);
                 return rc.empty()? sz("0"): rc;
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
                 v.push_back(d);
                 return v;
             });
         }
         else {
             std::cout << "unprocessed='" << line << "'\n";
         }
    }

    std::vector<std::size_t> results;
    for (auto const& b0: buttons) {
       for (auto const& b1: buttons) {
          for (auto const& b2: buttons) {
              results.push_back(std::stoul(b2(b1(b0("0")))));
          }
       }
    }
    std::sort(results.begin(), results.end());
    results.erase(std::unique(results.begin(), results.end()), results.end());
    std::cout << std::accumulate(results.begin(), results.end(), std::size_t{}) << "\n";
}

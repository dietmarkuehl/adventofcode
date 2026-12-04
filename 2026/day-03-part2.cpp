#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> const input{std::istream_iterator<std::string>(std::cin), {}};
    std::size_t count{};

    auto check_square{[&](std::size_t r, std::size_t c){
        for (std::size_t w{1}; r + w < input.size() && c + w < input[0].size(); ++w)
            for (std::size_t h{0}; r + h + w < input.size()  && c + w < input[0].size(); ++h)
                count += input[r + h][c + w] == '#'
                      && input[r + h + w][c + w - h] == '#'
                      && h <= c && input[r + w][c - h] == '#'
                      ;
    }};

    for (std::size_t r{}; r != input.size(); ++r)
        for (std::size_t c{}; c != input[0].size(); ++c)
            if (input[r][c] == '#')
                check_square(r, c);

    std::cout << count << "\n";
}

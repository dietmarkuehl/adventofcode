#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> const input{std::istream_iterator<std::string>(std::cin), {}};

    std::size_t count{};
    for (std::size_t r{}; r != input.size(); ++r)
        for (std::size_t c{}; c != input[0].size(); ++c)
            if (input[r][c] == '#')
                for (std::size_t w{1}; r + w < input.size() && c + w < input[0].size(); ++w)
                    count += input[r][c + w] == '#' && input[r + w][c] == '#' && input[r + w][c + w] == '#';
    std::cout << count << "\n";
}

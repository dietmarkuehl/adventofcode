#include <iostream>
#include <unordered_map>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>

int main() {
    struct node {
        std::vector<int> n;
        bool used{};
    };
    std::unordered_map<int, node> nodes;
    std::istringstream lin;
    for (std::string line; std::getline(std::cin, line); ) {
        lin.clear();
        lin.str(line);
        int from, to;
        lin >> from;
        while (lin.ignore() >> to) {
            // std::cout << from << "->" << to << "\n";
            nodes[from].n.push_back(to);
            nodes[to].n.push_back(from);
        }
    }

    std::vector<std::vector<int>> grid;
    int current{};
    for (auto& node: nodes) {
        if (node.second.n.size() == 2u) {
            current = node.first;
            break;
        }
    }
    auto remove_edge([&](int from, int to){
        node& nn{nodes[to]};
        nn.n.erase(std::remove(nn.n.begin(), nn.n.end(), from), nn.n.end());
    });
    auto remove_edges([&](int from, int to) {
        remove_edge(from, to);
        remove_edge(to, from);
    });

    while (nodes[current].n.size() == 2) {
        grid.push_back({});

        node& cur{nodes[current]};
        auto nit{std::min_element(cur.n.begin(), cur.n.end(), [&](int a, int b){
            return nodes[b].used;
        })};
        int next_row{*nit};
        remove_edges(current, next_row);


        int next{cur.n.front()};
        while (true) { // 1u < nodes[next].n.size()) {
            grid.back().push_back(current);
            remove_edges(current, next);
            node& nn{nodes[next]};
            current = next;
            if (nn.n.size() == 1u) {
                remove_edges(next, nn.n.front());
                break;
            }
            int down(nodes[nn.n.front()].n.size() < nodes[nn.n.back()].n.size()? nn.n.back(): nn.n.front());
            nodes[down].used = true;
            remove_edges(next, down);
            next = nn.n.front();
        }
        grid.back().push_back(current);
        current = next_row;
    }
    grid.push_back({});
    do {
        grid.back().push_back(current);
        int next = nodes[current].n.front();
        remove_edges(current, next);
        current = next;
    }
    while (nodes[current].n.size() == 1);
    grid.back().push_back(current);
 
    std::cout << "(" << grid.size() << "x" << grid.front().size() << "/" << grid.back().size() << ")\n";
    int r{};
    for (auto& row: grid) {
        std::cout << "row=" << r++ << "(" << row.size() << ") ";
        for (auto i: row) {
            std::cout << i << " ";
        }
        std::cout << "\n";
    }
    std::cout << grid[grid.size() / 2][grid.size() / 2] << "\n";
    auto find_node([&](int value){
        for (std::size_t i{}; i < grid.size(); ++i) {
            for (std::size_t j{}; j < grid[i].size(); ++j) {
                if (grid[i][j] == value) {
                    std::cout << value << " ⇒ (" << (j + 20) << ", " << (i + 26) << ")\n";
                    //break;
                }
            }
        }
    });
    find_node(1);
    find_node(2);
    find_node(3);
    find_node(2026);

}
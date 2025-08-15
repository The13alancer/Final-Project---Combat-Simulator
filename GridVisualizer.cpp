#include "GridVisualizer.h"
#include <algorithm>

GridVisualizer::GridVisualizer(int width, int height)
    : width_(width), height_(height),
      grid_(height, std::vector<char>(width, '.')) {}

void GridVisualizer::clear_grid() {
    for (auto& row : grid_)
        std::fill(row.begin(), row.end(), '.');
}

void GridVisualizer::place_entity(const GridEntity& entity) {
    for (size_t dy = 0; dy < entity.shape.size(); ++dy) {
        for (size_t dx = 0; dx < entity.shape[dy].size(); ++dx) {
            int gx = entity.x + dx;
            int gy = entity.y + dy;
            if (is_within_bounds(gx, gy)) {
                char ch = entity.shape[dy][dx];
                if (ch != ' ') grid_[gy][gx] = ch;
            }
        }
    }
}

void GridVisualizer::render() const {
    std::cout << "\n=========== BATTLEFIELD ===========\n";
    for (const auto& row : grid_) {
        for (char cell : row) std::cout << cell << ' ';
        std::cout << '\n';
    }
    std::cout << "====================================\n";
}

bool GridVisualizer::is_within_bounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

void GridVisualizer::place_explosion(int x, int y) {
    std::vector<std::pair<int, int>> pattern = {
        {0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };
    for (auto [dx, dy] : pattern) {
        int gx = x + dx;
        int gy = y + dy;
        if (is_within_bounds(gx, gy)) {
            grid_[gy][gx] = 'X';
        }
    }
}

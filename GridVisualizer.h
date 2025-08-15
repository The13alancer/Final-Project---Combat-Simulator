#ifndef GRIDVISUALIZER_H
#define GRIDVISUALIZER_H

#include <vector>
#include <string>
#include <iostream>

struct GridEntity {
    std::string id;
    int x, y;
    std::vector<std::string> shape;  // ASCII shape of entity
};

class GridVisualizer {
public:
    GridVisualizer(int width = 40, int height = 15);

    void clear_grid();
    void place_entity(const GridEntity& entity);
    void render() const;
    void place_explosion(int x, int y);
    bool is_within_bounds(int x, int y) const;

private:
    int width_, height_;
    std::vector<std::vector<char>> grid_;
};

#endif // GRIDVISUALIZER_H

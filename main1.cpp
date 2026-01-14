#include <fstream>
#include <optional>
#include <print>
#include <string>
#include <vector>

auto read_grid_from_file(std::string file_path) -> std::optional<std::vector<std::vector<char>>>
{
    std::ifstream file{file_path.data()};
    if (!file)
    {
        std::print("Error: Couldn't open file.\n");
        return std::nullopt;
    }

    std::vector<std::vector<char>> grid;

    for (std::string line; std::getline(file, line);)
    {
        if (grid.empty())
        {
            grid.resize(line.size());
        }
        else if (line.size() != grid.size())
        {
            std::print("Error: Non-rectangular grid.\n");
            return std::nullopt;
        }
        for (std::size_t i = 0; i < line.size(); ++i)
        {
            if (line[i] != '0' && line[i] != '1')
            {
                std::print("Error: Invalid character in grid.\n");
                return std::nullopt;
            }
            grid[i].push_back(line[i]);
        }
    }

    return grid;
}

auto count_islands(const std::vector<std::vector<char>> &grid) -> int
{
    const std::size_t rows = grid.size();
    const std::size_t cols = grid.empty() ? 0 : grid[0].size();
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));

    const auto is_valid_coord = [rows, cols](const std::size_t r, const std::size_t c) { return r < rows && c < cols; };

    const auto mark_visited = [&](auto &self, std::size_t r, std::size_t c) -> void {
        visited[r][c] = true;
        static const std::vector<std::pair<int, int>> directions{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (const auto &[dr, dc] : directions)
        {
            const std::size_t new_r = r + dr;
            const std::size_t new_c = c + dc;
            if (is_valid_coord(new_r, new_c) && grid[new_r][new_c] == '1' && !visited[new_r][new_c])
            {
                self(self, new_r, new_c);
            }
        }
    };

    int island_count = 0;

    for (std::size_t r = 0; r < rows; ++r)
    {
        for (std::size_t c = 0; c < cols; ++c)
        {
            if (grid[r][c] == '1' && !visited[r][c])
            {
                ++island_count;
                mark_visited(mark_visited, r, c);
            }
        }
    }

    return island_count;
}

int main(const int argc, const char *argv[])
{
    if (argc != 2)
    {
        std::print("Usage: {} <input_file>\n", argv[0]);
        return 1;
    }

    auto grid = read_grid_from_file(argv[1]);
    if (!grid)
    {
        return 1;
    }

    const auto num_islands = count_islands(grid.value());

    std::print("{}\n", num_islands);

    return 0;
}

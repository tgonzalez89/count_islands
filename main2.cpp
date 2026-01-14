#include <fstream>
#include <optional>
#include <print>
#include <string>
#include <vector>

auto count_islands(std::string file_path) -> std::optional<int>
{
    std::ifstream file{file_path};
    if (!file)
    {
        std::print("Error: Couldn't open file.\n");
        return std::nullopt;
    }

    std::string line;
    if (!std::getline(file, line))
    {
        return 0;
    }

    const std::size_t width = line.size();

    std::vector<int> prev_ids(width, 0);
    std::vector<int> curr_ids(width, 0);

    int island_count = 0;
    int next_id = 1;

    auto process_line = [&](const std::string &line_) {
        std::fill(curr_ids.begin(), curr_ids.end(), 0);

        for (std::size_t i = 0; i < width; ++i)
        {
            if (line_[i] == '0')
            {
                continue;
            }
            else if (line_[i] != '1')
            {
                std::print("Error: Invalid character in grid.\n");
                return false;
            }

            const int left_id = (i > 0) ? curr_ids[i - 1] : 0;
            const int above_id = prev_ids[i];

            if (left_id == 0 && above_id == 0)
            {
                // Not connected to left or above. Potential new island.
                curr_ids[i] = next_id++;
                ++island_count;
            }
            else if (left_id != 0 && above_id == 0)
            {
                // Connected to left only
                curr_ids[i] = left_id;
            }
            else if (left_id == 0 && above_id != 0)
            {
                // Connected to above only
                curr_ids[i] = above_id;
            }
            else
            {
                // Connected to both left and above
                if (left_id == above_id)
                {
                    // Both left and above belong to the same island
                    curr_ids[i] = left_id;
                }
                else
                {
                    // Left and above belong to different islands
                    // Merge islands: replace all occurrences of above_id in both the previous and current line with
                    // left_id
                    for (std::size_t j = 0; j < width; ++j)
                    {
                        if (prev_ids[j] == above_id)
                        {
                            prev_ids[j] = left_id;
                        }
                        if (curr_ids[j] == above_id)
                        {
                            curr_ids[j] = left_id;
                        }
                    }
                    --island_count;
                }
            }
        }

        return true;
    };

    // Process first line
    if (!process_line(line))
    {
        return std::nullopt;
    }

    std::swap(prev_ids, curr_ids);

    // Process remaining lines
    while (std::getline(file, line))
    {
        if (line.size() != width)
        {
            std::print("Error: Non-rectangular grid.\n");
            return std::nullopt;
        }

        if (!process_line(line))
        {
            return std::nullopt;
        }

        std::swap(prev_ids, curr_ids);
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

    const auto num_islands = count_islands(argv[1]);
    if (!num_islands)
    {
        return 1;
    }
    std::print("{}\n", num_islands.value());

    return 0;
}

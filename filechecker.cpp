#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>
#include <ranges>
#include <vector>


template <typename T>
void print_vec(std::vector<T> v) {
    for (const T& el : v)
        std::cout << el << "\n";
    std::cout << "----------\n";
}

auto get_paths(std::string dir) {
    std::vector<std::string> paths;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(dir)) {
        paths.push_back(entry.path().string().erase(0, dir.length() + 1));
    }

    std::ranges::sort(paths);
    return paths;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Error: Missing arguments." << std::endl;
        std::cerr << "Usage: filechecker <old_dir> <new_dir>" << std::endl;
        return EXIT_FAILURE;
    }

    auto old_paths = get_paths(argv[1]);
    auto new_paths = get_paths(argv[2]);
    std::vector<std::string> missing;

    std::ranges::set_difference(old_paths, new_paths, std::back_inserter(missing));

    if (missing.size() == 0) {
        std::cout << "All files accounted for!\n";
    } else {
        std::cout << "There are " << missing.size() << " missing files:\n";
        print_vec(missing);
    }

    return EXIT_SUCCESS;
}
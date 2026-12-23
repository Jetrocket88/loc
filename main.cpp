#include <iostream>
#include <print>
#include <vector>
#include <string_view>
#include <ranges>
#include <string>
#include <fstream>
#include <filesystem>

static constexpr std::string_view test_dir { "./test_project" };
namespace fs = std::filesystem;
using recursive_directory_iterator = std::filesystem::recursive_directory_iterator;

size_t count_file(const fs::directory_entry& entry) {
    std::ifstream file(entry.path());
    std::string line;
    std::size_t count = 0;

    while (std::getline(file, line)) {
        const auto first = line.find_first_not_of(" \t\r");
        if (first == std::string::npos) continue;
        if (line.compare(first, 2, "//") == 0) continue;
        ++count;
    }

    return count;
}

inline const bool check_args_eq(const char* arg, const char* flag) {
    if (strcmp(arg, flag) == 0) {
        return 1;
    } else {
        return 0;
    }
}  

// -v verbose 
// -e exclude
static bool verbose {false};
static std::string exclude_dir {};
static std::string exclude_file {};

int main(int argc, char* argv[]) {

    const std::vector<std::string_view> args {argv, argv + argc};
    auto it = args.begin();
    if (it != args.end()) ++it;
    for (; it != args.end(); ++it) {

        if (check_args_eq((*it).data(), "-v")) {
            std::println("{}", "VERBOSE"); 
            verbose = true;
        }
        else if (check_args_eq((*it).data(), "-ed")) {
            //Need to read all the dirs to exclude
            std::println("{}", "EXCLUDE_DIR"); 

        }
        else if (check_args_eq((*it).data(), "-ef")) {
            //Need to read all the files to exlude
            std::println("{}", "EXCLUDE_FILE"); 

        }
    }

    //TODO loc should work on single files aswell
    if (!fs::is_directory(test_dir)) {
        std::println(stderr, "Not a directory: {}", test_dir);
        return -1;
    }

    size_t count {};
    for (const fs::directory_entry& dir_entry : recursive_directory_iterator(test_dir)) {
        if (fs::is_regular_file(dir_entry)) {
            count += count_file(dir_entry);
        }
        if (verbose) std::println("{}", dir_entry.path().string());
    }
    std::println("count: {}", count);



    return 0;
}


#include <iostream>
#include <filesystem>
#include <cctype>

namespace fs = std::filesystem;

int main() {
    fs::path current_path = fs::path(".");

    std::cout << "File organiser starting...\n";
    
    for (const auto &entry : fs::directory_iterator(current_path)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        std::string extension = entry.path().extension().string();
        for (char &character : extension) {
            character = std::tolower(static_cast<unsigned char>(character));
        }

        std::cout << entry.path().filename().string()
        << "\n-> " << extension << "\n\n";
    }

    return 0;
}

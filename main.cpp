#include <iostream>
#include <filesystem>
#include <map>
#include <vector>
#include <cctype>
#include <algorithm>

namespace fs = std::filesystem;

const std::map<std::string, std::string> categories = {
    {".pdf", "Documents"}, {".jpg", "Images"},
    {".png", "Images"}, {".txt", "Documents"},
    {".mp3", "Music"}, {".mp4", "Videos"},
    {".cpp", "Code"}, {".zip", "Archives"}
};

std::string categoryFor(const fs::path &file) {
    std::string ext = file.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return std::tolower(c); });
    auto it = categories.find(ext);
    return it != categories.end() ? it->second : "Other";
}

fs::path uniqueDestination(const fs::path &folder, const fs::path &file) {
    fs::path dest = folder / file.filename();
    for (int n = 1; fs::exists(dest); n++) {
        dest = folder / (file.stem().string() + " (" + std::to_string(n) + ")" + file.extension().string());
    }
    return dest;
}

int main(int argc, char *argv[]) {
    if (argc < 2) { 
        std::cout << "Usage: organizer <folder>\n";
        return 1;
    }

    if (!fs::is_directory(argv[1])) {
        std::cerr << "The specified folder doesn't exist or isn't a folder.\n";
        return 1;
    }

    fs::path root = argv[1];
    std::vector<fs::path> files;

    for (const auto &entry : fs::directory_iterator(root)) {
        if (entry.is_regular_file()) {
            files.push_back(entry.path());
        }
    }

    if (argc >= 3 && std::string(argv[2]) == "--view-only") {
        for (auto &file : files) {
            fs::path target = root / categoryFor(file);
            fs::path destination = uniqueDestination(target, file);
            std::cout << file.filename() << " -> " << destination << "\n";
        }
        return 0;
    }

    for (auto &file : files) {
        fs::path target = root / categoryFor(file);
        fs::path destination = uniqueDestination(target, file);

        std::error_code ec;
        fs::create_directories(target, ec);
        fs::rename(file, destination, ec);

        std::cout << file.filename() << " -> " << destination << (ec ? " FAILED." : "") << "\n";
    }

    return 0;
}
#include <iostream>
#include <filesystem>
#include <map>
#include <vector>
#include <cctype>
#include <algorithm>
#include <string>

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

bool moveFile(const fs::path &from, const fs::path &to, std::error_code &ec) {
    fs::rename(from, to, ec);

    if (ec == std::errc::cross_device_link) {
        ec.clear();
        fs::copy_file(from, to, fs::copy_options::none, ec);
        if (ec) {
            return false;
        }
        fs::remove(from, ec);
    }

    return !ec;
}

bool isHidden(const fs::path &file) {
    std::string name = file.filename().string();
    return !name.empty() && name[0] == '.';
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
    std::error_code dir_ec;
    fs::directory_iterator folder(root, dir_ec);

    if (dir_ec) {
        std::cerr << "Couldn't open " << root << ": " << dir_ec.message() << "\n";
        return 1;
    }

    for (const auto &entry : folder) {
        if (entry.is_regular_file() && !isHidden(entry.path())) {
            files.push_back(entry.path());
        }
    }

    if (files.empty()) {
        std::cout << "Nothing to organise.\n";
        return 0;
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
        if (ec) {
            std::cerr << "Couldn't create " << target << ": " << ec.message() << "\n";
            continue;
        }

        if (!moveFile(file, destination, ec)) {
            std::cerr << "Couldn't move " << file.filename() << ": " << ec.message() << "\n";
            continue;
        }

        std::cout << file.filename() << " -> " << destination << "\n";
    }

    return 0;
}
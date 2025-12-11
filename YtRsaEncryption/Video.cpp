#include <iostream>
#include <vector>
#include <string>

#include "Video.hpp"


// Extract bytes from YouTube video (using yt-dlp + ffmpeg)
std::vector<unsigned char> getVideoBytes(const std::string & url) {
    std::string command =
        "yt-dlp -f best -o - \"" + url +
        "\" 2>nul | ffmpeg -loglevel quiet -i pipe:0 -f rawvideo -pix_fmt gray -";

    std::cout << "\n[INFO] Running command:\n" << command << "\n";

    FILE* pipe = _popen(command.c_str(), "rb");
    if (!pipe) {
        std::cerr << "[ERROR] Failed to run yt-dlp/ffmpeg.\n";
        return {};
    }

    std::vector<unsigned char> data;
    unsigned char buffer[4096];

    while (!feof(pipe)) {
        size_t n = fread(buffer, 1, sizeof(buffer), pipe);
        if (n > 0)
            data.insert(data.end(), buffer, buffer + n);
        if (data.size() > 4096) break;
    }

    _pclose(pipe);

    std::cout << "[INFO] Collected " << data.size() << " bytes from video.\n";

    return data;
}
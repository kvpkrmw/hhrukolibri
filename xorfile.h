#ifndef XORFILE_H
#define XORFILE_H

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

class File {
private:
    fs::path filename = { 0 };
    fs::path filepath = { 0 };
    uintmax_t filesize = 0;

    std::fstream in = nullptr;
    std::fstream out = nullptr;

    bool open_source_file();
    bool create_xored_file();

public:
    File(
        fs::path filename,
        fs::path filepath,
        uintmax_t filesize
        ) : filename(std::move(filename)),
            filepath(std::move(filepath)),
            filesize(filesize)
    {};
    ~File();

    uintmax_t xor_file();
};
#endif // XORFILE_H

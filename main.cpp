#include <iostream>
#include <vector>
#include <Windows.h>

#include "config.h"
#include "xorfile.h"

int process_files(fs::path filespath);

int main()
{
    if (config.menu()) {
        std::cout << "\nStarting...\n";
    loop:
        process_files(config.data_path);
        if (config.timer >= 0) {
            std::cout << "\nRepeating in " << config.timer << " second(s)\n";
            Sleep(config.timer * 1000);
            goto loop;
        }
        return 0;
    }
    else {
        std::cout << "\nConfig error, exiting\n";
        return -1;
    }
}

int process_files(fs::path filespath) {
    std::vector<fs::path> ftoremove;
    for (const auto& finfo : fs::directory_iterator(filespath)) {
        fs::path filename = finfo.path().filename();
        fs::path filepath = finfo.path();

        std::string fnamestr = filename.string();
        if (config.mask[0] == '.' && fnamestr.compare(fnamestr.size() - config.mask.size(), config.mask.size(), config.mask) == 0);
        else if (!strcmp(fnamestr.c_str(), config.mask.c_str()));
        else continue;

        const uintmax_t fsize = finfo.file_size();
        File file =  File(
            filename,
            filepath,
            fsize
            );

        const uintmax_t xsize = file.xor_file();
        if (xsize == fsize) {
            if (config.delete_files) {
                ftoremove.push_back(filepath);
            }
        }
    }

    for (const auto& path : ftoremove) {
        fs::remove(path);
    }

    return 0;
}

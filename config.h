#ifndef CONFIG_H
#define CONFIG_H

#include <filesystem>

namespace fs = std::filesystem;

struct Config {
    fs::path save_path = "./result";
    fs::path data_path = "./data";
    std::string mask = ".bin";
    bool delete_files = false;
    bool rewrite = false;
    uint64_t key = 0xDEADBEEFCAFEBABE;
    uint64_t rsize = 256;
    int32_t timer = -1;

    void set_mask();
    void delete_flag();
    void set_save_path();
    void rewrite_flag();
    void set_timer();
    void set_key();
    void set_rsize();
    void set_data_path();

    bool menu();
};

extern Config config;

#endif // CONFIG_H

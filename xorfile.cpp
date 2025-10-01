#include "xorfile.h"
#include "config.h"

#include <iostream>
#include <cstring>

bool File::open_source_file() {
    this->in.open(this->filepath, std::ios::in | std::ios::binary);
    if (this->in && this->in.is_open()) {
        return true;
    }
    else {
        std::cout << "Error opening file\n";
        return false;
    }
}

bool File::create_xored_file() {
    fs::path fpn = config.save_path / this->filename;
    if (fs::exists(fpn) && !config.rewrite) {
        int i = 1;
        fs::path new_fpn;
        do {
            new_fpn = config.save_path / fs::path(this->filename.string() + " (" + std::to_string(i) + ").xor");
            ++i;
        } while (fs::exists(new_fpn));
        fpn = new_fpn;
    }

    std::cout << fpn;
    this->out.open(fpn,  std::ios::out | std::ios::binary);
    if (this->out && this->out.is_open()) {
        return true;
    }
    else {
        std::cout << "Error creating xored file\n";
        return false;
    }
}

uintmax_t File::xor_file() {
    if (!this->open_source_file() || !this->create_xored_file()) return 0;

    uintmax_t processed = 0;
    const size_t update_iters = (this->filesize / config.rsize) / 100;

    char* buffer = new char[config.rsize];
    if (!buffer) {
        std::cout << "Error allocating memory for inbuffer\n";
        return 0;
    }

    int iterations = 0;
    while (this->in) {
        memset(buffer, 0, config.rsize);

        this->in.read(buffer, config.rsize);
        std::streamsize bytes_read = this->in.gcount();
        if (bytes_read <= 0) {
            break;
        }

        size_t count = bytes_read / sizeof(uint64_t);
        if (bytes_read % sizeof(uint64_t) > 0) count += 1;

        for (size_t i = 0; i < count; ++i) {
            *(reinterpret_cast<uint64_t*>(buffer) + i) = *(reinterpret_cast<uint64_t*>(buffer) + i) ^ config.key;
        }

        this->out.write(buffer, bytes_read);
        this->out.flush();

        if (iterations == 0 || iterations % update_iters == 0) {
            const int percent = static_cast<int>((static_cast<double>(processed) / this->filesize) * 100.0);
            std::cout << "\r[WORKING] " << this->filename << ": " << percent << "%";
        }

        processed += static_cast<uintmax_t>(bytes_read);
        iterations += 1;
    }
    std::cout << "\r[COMPLETE] " << this->filename << ": " << processed << " bytes" << std::string(10, ' ') << std::endl;
    delete[] buffer;

    if (this->in && this->in.is_open()) this->in.close();
    if (this->out && this->out.is_open()) this->out.close();

    return processed;
}

File::~File() {
    if (this->in && this->in.is_open()) this->in.close();
    if (this->out && this->out.is_open()) this->out.close();
}

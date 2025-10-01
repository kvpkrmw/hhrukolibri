#include "config.h"

#include <iostream>
#include <cmath>

void Config::set_mask() {
    std::cout << "Enter a new mask for the input file:\n";
    std::cout << "Note: .mask applies to all files with the .mask extension, filename.ext applies to a file with a specific name\n\n";
    std::cout << "New value: ";
    std::cin >> this->mask;
}
void Config::delete_flag() {
    std::cout << "Enter what should be done:\n";
    std::cout << "Note: 1 - delete input file after xor | 0 - not touch file\n\n";
    std::cout << "New value: ";
    std::cin >> this->delete_files;
}
void Config::set_save_path() {
    std::cout << "Enter a new path for the output file(s):\n";
    std::cout << "Note: directory should be created manually, path must be valid\n\n";
    std::cout << "New value: ";
    std::cin >> this->save_path;
}
void Config::rewrite_flag() {
    std::cout << "Enter what should be done:\n";
    std::cout << "Note: 1 - overwrite the file | 0 - modify the file name\n\n";
    std::cout << "New value: ";
    std::cin >> this->rewrite;
}
void Config::set_timer() {
    std::cout << "Enter the time in seconds if the program should check the folder for files periodically:\n";
    std::cout << "Note: -1 - single use only | 0 or more - to check the folder repeatedly at the specified interval\n\n";
    std::cout << "New value: ";
    std::cin >> this->timer;
}
void Config::set_key() {
    std::cout << "Enter a new kwy for the xor operation:\n";
    std::cout << "Note: key must be hex value maximum 64 bits\n\n";
    std::cout << "New value: 0x";
    std::cin >> std::hex >> this->key >> std::dec;
}
void Config::set_rsize() {
    std::cout << "Enter a power of two:\n";
    std::cout << "Note: size for the memory read operation, default is 256 bytes (8)\n\n";
    std::cout << "New value: ";
    int i = 0;
    std::cin >> i;
    if (i >= 3) {
        this->rsize = std::pow(2, i);
    }
    else this->rsize = 8;
}
void Config::set_data_path() {
    std::cout << "Enter a new path for the input file(s):\n";
    std::cout << "Note: directory should be created manually, path must be valid\n\n";
    std::cout << "New value: ";
    std::cin >> this->data_path;
}

bool Config::menu() {
loop:
    system("cls");

    std::cout << "XORFile test hh.ru Vasilev K. P.\n\n";
    std::cout << "[1] Mask for files: " << this->mask << "\n";
    if (this->delete_files) {
        std::cout << "[2] Delete files: true\n";
    }
    else std::cout << "[2] Delete files: false\n";
    std::cout << "[3] Save path: " << this->save_path << "\n";
    if (this->rewrite) {
        std::cout << "[4] If filename exists: rewrite\n";
    }
    else std::cout << "[4] If filename exists: modify\n";
    if (this->timer == -1) {
        std::cout << "[5] Repeating: one time usage\n";
    }
    else std::cout << "[5] Repeating: in " << static_cast<float>(this->timer) << " second(s)\n";
    std::cout << "[6] XOR Key: 0x" <<  std::hex << std::setw(16) << std::setfill('0') << std::uppercase << this->key << std::dec << std::endl;
    std::cout << "[7] Bytes  read per operation: " << this->rsize << " bytes\n";
    std::cout << "[8] Input files path: " << this->data_path << "\n";
    std::cout << "[0] Start program\n\n";

    int choise = 0;
    std::cout << "Enter choise: ";
    std::cin >> choise;
    switch (choise) {
    case 0: return true;
    case 1: {
        system("cls");
        this->set_mask();
        goto loop;
        break;
    }
    case 2: {
        system("cls");
        this->delete_flag();
        goto loop;
        break;
    }
    case 3: {
        system("cls");
        this->set_save_path();
        goto loop;
        break;
    }
    case 4: {
        system("cls");
        this->rewrite_flag();
        goto loop;
        break;
    }
    case 5: {
        system("cls");
        this->set_timer();
        goto loop;
        break;
    }
    case 6: {
        system("cls");
        this->set_key();
        goto loop;
        break;
    }
    case 7: {
        system("cls");
        this->set_rsize();
        goto loop;
        break;
    }
    case 8: {
        system("cls");
        this->set_data_path();
        goto loop;
        break;
    }
    default:
        goto loop;
        break;
    }
    return false;
}

Config config = Config();

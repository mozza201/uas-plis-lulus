#include "app.h"

#include <exception>
#include <iostream>
#include <new>
#include <string>

int main(int argc, char** argv) {
    const std::string pathAwal =
        argc > 1 ? std::string(argv[1]) : std::string("data/dataset_synthetic.csv");

    try {
        return jalankanAplikasi(std::cin, std::cout, pathAwal);
    } catch (const std::bad_alloc&) {
        std::cerr << "Memori tidak cukup; aplikasi berhenti dengan aman.\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Kesalahan tak terduga: " << error.what() << '\n';
        return 1;
    }
}

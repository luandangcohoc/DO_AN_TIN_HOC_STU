// main.cpp - Điểm vào chương trình: nạp dữ liệu từ file -> chạy menu -> lưu khi thoát.
#include <iostream>
#include "Library.h"
#include "Menu.h"
#include "Utils.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#ifndef DATA_DIR
#define DATA_DIR "data"          // thư mục dữ liệu (tương đối so với thư mục làm việc)
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // hiển thị tiếng Việt có dấu nếu cần
#endif
    std::string dir = argc > 1 ? argv[1] : DATA_DIR;
    Library lib(dir);

    std::string warnings = lib.load();        // tự động đọc dữ liệu khi khởi động
    if (!warnings.empty()) {
        Utils::error("Canh bao khi doc du lieu:\n" + warnings);
        Utils::pause();
    }

    Menu menu(lib);
    menu.run();
    return 0;
}

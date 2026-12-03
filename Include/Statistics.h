#pragma once
// Statistics.h - Thống kê & báo cáo dựa trên lịch sử giao dịch.
#include <iosfwd>
#include <string>
#include "Library.h"

namespace Stats {
void monthly(const Library& lib, std::ostream& os);               // lượt mượn theo tháng
void byGenre(const Library& lib, std::ostream& os);               // lượt mượn theo thể loại
void byReader(const Library& lib, std::ostream& os);              // lượt mượn theo độc giả
void topBooks(const Library& lib, std::ostream& os, size_t n = 10);
void topReaders(const Library& lib, std::ostream& os, size_t n = 10);
void fines(const Library& lib, std::ostream& os);                 // tổng tiền phạt
void printAll(const Library& lib, std::ostream& os);
bool exportReport(const Library& lib, const std::string& path);   // ghi báo cáo ra file .txt
}  // namespace Stats

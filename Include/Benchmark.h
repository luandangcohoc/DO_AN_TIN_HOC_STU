#pragma once
// Benchmark.h - Đo hiệu năng để điền bảng so sánh trong báo cáo (Chương 5 & 6):
//   AVL vs BST (chèn khóa đã sắp xếp), Hash Table vs tìm tuần tự, Trie vs duyệt tuyến tính.
#include <iosfwd>

namespace Benchmark {
void run(std::ostream& os, int n = 3000);
}

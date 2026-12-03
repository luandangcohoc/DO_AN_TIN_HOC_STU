#pragma once
// DynamicArray.h - Mảng động tự cài đặt (như std::vector): truy cập O(1), thêm cuối O(1) khấu hao.
// Dùng lưu lịch sử giao dịch. Là template nên toàn bộ cài đặt nằm trong file .h.
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class DynamicArray {
public:
    DynamicArray() = default;
    ~DynamicArray() { delete[] data_; }
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    void push_back(const T& value) {
        if (size_ == capacity_) grow();                  // đầy -> nhân đôi dung lượng
        data_[size_++] = value;
    }
    T& operator[](size_t i) { return data_[i]; }
    const T& operator[](size_t i) const { return data_[i]; }
    T& at(size_t i) {
        if (i >= size_) throw std::out_of_range("DynamicArray::at");
        return data_[i];
    }
    void clear() { size_ = 0; }
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }

private:
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

    void grow() {
        size_t newCap = capacity_ == 0 ? 8 : capacity_ * 2;
        T* nd = new T[newCap];
        for (size_t i = 0; i < size_; ++i) nd[i] = std::move(data_[i]);
        delete[] data_;
        data_ = nd;
        capacity_ = newCap;
    }
};

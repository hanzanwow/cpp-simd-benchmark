// A heap buffer aligned to 32 bytes, so that AVX2 loads start on a boundary.
#pragma once

#include <cstddef>
#include <cstdlib>
#include <memory>
#include <new>
#include <span>

namespace common {

inline constexpr std::size_t kAlignment = 32;

template <typename T>
class AlignedBuffer {
public:
    explicit AlignedBuffer(std::size_t count) : count_(count) {
        // std::aligned_alloc needs a size that is a multiple of the alignment,
        // and returns nullptr for 0 on some platforms, so round up to at least 32.
        std::size_t bytes = count * sizeof(T);
        bytes = (bytes + kAlignment - 1) / kAlignment * kAlignment;
        if (bytes == 0) bytes = kAlignment;
        void* p = std::aligned_alloc(kAlignment, bytes);
        if (p == nullptr) throw std::bad_alloc();
        data_.reset(static_cast<T*>(p));
    }

    T* data() { return data_.get(); }
    const T* data() const { return data_.get(); }
    std::size_t size() const { return count_; }
    std::span<T> span() { return {data_.get(), count_}; }
    std::span<const T> span() const { return {data_.get(), count_}; }

private:
    struct Free { void operator()(T* p) const { std::free(p); } };
    std::unique_ptr<T, Free> data_;
    std::size_t count_;
};

}  // namespace common

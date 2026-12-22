// -*- mode: c++; -*-

#pragma once

#include <memory>
#include <stddef.h>
#include <stdint.h>

class SlabAllocator {
public:
  static auto Create(void *buffer, size_t buffer_size, size_t block_size)
      -> std::unique_ptr<SlabAllocator> {
    if (!buffer || block_size == 0) {
      return nullptr;
    }
    if (block_size < sizeof(void *)) {
      block_size = sizeof(void *);
    }
    const size_t align = alignof(max_align_t);
    block_size = (block_size + align - 1) & ~(align - 1);
    uintptr_t start = ((uintptr_t)buffer + align - 1) & ~(uintptr_t)(align - 1);
    size_t lost = (size_t)(start - (uintptr_t)buffer);
    if (buffer_size <= lost) {
      return nullptr;
    }

    return std::unique_ptr<SlabAllocator>(new SlabAllocator(
        (void *)start, (buffer_size - lost) / block_size, block_size));
  }

  auto Allocate() -> void * {
    void **block = (void **)this->free_list_;
    if (!block) {
      return nullptr;
    }
    this->free_list_ = *block;
    return block;
  }

  auto Free(void *ptr) -> int {
    if (!ptr) {
      return 0;
    }
    uintptr_t base = (uintptr_t)this->memory_;
    uintptr_t u = (uintptr_t)ptr;
    if (u < base || u >= base + this->block_count_ * this->block_size_) {
      return -1;
    }
    if ((u - base) % this->block_size_) {
      return -1;
    }
    *(void **)ptr = this->free_list_;
    this->free_list_ = ptr;
    return 0;
  }

private:
  explicit SlabAllocator(void *buffer, size_t block_count, size_t block_size) {
    this->memory_ = buffer;
    this->block_size_ = block_size;
    this->block_count_ = block_count;
    this->free_list_ = nullptr;
    for (size_t i = this->block_count_; i-- > 0;) {
      void **block = (void **)((char *)this->memory_ + i * block_size);
      *block = this->free_list_;
      this->free_list_ = block;
    }
  }
  void *memory_; // aligned start of block region
  size_t block_size_;
  size_t block_count_;
  void *free_list_; // head of intrusive single linked list
};

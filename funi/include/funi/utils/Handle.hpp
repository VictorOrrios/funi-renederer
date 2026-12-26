#pragma once

#include <cstdint>

template <typename T> struct Handle {
  uint32_t index = InvalidIndex;
  uint32_t generation = 0;

  bool operator==(const Handle &h) const {
    return h.index == index && h.generation == generation;
  };

  bool valid() const { return index != InvalidIndex; }

  static constexpr uint32_t InvalidIndex = UINT32_MAX;
};

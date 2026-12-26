#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>

class UUID {
public:
  UUID();
  explicit UUID(uint64_t uuid);

  constexpr uint64_t value() const noexcept { return m_uuid; }

  constexpr operator uint64_t() const noexcept { return m_uuid; }

  bool operator==(const UUID &id) const { return id.value() == m_uuid; };

private:
  uint64_t m_uuid = 0;
};

template <> struct std::hash<UUID> {
  size_t operator()(const UUID &uuid) const {
    return std::hash<uint64_t>()((uint64_t)uuid);
  }
};

#pragma once

#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

namespace gcore {

struct Handle {
    std::uint32_t id = std::numeric_limits<std::uint32_t>::max();
    std::uint32_t generation = 0;
};

inline bool valid_handle(Handle handle) {
    return handle.id != std::numeric_limits<std::uint32_t>::max();
}

template <typename T> class HandlePool {
  public:
    explicit HandlePool(std::size_t capacity = 0) {
        resize(capacity);
    }

    void resize(std::size_t capacity) {
        slots.clear();
        free_ids.clear();
        slots.resize(capacity);
        free_ids.reserve(capacity);
        for (std::size_t index = capacity; index > 0; --index) {
            free_ids.push_back(static_cast<std::uint32_t>(index - 1));
        }
    }

    template <typename... Args> std::optional<Handle> create(Args&&... args) {
        if (free_ids.empty()) {
            return std::nullopt;
        }
        std::uint32_t id = free_ids.back();
        free_ids.pop_back();
        Slot& slot = slots[id];
        ++slot.generation;
        slot.active = true;
        slot.value = T{static_cast<Args&&>(args)...};
        return Handle{id, slot.generation};
    }

    bool destroy(Handle handle) {
        if (!alive(handle)) {
            return false;
        }
        Slot& slot = slots[handle.id];
        slot.active = false;
        slot.value = T{};
        free_ids.push_back(handle.id);
        return true;
    }

    T* get(Handle handle) {
        if (!alive(handle)) {
            return nullptr;
        }
        return &slots[handle.id].value;
    }

    const T* get(Handle handle) const {
        if (!alive(handle)) {
            return nullptr;
        }
        return &slots[handle.id].value;
    }

    bool alive(Handle handle) const {
        return handle.id < slots.size() && slots[handle.id].active &&
               slots[handle.id].generation == handle.generation;
    }

    std::size_t capacity() const {
        return slots.size();
    }

    std::size_t active_count() const {
        return slots.size() - free_ids.size();
    }

  private:
    struct Slot {
        T value{};
        std::uint32_t generation = 0;
        bool active = false;
    };

    std::vector<Slot> slots;
    std::vector<std::uint32_t> free_ids;
};

} // namespace gcore

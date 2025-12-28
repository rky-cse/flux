#ifndef FLUX_ARENA_HPP
#define FLUX_ARENA_HPP

#include <cstddef>  // for std::size_t, std::byte
#include <cstdint>  // for std::uintptr_t
#include <new>      // for std::bad_alloc

namespace flux {

class Arena {
public:
    // Constructor: Pre-allocates a large block of memory from the OS.
    explicit Arena(std::size_t size);

    // Destructor: Returns the memory to the OS.
    ~Arena();

    // Prevent copying to avoid double-freeing the same memory block.
    Arena(const Arena&) = delete;
    Arena& operator=(const Arena&) = delete;

    // Allow moving (transferring ownership).
    Arena(Arena&& other) noexcept;
    Arena& operator=(Arena&& other) noexcept;

    // The core allocation function.
    // Returns a pointer to a block of 'size' bytes with specific 'align' requirements.
    [[nodiscard]] std::byte* alloc(std::size_t size, std::size_t align);

    // Templated helper for allocating specific types easily.
    // Example: int* myInt = arena.alloc<int>(1);
    template <typename T>
    [[nodiscard]] T* alloc(std::size_t count = 1) {
        std::size_t size = sizeof(T) * count;
        std::size_t align = alignof(T);
        return reinterpret_cast<T*>(alloc(size, align));
    }

    // Resets the offset to 0. This is the "free" operation.
    // It is instantaneous because we don't actually delete individual objects.
    void reset();

    // Getters for debugging
    [[nodiscard]] std::size_t used() const;
    [[nodiscard]] std::size_t total() const;

private:
    std::byte* m_buffer_start = nullptr; // Pointer to the start of our memory block
    std::size_t m_offset = 0;            // Current allocation position
    std::size_t m_total_size = 0;        // Total size of the block
};

} // namespace flux

#endif // FLUX_ARENA_HPP
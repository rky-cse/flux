#include "flux/arena.hpp"
#include <algorithm> // for std::max

namespace flux {

Arena::Arena(std::size_t size) : m_total_size(size) {
    // Acquire a big chunk of raw memory from the OS.
    // In an embedded system, this might be a specific hardware address.
    m_buffer_start = new std::byte[size];
}

Arena::~Arena() {
    // Return memory to the OS.
    delete[] m_buffer_start;
}

// --- Move Semantics (Boilerplate for Systems Resource Management) ---

Arena::Arena(Arena&& other) noexcept
    : m_buffer_start(other.m_buffer_start),
      m_offset(other.m_offset),
      m_total_size(other.m_total_size) {
    
    // Nullify the source so its destructor doesn't delete our memory
    other.m_buffer_start = nullptr;
    other.m_offset = 0;
    other.m_total_size = 0;
}

Arena& Arena::operator=(Arena&& other) noexcept {
    if (this != &other) {
        delete[] m_buffer_start; // Clean up our own mess first

        m_buffer_start = other.m_buffer_start;
        m_offset = other.m_offset;
        m_total_size = other.m_total_size;

        other.m_buffer_start = nullptr;
        other.m_offset = 0;
        other.m_total_size = 0;
    }
    return *this;
}

// --- The Core Logic ---

std::byte* Arena::alloc(std::size_t size, std::size_t align) {
    // 1. Get the current memory address as a number (uintptr_t)
    // We need to do math on the address, which you can't do on a pointer.
    std::uintptr_t current_address = reinterpret_cast<std::uintptr_t>(m_buffer_start) + m_offset;

    // 2. Calculate Padding
    // We need to advance 'current_address' forward so that:
    // current_address % align == 0
    std::size_t padding = 0;
    std::size_t modulo = current_address % align;
    
    if (modulo != 0) {
        // Example: Address is 1001, Align is 8.
        // Modulo = 1. We need 7 bytes of padding to reach 1008.
        padding = align - modulo;
    }

    // 3. Check for Overflow
    if (m_offset + padding + size > m_total_size) {
        return nullptr; // Out of memory in this arena
    }

    // 4. Apply Padding
    m_offset += padding;

    // 5. Get the aligned pointer to return
    std::byte* ptr = m_buffer_start + m_offset;

    // 6. Bump the offset ("Allocation" is just addition!)
    m_offset += size;

    return ptr;
}

void Arena::reset() {
    // "Freeing" all memory is instant. We just move the cursor back to 0.
    // Note: We do NOT run destructors for objects created here. 
    // In systems programming, Trivially Destructible objects are preferred for this reason.
    m_offset = 0;
}

std::size_t Arena::used() const {
    return m_offset;
}

std::size_t Arena::total() const {
    return m_total_size;
}

} // namespace flux
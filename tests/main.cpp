#include "flux/arena.hpp"
#include <iostream>
#include <vector>

// A dummy structure with specific alignment requirements
struct alignas(16) Vec4 {
    float x, y, z, w;
};

void log_status(const char* msg, const flux::Arena& arena) {
    std::cout << "[INFO] " << msg 
              << " | Used: " << arena.used() 
              << " / " << arena.total() << " bytes\n";
}

int main() {
    std::cout << "--- FluxArena Systems Test ---\n";

    // 1. Create a 1KB Arena
    flux::Arena arena(1024);
    log_status("Arena Initialized", arena);

    // 2. Allocate integers (alignment 4)
    int* num1 = arena.alloc<int>();
    *num1 = 42;
    int* num2 = arena.alloc<int>();
    *num2 = 100;

    std::cout << "Allocated ints at: " << num1 << " and " << num2 << "\n";

    // 3. Test High Alignment (16 bytes)
    // The allocator must insert padding bytes if the current address isn't a multiple of 16.
    Vec4* vec = arena.alloc<Vec4>();
    if (vec) {
        vec->x = 1.0f;
        std::cout << "Allocated Vec4 at: " << vec << " (Should end in 0 in hex)\n";
        
        // Verify alignment mathematically
        std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(vec);
        if (addr % 16 == 0) {
            std::cout << "[PASS] Alignment is correct.\n";
        } else {
            std::cerr << "[FAIL] Alignment is WRONG!\n";
            return 1;
        }
    }
    log_status("After allocations", arena);

    // 4. Test Reset (Reuse memory)
    std::cout << "--- Resetting Arena ---\n";
    arena.reset();
    log_status("After reset", arena);

    // Allocate again - should get the exact same address as num1
    int* num3 = arena.alloc<int>();
    std::cout << "New allocation at: " << num3 << "\n";
    if (num3 == num1) {
        std::cout << "[PASS] Memory reused successfully.\n";
    } else {
        std::cerr << "[FAIL] Memory address mismatch.\n";
    }

    // 5. Test Overflow
    std::cout << "--- Testing Overflow ---\n";
    // Try to allocate more than 1KB
    auto* fail_ptr = arena.alloc<char>(2000); 
    if (fail_ptr == nullptr) {
        std::cout << "[PASS] Overflow blocked correctly.\n";
    } else {
        std::cerr << "[FAIL] Allocator allowed overflow!\n";
    }

    return 0;
}
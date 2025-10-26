#include "MemoryLeakTracker.h"
#include <cstdlib>

std::unordered_map<void*, size_t> MemoryTrackerStruct::allocations;
std::mutex MemoryTrackerStruct::mutex;

void MemoryTrackerStruct::Add(void* ptr, size_t size)
{
	std::lock_guard<std::mutex> lock(mutex);
	allocations[ptr] = size;
}

void MemoryTrackerStruct::Remove(void* ptr)
{
	std::lock_guard<std::mutex> lock(mutex);
	allocations.erase(ptr);
}

void MemoryTrackerStruct::ReportLeaks()
{
    std::lock_guard<std::mutex> lock(mutex);
    if (!allocations.empty()) {
        std::cout << "[Memory Leak] " << allocations.size() << " allocations not freed\n";
        size_t total = 0;
        for (auto& p : allocations) total += p.second;
        std::cout << "Total leaked memory: " << total / (1024 * 1024) << " MB\n";
    }
}

std::string MemoryLeakTracker::GetReport() const
{
    std::lock_guard<std::mutex> lock(MemoryTrackerStruct::mutex);
    return "[Leaks: " + std::to_string(MemoryTrackerStruct::allocations.size()) + "]";
}

#if 0
void* operator new(size_t size)
{
    void* ptr = malloc(size);
    MemoryTracker::Add(ptr, size);
    return ptr;
}

void operator delete(void* ptr) noexcept
{
    MemoryTracker::Remove(ptr);
    free(ptr);
}

void* operator new[](size_t size)
{
    void* ptr = malloc(size);
    MemoryTracker::Add(ptr, size);
    return ptr;
}

void operator delete[](void* ptr) noexcept
{
    MemoryTracker::Remove(ptr);
    free(ptr);
}
#endif
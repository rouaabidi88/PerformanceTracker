#pragma once
#include "Metric.h"
#include <unordered_map>
#include <mutex>
#include <string>
#include <iostream>


struct MemoryTrackerStruct {
    static std::unordered_map<void*, size_t> allocations;
    static std::mutex mutex;

    static void Add(void* ptr, size_t size);
    static void Remove(void* ptr);
    static void ReportLeaks();
};


class MemoryLeakTracker : public Metric
{
public:
    void Update() override {}
    std::string GetReport() const override;
};

// override global new/delete
// unsafe --
#if 0
// won’t wrap in a single comment
void* operator new(size_t size);
void operator delete(void* ptr) noexcept;

void* operator new[](size_t size);
void operator delete[](void* ptr) noexcept;
#endif
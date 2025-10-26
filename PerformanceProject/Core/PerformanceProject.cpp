// PerformanceProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "FPSCounter.h"
#include "PerformanceManager.h"
#include "CPUMemoryTracker.h"
#include "MemoryLeakTracker.h"
#include <memory>
#include <thread>
#include <chrono>

#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>

#include "ScopedProfiler.h"
#include "RegionProfiler.h"
#include "MemoryTracker.h"
#include <vector>
#include <string>

int main()
{
    // enable leak check at program exit
    // under windows
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    // under linux
    // use valgrind externally

    auto manager = std::make_unique<PerformanceManager>();

    manager->AddMetric(std::make_shared<FPSCounter>());
    manager->AddMetric(std::make_shared<CPUMemoryTracker>());
    // manager->AddMetric(std::make_shared<MemoryLeakTracker>());


    while (true) {
        manager->UpdateAll();
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
        manager->PrintReport();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        // std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }


    RegionProfiler regionProfiler;

    {
        ScopedProfiler scoped("Example", true);
        std::vector<int>* vec = new std::vector<int>();
        MemoryTracker::Add(vec, sizeof(std::vector<int>));

        for (int i = 0; i < 1000000; ++i)
            vec->push_back(i);

        MemoryTracker::Remove(vec);
        delete vec;
    }

    regionProfiler.StartRegion("TestRegion", true);
    std::string* str = new std::string("Started");
    MemoryTracker::Add(str, sizeof(std::string));

    for (int i = 0; i < 100000; ++i)
        str->append("x");

    MemoryTracker::Remove(str);
    delete str;
    regionProfiler.EndRegion("TestRegion");

    return 0;
}
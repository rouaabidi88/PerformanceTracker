#include "CPUMemoryTracker.h"
#include <iostream>
#include <chrono>

CPUMemoryTracker::CPUMemoryTracker()
{
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    numProcessors = sysInfo.dwNumberOfProcessors;

    hProcess = GetCurrentProcess();

    FILETIME ftCreation, ftExit, ftSys, ftUser;
    GetProcessTimes(hProcess, &ftCreation, &ftExit, &ftSys, &ftUser);
    lastSysCPU = *((ULONGLONG*)&ftSys);
    lastUserCPU = *((ULONGLONG*)&ftUser);

    FILETIME ftNow;
    GetSystemTimeAsFileTime(&ftNow);
    lastCPU = *((ULONGLONG*)&ftNow);

    memoryUsage = 0;
    cpuUsage = 0.0f;
}

void CPUMemoryTracker::Update()
{
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
        memoryUsage = pmc.WorkingSetSize;
    }

    FILETIME ftCreation, ftExit, ftSys, ftUser;
    GetProcessTimes(hProcess, &ftCreation, &ftExit, &ftSys, &ftUser);

    ULONGLONG sys = *((ULONGLONG*)&ftSys);
    ULONGLONG user = *((ULONGLONG*)&ftUser);
    ULONGLONG totalTime = (sys - lastSysCPU) + (user - lastUserCPU);

    FILETIME ftNow;
    GetSystemTimeAsFileTime(&ftNow);
    ULONGLONG now = *((ULONGLONG*)&ftNow);
    ULONGLONG elapsed = now - lastCPU;

    if (elapsed > 0)
        // cpuUsage = 100.0 * totalTime / (elapsed * numProcessors);
        cpuUsage = static_cast<float>(100.0 * totalTime / (elapsed * numProcessors));
    else
        cpuUsage = 0.0f;

    lastCPU = now;
    lastSysCPU = sys;
    lastUserCPU = user;
}

std::string CPUMemoryTracker::GetReport() const
{
    std::string memStr = std::to_string(memoryUsage / (1024 * 1024)) + " MB";
    std::string cpuStr = std::to_string(cpuUsage) + " %";
    return "CPU: " + cpuStr + " | Memory: " + memStr;
}

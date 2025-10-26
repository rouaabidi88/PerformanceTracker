#pragma once
#include "Metric.h"
#include <string>
#include <windows.h>
#include <psapi.h>

class CPUMemoryTracker : public Metric
{
private:
    DWORD processID;
    HANDLE processHandle;
    SIZE_T memoryUsage;
    float cpuUsage;
    ULONGLONG lastCPU, lastSysCPU, lastUserCPU;
    int numProcessors;
    HANDLE hProcess;
public:
    CPUMemoryTracker();
    void Update() override;
    std::string GetReport() const override;
};


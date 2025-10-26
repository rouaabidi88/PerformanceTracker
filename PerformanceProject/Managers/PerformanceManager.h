#pragma once
#include "Metric.h"
#include <vector>
#include <memory>
#include <string>

class PerformanceManager
{
private:
    std::vector<std::shared_ptr<Metric>> metrics;
public:
    void AddMetric(std::shared_ptr<Metric> metric);
    void UpdateAll();
    void PrintReport() const;
};


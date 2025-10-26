#pragma once

#include "Metric.h"
#include <chrono>
#include <string>

class FPSCounter : public Metric
{
private:
    std::chrono::high_resolution_clock::time_point lastTime;
    int frameCount = 0;
    double fps = 0.0;
public:
    FPSCounter();
    void Update() override;
    std::string GetReport() const override;
};


#include "FPSCounter.h"
#include <sstream>
#include <iostream>
#include <iomanip>

FPSCounter::FPSCounter() : frameCount(0), fps(0.0)
{
	lastTime = std::chrono::high_resolution_clock::now();
}

void FPSCounter::Update()
{
    frameCount++;
    auto now = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double>(now - lastTime).count();

    // update every second
    if (elapsed >= 1.0)
    {
        fps = frameCount / elapsed;
        frameCount = 0;
        lastTime = now;
    }
}

std::string FPSCounter::GetReport() const
{
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(1); // 1 decimal place
    ss << "FPS: " << fps;
    return ss.str();
	// return std::string();
}

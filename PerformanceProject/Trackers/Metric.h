#pragma once

#include <string>

class Metric
{
public:
    virtual void Update() = 0;
    virtual std::string GetReport() const = 0;
    virtual ~Metric() = default;
};


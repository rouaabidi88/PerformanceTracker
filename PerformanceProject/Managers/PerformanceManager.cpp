#include "PerformanceManager.h"
#include <iostream>

void PerformanceManager::AddMetric(std::shared_ptr<Metric> metric)
{
	metrics.push_back(metric);
}

void PerformanceManager::UpdateAll()
{
	for (auto& metric : metrics)
		metric->Update();
}

void PerformanceManager::PrintReport() const
{
	for (auto& metric : metrics)
		std::cout << metric->GetReport() << " | ";
	std::cout << std::endl;
}

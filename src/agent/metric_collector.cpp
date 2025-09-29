#include "metric_collector.h"
#include <chrono>
#include <thread>
#include <fstream>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#include <unistd.h>
#endif

namespace monitoring {

MetricCollector::MetricCollector(const std::string& node_id)
  : node_id_(node_id), collection_interval_(std::chrono::seconds(2)),
    gen_(rd_()), cpu_dist_(0.0, 100.0), memory_dist_(0.0, 100.0), 
    health_dist_(0.0, 1.0) {
}

std::vector<std::unique_ptr<Metric>> MetricCollector::collectMetrics() {
  std::vector<std::unique_ptr<Metric>> metrics;
  
  // Collect CPU usage
  auto cpu_metric = collectCpuUsage();
  if (cpu_metric) {
    metrics.push_back(std::move(cpu_metric));
  }
  
  // Collect memory usage
  auto memory_metric = collectMemoryUsage();
  if (memory_metric) {
    metrics.push_back(std::move(memory_metric));
  }
  
  // Collect fake health metric
  auto health_metric = collectFakeHealth();
  if (health_metric) {
    metrics.push_back(std::move(health_metric));
  }
  
  return metrics;
}

std::unique_ptr<Metric> MetricCollector::collectCpuUsage() {
  double cpu_usage = getCpuUsagePercent();
  return std::make_unique<Metric>("cpu_usage", cpu_usage, "percent", node_id_);
}

std::unique_ptr<Metric> MetricCollector::collectMemoryUsage() {
  double memory_usage = getMemoryUsagePercent();
  return std::make_unique<Metric>("memory_usage", memory_usage, "percent", node_id_);
}

std::unique_ptr<Metric> MetricCollector::collectFakeHealth() {
  double health_value = getFakeHealthValue();
  return std::make_unique<Metric>("fake_health", health_value, "score", node_id_);
}

double MetricCollector::getCpuUsagePercent() {
#ifdef _WIN32
  // Windows implementation - simplified version
  // In a real implementation, you'd use more sophisticated methods
  return cpu_dist_(gen_);
#else
  // Linux implementation - simplified version
  return cpu_dist_(gen_);
#endif
}

double MetricCollector::getMemoryUsagePercent() {
#ifdef _WIN32
  // Windows implementation
  MEMORYSTATUSEX memInfo;
  memInfo.dwLength = sizeof(MEMORYSTATUSEX);
  if (GlobalMemoryStatusEx(&memInfo)) {
    return (1.0 - (double)memInfo.ullAvailPhys / (double)memInfo.ullTotalPhys) * 100.0;
  }
  return memory_dist_(gen_);
#else
  // Linux implementation - simplified
  return memory_dist_(gen_);
#endif
}

double MetricCollector::getFakeHealthValue() {
  // Generate a fake health value between 0.0 and 1.0
  // In a real system, this could be based on various health indicators
  return health_dist_(gen_);
}

} // namespace monitoring


#pragma once

#include "../shared/metric.h"
#include <vector>
#include <memory>
#include <chrono>
#include <random>

namespace monitoring {

class MetricCollector {
public:
  MetricCollector(const std::string& node_id);
  
  // Collect system metrics
  std::vector<std::unique_ptr<Metric>> collectMetrics();
  
  // Individual metric collection methods
  std::unique_ptr<Metric> collectCpuUsage();
  std::unique_ptr<Metric> collectMemoryUsage();
  std::unique_ptr<Metric> collectFakeHealth();
  
  // Configuration
  void setCollectionInterval(std::chrono::seconds interval) { 
    collection_interval_ = interval; 
  }
  std::chrono::seconds getCollectionInterval() const { 
    return collection_interval_; 
  }
  
private:
  std::string node_id_;
  std::chrono::seconds collection_interval_;
  std::random_device rd_;
  std::mt19937 gen_;
  std::uniform_real_distribution<double> cpu_dist_;
  std::uniform_real_distribution<double> memory_dist_;
  std::uniform_real_distribution<double> health_dist_;
  
  // System metric collection helpers
  double getCpuUsagePercent();
  double getMemoryUsagePercent();
  double getFakeHealthValue();
};

} // namespace monitoring


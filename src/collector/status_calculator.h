#pragma once

#include "../shared/status.h"
#include "../shared/metric.h"
#include <vector>
#include <memory>
#include <map>
#include <string>

namespace monitoring {

// Strategy pattern for different threshold strategies
class ThresholdStrategy {
public:
  virtual ~ThresholdStrategy() = default;
  virtual StatusLevel calculateStatus(const std::map<std::string, double>& metrics) = 0;
  virtual std::string getStatusMessage(const std::map<std::string, double>& metrics, StatusLevel level) = 0;
};

// Default threshold strategy
class DefaultThresholdStrategy : public ThresholdStrategy {
public:
  StatusLevel calculateStatus(const std::map<std::string, double>& metrics) override;
  std::string getStatusMessage(const std::map<std::string, double>& metrics, StatusLevel level) override;
  
private:
  static constexpr double CPU_WARNING_THRESHOLD = 80.0;
  static constexpr double CPU_CRITICAL_THRESHOLD = 95.0;
  static constexpr double MEMORY_WARNING_THRESHOLD = 85.0;
  static constexpr double MEMORY_CRITICAL_THRESHOLD = 95.0;
  static constexpr double HEALTH_WARNING_THRESHOLD = 0.7;
  static constexpr double HEALTH_CRITICAL_THRESHOLD = 0.3;
};

class StatusCalculator {
public:
  StatusCalculator();
  ~StatusCalculator();
  
  // Calculate status for a node based on its metrics
  std::unique_ptr<Status> calculateStatus(const std::string& node_id, 
                                         const std::vector<std::unique_ptr<Metric>>& metrics);
  
  // Set threshold strategy
  void setThresholdStrategy(std::unique_ptr<ThresholdStrategy> strategy);
  
  // Get current strategy
  ThresholdStrategy* getThresholdStrategy() const { return strategy_.get(); }
  
private:
  std::unique_ptr<ThresholdStrategy> strategy_;
  std::map<std::string, double> extractMetricsMap(const std::vector<std::unique_ptr<Metric>>& metrics);
};

} // namespace monitoring


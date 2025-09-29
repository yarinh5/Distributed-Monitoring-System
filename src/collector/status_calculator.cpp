#include "status_calculator.h"
#include <sstream>
#include <algorithm>

namespace monitoring {

StatusLevel DefaultThresholdStrategy::calculateStatus(const std::map<std::string, double>& metrics) {
  StatusLevel worst_level = StatusLevel::OK;
  
  // Check CPU usage
  auto cpu_it = metrics.find("cpu_usage");
  if (cpu_it != metrics.end()) {
    double cpu_usage = cpu_it->second;
    if (cpu_usage >= CPU_CRITICAL_THRESHOLD) {
      worst_level = StatusLevel::CRITICAL;
    } else if (cpu_usage >= CPU_WARNING_THRESHOLD && worst_level < StatusLevel::WARNING) {
      worst_level = StatusLevel::WARNING;
    }
  }
  
  // Check memory usage
  auto memory_it = metrics.find("memory_usage");
  if (memory_it != metrics.end()) {
    double memory_usage = memory_it->second;
    if (memory_usage >= MEMORY_CRITICAL_THRESHOLD) {
      worst_level = StatusLevel::CRITICAL;
    } else if (memory_usage >= MEMORY_WARNING_THRESHOLD && worst_level < StatusLevel::WARNING) {
      worst_level = StatusLevel::WARNING;
    }
  }
  
  // Check health score
  auto health_it = metrics.find("fake_health");
  if (health_it != metrics.end()) {
    double health_score = health_it->second;
    if (health_score <= HEALTH_CRITICAL_THRESHOLD) {
      worst_level = StatusLevel::CRITICAL;
    } else if (health_score <= HEALTH_WARNING_THRESHOLD && worst_level < StatusLevel::WARNING) {
      worst_level = StatusLevel::WARNING;
    }
  }
  
  return worst_level;
}

std::string DefaultThresholdStrategy::getStatusMessage(const std::map<std::string, double>& metrics, StatusLevel level) {
  std::ostringstream oss;
  
  switch (level) {
    case StatusLevel::OK:
      oss << "All systems operational";
      break;
      
    case StatusLevel::WARNING:
      oss << "Warning conditions detected: ";
      {
        bool first = true;
        auto cpu_it = metrics.find("cpu_usage");
        if (cpu_it != metrics.end() && cpu_it->second >= CPU_WARNING_THRESHOLD) {
          if (!first) oss << ", ";
          oss << "CPU: " << std::fixed << std::setprecision(1) << cpu_it->second << "%";
          first = false;
        }
        
        auto memory_it = metrics.find("memory_usage");
        if (memory_it != metrics.end() && memory_it->second >= MEMORY_WARNING_THRESHOLD) {
          if (!first) oss << ", ";
          oss << "Memory: " << std::fixed << std::setprecision(1) << memory_it->second << "%";
          first = false;
        }
        
        auto health_it = metrics.find("fake_health");
        if (health_it != metrics.end() && health_it->second <= HEALTH_WARNING_THRESHOLD) {
          if (!first) oss << ", ";
          oss << "Health: " << std::fixed << std::setprecision(2) << health_it->second;
          first = false;
        }
      }
      break;
      
    case StatusLevel::CRITICAL:
      oss << "Critical conditions detected: ";
      {
        bool first = true;
        auto cpu_it = metrics.find("cpu_usage");
        if (cpu_it != metrics.end() && cpu_it->second >= CPU_CRITICAL_THRESHOLD) {
          if (!first) oss << ", ";
          oss << "CPU: " << std::fixed << std::setprecision(1) << cpu_it->second << "%";
          first = false;
        }
        
        auto memory_it = metrics.find("memory_usage");
        if (memory_it != metrics.end() && memory_it->second >= MEMORY_CRITICAL_THRESHOLD) {
          if (!first) oss << ", ";
          oss << "Memory: " << std::fixed << std::setprecision(1) << memory_it->second << "%";
          first = false;
        }
        
        auto health_it = metrics.find("fake_health");
        if (health_it != metrics.end() && health_it->second <= HEALTH_CRITICAL_THRESHOLD) {
          if (!first) oss << ", ";
          oss << "Health: " << std::fixed << std::setprecision(2) << health_it->second;
          first = false;
        }
      }
      break;
      
    default:
      oss << "Unknown status";
      break;
  }
  
  return oss.str();
}

StatusCalculator::StatusCalculator() 
  : strategy_(std::make_unique<DefaultThresholdStrategy>()) {
}

StatusCalculator::~StatusCalculator() = default;

std::unique_ptr<Status> StatusCalculator::calculateStatus(const std::string& node_id, 
                                                         const std::vector<std::unique_ptr<Metric>>& metrics) {
  if (!strategy_) {
    throw std::runtime_error("No threshold strategy set");
  }
  
  auto metrics_map = extractMetricsMap(metrics);
  StatusLevel level = strategy_->calculateStatus(metrics_map);
  std::string message = strategy_->getStatusMessage(metrics_map, level);
  
  auto status = std::make_unique<Status>(node_id, level, message);
  
  // Add individual metrics to status
  for (const auto& [name, value] : metrics_map) {
    status->addMetric(name, value);
  }
  
  return status;
}

void StatusCalculator::setThresholdStrategy(std::unique_ptr<ThresholdStrategy> strategy) {
  strategy_ = std::move(strategy);
}

std::map<std::string, double> StatusCalculator::extractMetricsMap(const std::vector<std::unique_ptr<Metric>>& metrics) {
  std::map<std::string, double> metrics_map;
  
  for (const auto& metric : metrics) {
    if (metric && metric->isValid()) {
      metrics_map[metric->getName()] = metric->getValue();
    }
  }
  
  return metrics_map;
}

} // namespace monitoring


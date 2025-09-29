#pragma once

#include <string>
#include <chrono>
#include <map>
#include <memory>

namespace monitoring {

enum class StatusLevel {
  UNKNOWN = 0,
  OK = 1,
  WARNING = 2,
  CRITICAL = 3
};

class Status {
public:
  Status(const std::string& node_id, StatusLevel level, const std::string& message);
  
  // Getters
  const std::string& getNodeId() const { return node_id_; }
  StatusLevel getLevel() const { return level_; }
  const std::string& getMessage() const { return message_; }
  std::chrono::system_clock::time_point getTimestamp() const { return timestamp_; }
  const std::map<std::string, double>& getMetrics() const { return metrics_; }
  
  // Setters
  void setLevel(StatusLevel level) { level_ = level; }
  void setMessage(const std::string& message) { message_ = message; }
  void setTimestamp(std::chrono::system_clock::time_point timestamp) { 
    timestamp_ = timestamp; 
  }
  void addMetric(const std::string& name, double value) { 
    metrics_[name] = value; 
  }
  
  // Utility methods
  std::string toString() const;
  std::string getLevelString() const;
  bool isHealthy() const { return level_ == StatusLevel::OK; }
  bool isWarning() const { return level_ == StatusLevel::WARNING; }
  bool isCritical() const { return level_ == StatusLevel::CRITICAL; }
  
private:
  std::string node_id_;
  StatusLevel level_;
  std::string message_;
  std::chrono::system_clock::time_point timestamp_;
  std::map<std::string, double> metrics_;
};

} // namespace monitoring


#pragma once

#include <string>
#include <chrono>
#include <memory>

namespace monitoring {

class Metric {
public:
  Metric(const std::string& name, double value, const std::string& unit, const std::string& node_id);
  
  // Getters
  const std::string& getName() const { return name_; }
  double getValue() const { return value_; }
  const std::string& getUnit() const { return unit_; }
  const std::string& getNodeId() const { return node_id_; }
  std::chrono::system_clock::time_point getTimestamp() const { return timestamp_; }
  
  // Setters
  void setValue(double value) { value_ = value; }
  void setTimestamp(std::chrono::system_clock::time_point timestamp) { timestamp_ = timestamp; }
  
  // Utility methods
  std::string toString() const;
  bool isValid() const;
  
private:
  std::string name_;
  double value_;
  std::string unit_;
  std::string node_id_;
  std::chrono::system_clock::time_point timestamp_;
};

} // namespace monitoring


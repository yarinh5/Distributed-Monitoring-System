#include "metric.h"
#include <sstream>
#include <iomanip>

namespace monitoring {

Metric::Metric(const std::string& name, double value, const std::string& unit, const std::string& node_id)
  : name_(name), value_(value), unit_(unit), node_id_(node_id), 
    timestamp_(std::chrono::system_clock::now()) {
}

std::string Metric::toString() const {
  std::ostringstream oss;
  auto time_t = std::chrono::system_clock::to_time_t(timestamp_);
  oss << "Metric{name=" << name_ 
      << ", value=" << std::fixed << std::setprecision(2) << value_
      << ", unit=" << unit_
      << ", node_id=" << node_id_
      << ", timestamp=" << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S")
      << "}";
  return oss.str();
}

bool Metric::isValid() const {
  return !name_.empty() && !node_id_.empty() && !unit_.empty();
}

} // namespace monitoring


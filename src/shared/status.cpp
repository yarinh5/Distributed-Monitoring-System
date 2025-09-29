#include "status.h"
#include <sstream>
#include <iomanip>

namespace monitoring {

Status::Status(const std::string& node_id, StatusLevel level, const std::string& message)
  : node_id_(node_id), level_(level), message_(message), 
    timestamp_(std::chrono::system_clock::now()) {
}

std::string Status::toString() const {
  std::ostringstream oss;
  auto time_t = std::chrono::system_clock::to_time_t(timestamp_);
  oss << "Status{node_id=" << node_id_ 
      << ", level=" << getLevelString()
      << ", message=" << message_
      << ", timestamp=" << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S")
      << ", metrics_count=" << metrics_.size()
      << "}";
  return oss.str();
}

std::string Status::getLevelString() const {
  switch (level_) {
    case StatusLevel::UNKNOWN: return "UNKNOWN";
    case StatusLevel::OK: return "OK";
    case StatusLevel::WARNING: return "WARNING";
    case StatusLevel::CRITICAL: return "CRITICAL";
    default: return "UNKNOWN";
  }
}

} // namespace monitoring


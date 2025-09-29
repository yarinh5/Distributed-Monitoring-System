#include "node.h"
#include <sstream>
#include <iomanip>

namespace monitoring {

Node::Node(const std::string& id, const std::string& name, const std::string& ip_address)
  : id_(id), name_(name), ip_address_(ip_address), 
    last_seen_(std::chrono::system_clock::now()), is_online_(true) {
}

void Node::updateHeartbeat() {
  last_seen_ = std::chrono::system_clock::now();
  is_online_ = true;
}

std::string Node::toString() const {
  std::ostringstream oss;
  auto time_t = std::chrono::system_clock::to_time_t(last_seen_);
  oss << "Node{id=" << id_ 
      << ", name=" << name_
      << ", ip=" << ip_address_
      << ", last_seen=" << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S")
      << ", online=" << (is_online_ ? "true" : "false")
      << "}";
  return oss.str();
}

bool Node::isStale(std::chrono::seconds timeout) const {
  auto now = std::chrono::system_clock::now();
  return (now - last_seen_) > timeout;
}

} // namespace monitoring


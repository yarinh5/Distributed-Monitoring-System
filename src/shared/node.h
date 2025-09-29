#pragma once

#include <string>
#include <chrono>
#include <memory>

namespace monitoring {

class Node {
public:
  Node(const std::string& id, const std::string& name, const std::string& ip_address);
  
  // Getters
  const std::string& getId() const { return id_; }
  const std::string& getName() const { return name_; }
  const std::string& getIpAddress() const { return ip_address_; }
  std::chrono::system_clock::time_point getLastSeen() const { return last_seen_; }
  bool isOnline() const { return is_online_; }
  
  // Setters
  void setName(const std::string& name) { name_ = name; }
  void setIpAddress(const std::string& ip_address) { ip_address_ = ip_address; }
  void setLastSeen(std::chrono::system_clock::time_point last_seen) { 
    last_seen_ = last_seen; 
  }
  void setOnline(bool online) { is_online_ = online; }
  
  // Utility methods
  void updateHeartbeat();
  std::string toString() const;
  bool isStale(std::chrono::seconds timeout = std::chrono::seconds(30)) const;
  
private:
  std::string id_;
  std::string name_;
  std::string ip_address_;
  std::chrono::system_clock::time_point last_seen_;
  bool is_online_;
};

} // namespace monitoring


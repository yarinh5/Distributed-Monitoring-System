#pragma once

#include "../shared/node.h"
#include "metric_collector.h"
#include <memory>
#include <thread>
#include <atomic>
#include <chrono>

namespace monitoring {

class GrpcClient; // Forward declaration

class Agent {
public:
  Agent(const std::string& node_id, const std::string& node_name, 
        const std::string& collector_address);
  ~Agent();
  
  // Control methods
  void start();
  void stop();
  bool isRunning() const { return running_; }
  
  // Configuration
  void setCollectionInterval(std::chrono::seconds interval);
  void setCollectorAddress(const std::string& address);
  
  // Node information
  const Node& getNode() const { return *node_; }
  
private:
  void collectionLoop();
  void sendMetrics();
  void registerWithCollector();
  void sendHeartbeat();
  
  std::unique_ptr<Node> node_;
  std::unique_ptr<MetricCollector> metric_collector_;
  std::unique_ptr<GrpcClient> grpc_client_;
  
  std::thread collection_thread_;
  std::thread heartbeat_thread_;
  std::atomic<bool> running_;
  std::atomic<bool> should_stop_;
  
  std::chrono::seconds collection_interval_;
  std::chrono::seconds heartbeat_interval_;
  std::string collector_address_;
};

} // namespace monitoring


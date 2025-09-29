#include "agent.h"
#include "../infra/grpc_client.h"
#include <iostream>
#include <chrono>

namespace monitoring {

Agent::Agent(const std::string& node_id, const std::string& node_name, 
             const std::string& collector_address)
  : node_(std::make_unique<Node>(node_id, node_name, "127.0.0.1")),
    metric_collector_(std::make_unique<MetricCollector>(node_id)),
    grpc_client_(std::make_unique<GrpcClient>(collector_address)),
    running_(false), should_stop_(false),
    collection_interval_(std::chrono::seconds(2)),
    heartbeat_interval_(std::chrono::seconds(10)),
    collector_address_(collector_address) {
}

Agent::~Agent() {
  stop();
}

void Agent::start() {
  if (running_) {
    return;
  }
  
  running_ = true;
  should_stop_ = false;
  
  // Register with collector
  registerWithCollector();
  
  // Start collection thread
  collection_thread_ = std::thread(&Agent::collectionLoop, this);
  
  // Start heartbeat thread
  heartbeat_thread_ = std::thread([this]() {
    while (!should_stop_) {
      std::this_thread::sleep_for(heartbeat_interval_);
      if (!should_stop_) {
        sendHeartbeat();
      }
    }
  });
  
  std::cout << "Agent started for node: " << node_->getId() << std::endl;
}

void Agent::stop() {
  if (!running_) {
    return;
  }
  
  should_stop_ = true;
  running_ = false;
  
  if (collection_thread_.joinable()) {
    collection_thread_.join();
  }
  
  if (heartbeat_thread_.joinable()) {
    heartbeat_thread_.join();
  }
  
  std::cout << "Agent stopped for node: " << node_->getId() << std::endl;
}

void Agent::setCollectionInterval(std::chrono::seconds interval) {
  collection_interval_ = interval;
  if (metric_collector_) {
    metric_collector_->setCollectionInterval(interval);
  }
}

void Agent::setCollectorAddress(const std::string& address) {
  collector_address_ = address;
  if (grpc_client_) {
    grpc_client_ = std::make_unique<GrpcClient>(address);
  }
}

void Agent::collectionLoop() {
  while (!should_stop_) {
    try {
      sendMetrics();
    } catch (const std::exception& e) {
      std::cerr << "Error in collection loop: " << e.what() << std::endl;
    }
    
    std::this_thread::sleep_for(collection_interval_);
  }
}

void Agent::sendMetrics() {
  auto metrics = metric_collector_->collectMetrics();
  if (!metrics.empty()) {
    grpc_client_->sendMetrics(node_->getId(), metrics);
  }
}

void Agent::registerWithCollector() {
  try {
    grpc_client_->registerNode(*node_);
    std::cout << "Successfully registered node: " << node_->getId() << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "Failed to register node: " << e.what() << std::endl;
  }
}

void Agent::sendHeartbeat() {
  try {
    node_->updateHeartbeat();
    grpc_client_->sendHeartbeat(*node_);
  } catch (const std::exception& e) {
    std::cerr << "Failed to send heartbeat: " << e.what() << std::endl;
  }
}

} // namespace monitoring


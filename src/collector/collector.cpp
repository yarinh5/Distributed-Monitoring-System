#include "collector.h"
#include <algorithm>
#include <iostream>

namespace monitoring {

// Default metric processor implementation
class DefaultMetricProcessor : public MetricProcessor {
public:
  DefaultMetricProcessor(std::unique_ptr<StatusCalculator> calculator)
    : calculator_(std::move(calculator)) {}
  
protected:
  std::unique_ptr<Status> calculateStatus(const std::string& node_id, 
                                         const std::vector<std::unique_ptr<Metric>>& metrics) override {
    if (!calculator_) {
      throw std::runtime_error("No status calculator available");
    }
    return calculator_->calculateStatus(node_id, metrics);
  }
  
private:
  std::unique_ptr<StatusCalculator> calculator_;
};

Collector::Collector()
  : should_stop_cleanup_(false), start_time_(std::chrono::system_clock::now()) {
  
  // Initialize with default components
  status_calculator_ = std::make_unique<StatusCalculator>();
  metric_processor_ = std::make_unique<DefaultMetricProcessor>(
    std::make_unique<StatusCalculator>()
  );
  
  // Start cleanup thread
  cleanup_thread_ = std::thread(&Collector::cleanupStaleNodesLoop, this);
}

Collector::~Collector() {
  should_stop_cleanup_ = true;
  if (cleanup_thread_.joinable()) {
    cleanup_thread_.join();
  }
}

void Collector::registerNode(const Node& node) {
  std::lock_guard<std::mutex> lock(nodes_mutex_);
  nodes_[node.getId()] = std::make_unique<Node>(node);
  std::cout << "Registered node: " << node.getId() << std::endl;
}

void Collector::updateNodeHeartbeat(const Node& node) {
  std::lock_guard<std::mutex> lock(nodes_mutex_);
  auto it = nodes_.find(node.getId());
  if (it != nodes_.end()) {
    it->second->updateHeartbeat();
  } else {
    // Auto-register if not found
    registerNode(node);
  }
}

std::vector<std::unique_ptr<Node>> Collector::getNodes() const {
  std::lock_guard<std::mutex> lock(nodes_mutex_);
  std::vector<std::unique_ptr<Node>> result;
  
  for (const auto& [id, node] : nodes_) {
    result.push_back(std::make_unique<Node>(*node));
  }
  
  return result;
}

std::unique_ptr<Node> Collector::getNode(const std::string& node_id) const {
  std::lock_guard<std::mutex> lock(nodes_mutex_);
  auto it = nodes_.find(node_id);
  if (it != nodes_.end()) {
    return std::make_unique<Node>(*it->second);
  }
  return nullptr;
}

void Collector::processMetrics(const std::string& node_id, 
                              const std::vector<std::unique_ptr<Metric>>& metrics) {
  if (!metric_processor_) {
    throw std::runtime_error("No metric processor available");
  }
  
  auto status = metric_processor_->processMetrics(node_id, metrics);
  if (status) {
    // Store status
    {
      std::lock_guard<std::mutex> lock(statuses_mutex_);
      statuses_[node_id].push_back(std::move(status));
      
      // Keep only last 100 statuses per node
      if (statuses_[node_id].size() > 100) {
        statuses_[node_id].erase(statuses_[node_id].begin());
      }
    }
    
    // Notify observers
    notifyObservers(*statuses_[node_id].back());
  }
}

std::vector<std::unique_ptr<Status>> Collector::getStatuses(const std::string& node_id) const {
  std::lock_guard<std::mutex> lock(statuses_mutex_);
  
  if (node_id.empty()) {
    // Return all statuses
    std::vector<std::unique_ptr<Status>> all_statuses;
    for (const auto& [id, statuses] : statuses_) {
      for (const auto& status : statuses) {
        all_statuses.push_back(std::make_unique<Status>(*status));
      }
    }
    return all_statuses;
  } else {
    // Return statuses for specific node
    auto it = statuses_.find(node_id);
    if (it != statuses_.end()) {
      std::vector<std::unique_ptr<Status>> result;
      for (const auto& status : it->second) {
        result.push_back(std::make_unique<Status>(*status));
      }
      return result;
    }
    return {};
  }
}

std::unique_ptr<Status> Collector::getLatestStatus(const std::string& node_id) const {
  std::lock_guard<std::mutex> lock(statuses_mutex_);
  auto it = statuses_.find(node_id);
  if (it != statuses_.end() && !it->second.empty()) {
    return std::make_unique<Status>(*it->second.back());
  }
  return nullptr;
}

void Collector::addObserver(std::shared_ptr<StatusObserver> observer) {
  std::lock_guard<std::mutex> lock(observers_mutex_);
  observers_.push_back(observer);
}

void Collector::removeObserver(std::shared_ptr<StatusObserver> observer) {
  std::lock_guard<std::mutex> lock(observers_mutex_);
  observers_.erase(
    std::remove(observers_.begin(), observers_.end(), observer),
    observers_.end()
  );
}

void Collector::setStatusCalculator(std::unique_ptr<StatusCalculator> calculator) {
  status_calculator_ = std::move(calculator);
}

void Collector::setMetricProcessor(std::unique_ptr<MetricProcessor> processor) {
  metric_processor_ = std::move(processor);
}

size_t Collector::getNodeCount() const {
  std::lock_guard<std::mutex> lock(nodes_mutex_);
  return nodes_.size();
}

size_t Collector::getStatusCount() const {
  std::lock_guard<std::mutex> lock(statuses_mutex_);
  size_t total = 0;
  for (const auto& [id, statuses] : statuses_) {
    total += statuses.size();
  }
  return total;
}

double Collector::getUptime() const {
  auto now = std::chrono::system_clock::now();
  auto duration = std::chrono::duration_cast<std::chrono::seconds>(now - start_time_);
  return duration.count();
}

void Collector::cleanupStaleNodes(std::chrono::seconds timeout) {
  std::lock_guard<std::mutex> lock(nodes_mutex_);
  
  auto it = nodes_.begin();
  while (it != nodes_.end()) {
    if (it->second->isStale(timeout)) {
      std::cout << "Removing stale node: " << it->first << std::endl;
      it = nodes_.erase(it);
    } else {
      ++it;
    }
  }
}

void Collector::notifyObservers(const Status& status) {
  std::lock_guard<std::mutex> lock(observers_mutex_);
  
  for (const auto& observer : observers_) {
    try {
      observer->onStatusChanged(status);
    } catch (const std::exception& e) {
      std::cerr << "Error notifying observer: " << e.what() << std::endl;
    }
  }
}

void Collector::cleanupStaleNodesLoop() {
  while (!should_stop_cleanup_) {
    std::this_thread::sleep_for(std::chrono::seconds(30));
    if (!should_stop_cleanup_) {
      cleanupStaleNodes();
    }
  }
}

} // namespace monitoring


#pragma once

#include "../shared/node.h"
#include "../shared/metric.h"
#include "../shared/status.h"
#include "status_calculator.h"
#include <memory>
#include <unordered_map>
#include <vector>
#include <mutex>
#include <thread>
#include <atomic>
#include <chrono>

namespace monitoring {

// Observer pattern for status notifications
class StatusObserver {
public:
  virtual ~StatusObserver() = default;
  virtual void onStatusChanged(const Status& status) = 0;
};

// Template Method pattern for metric processing pipeline
class MetricProcessor {
public:
  virtual ~MetricProcessor() = default;
  
  // Template method defining the processing pipeline
  std::unique_ptr<Status> processMetrics(const std::string& node_id, 
                                        const std::vector<std::unique_ptr<Metric>>& metrics);
  
protected:
  // Steps that can be overridden by subclasses
  virtual void preProcess(const std::string& node_id, 
                         const std::vector<std::unique_ptr<Metric>>& metrics) {}
  virtual std::unique_ptr<Status> calculateStatus(const std::string& node_id, 
                                                 const std::vector<std::unique_ptr<Metric>>& metrics) = 0;
  virtual void postProcess(const Status& status) {}
};

class Collector {
public:
  Collector();
  ~Collector();
  
  // Node management
  void registerNode(const Node& node);
  void updateNodeHeartbeat(const Node& node);
  std::vector<std::unique_ptr<Node>> getNodes() const;
  std::unique_ptr<Node> getNode(const std::string& node_id) const;
  
  // Metric processing
  void processMetrics(const std::string& node_id, 
                     const std::vector<std::unique_ptr<Metric>>& metrics);
  
  // Status management
  std::vector<std::unique_ptr<Status>> getStatuses(const std::string& node_id = "") const;
  std::unique_ptr<Status> getLatestStatus(const std::string& node_id) const;
  
  // Observer pattern
  void addObserver(std::shared_ptr<StatusObserver> observer);
  void removeObserver(std::shared_ptr<StatusObserver> observer);
  
  // Configuration
  void setStatusCalculator(std::unique_ptr<StatusCalculator> calculator);
  void setMetricProcessor(std::unique_ptr<MetricProcessor> processor);
  
  // Statistics
  size_t getNodeCount() const;
  size_t getStatusCount() const;
  double getUptime() const;
  
  // Cleanup
  void cleanupStaleNodes(std::chrono::seconds timeout = std::chrono::seconds(60));
  
private:
  void notifyObservers(const Status& status);
  void cleanupStaleNodesLoop();
  
  mutable std::mutex nodes_mutex_;
  mutable std::mutex statuses_mutex_;
  mutable std::mutex observers_mutex_;
  
  std::unordered_map<std::string, std::unique_ptr<Node>> nodes_;
  std::unordered_map<std::string, std::vector<std::unique_ptr<Status>>> statuses_;
  std::vector<std::shared_ptr<StatusObserver>> observers_;
  
  std::unique_ptr<StatusCalculator> status_calculator_;
  std::unique_ptr<MetricProcessor> metric_processor_;
  
  std::thread cleanup_thread_;
  std::atomic<bool> should_stop_cleanup_;
  std::chrono::system_clock::time_point start_time_;
};

} // namespace monitoring


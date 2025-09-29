#include <gtest/gtest.h>
#include "../src/collector/collector.h"
#include "../src/collector/status_calculator.h"
#include "../src/shared/metric.h"
#include "../src/shared/node.h"
#include <memory>

using namespace monitoring;

class TestStatusObserver : public StatusObserver {
public:
  void onStatusChanged(const Status& status) override {
    last_status_ = std::make_unique<Status>(status);
    notification_count_++;
  }
  
  std::unique_ptr<Status> last_status_;
  int notification_count_ = 0;
};

class CollectorTest : public ::testing::Test {
protected:
  void SetUp() override {
    collector_ = std::make_unique<Collector>();
    observer_ = std::make_shared<TestStatusObserver>();
    collector_->addObserver(observer_);
  }
  
  std::unique_ptr<Collector> collector_;
  std::shared_ptr<TestStatusObserver> observer_;
};

TEST_F(CollectorTest, NodeRegistration) {
  Node node("test-node-001", "Test Node", "192.168.1.100");
  collector_->registerNode(node);
  
  EXPECT_EQ(collector_->getNodeCount(), 1);
  
  auto retrieved_node = collector_->getNode("test-node-001");
  EXPECT_TRUE(retrieved_node);
  EXPECT_EQ(retrieved_node->getId(), "test-node-001");
  EXPECT_EQ(retrieved_node->getName(), "Test Node");
}

TEST_F(CollectorTest, NodeHeartbeat) {
  Node node("test-node-001", "Test Node", "192.168.1.100");
  collector_->registerNode(node);
  
  // Update heartbeat
  node.updateHeartbeat();
  collector_->updateNodeHeartbeat(node);
  
  auto retrieved_node = collector_->getNode("test-node-001");
  EXPECT_TRUE(retrieved_node);
  EXPECT_TRUE(retrieved_node->isOnline());
}

TEST_F(CollectorTest, MetricProcessing) {
  Node node("test-node-001", "Test Node", "192.168.1.100");
  collector_->registerNode(node);
  
  // Create test metrics
  std::vector<std::unique_ptr<Metric>> metrics;
  metrics.push_back(std::make_unique<Metric>("cpu_usage", 85.0, "percent", "test-node-001"));
  metrics.push_back(std::make_unique<Metric>("memory_usage", 90.0, "percent", "test-node-001"));
  metrics.push_back(std::make_unique<Metric>("fake_health", 0.5, "score", "test-node-001"));
  
  // Process metrics
  collector_->processMetrics("test-node-001", metrics);
  
  // Check that status was created
  auto statuses = collector_->getStatuses("test-node-001");
  EXPECT_FALSE(statuses.empty());
  
  auto latest_status = collector_->getLatestStatus("test-node-001");
  EXPECT_TRUE(latest_status);
  EXPECT_EQ(latest_status->getNodeId(), "test-node-001");
  
  // Check observer notification
  EXPECT_EQ(observer_->notification_count_, 1);
  EXPECT_TRUE(observer_->last_status_);
  EXPECT_EQ(observer_->last_status_->getNodeId(), "test-node-001");
}

TEST_F(CollectorTest, StatusQueries) {
  Node node("test-node-001", "Test Node", "192.168.1.100");
  collector_->registerNode(node);
  
  // Process some metrics
  std::vector<std::unique_ptr<Metric>> metrics;
  metrics.push_back(std::make_unique<Metric>("cpu_usage", 75.0, "percent", "test-node-001"));
  collector_->processMetrics("test-node-001", metrics);
  
  // Test specific node query
  auto statuses = collector_->getStatuses("test-node-001");
  EXPECT_EQ(statuses.size(), 1);
  
  // Test all nodes query
  auto all_statuses = collector_->getStatuses();
  EXPECT_EQ(all_statuses.size(), 1);
}

TEST_F(CollectorTest, Statistics) {
  Node node("test-node-001", "Test Node", "192.168.1.100");
  collector_->registerNode(node);
  
  EXPECT_EQ(collector_->getNodeCount(), 1);
  EXPECT_GE(collector_->getUptime(), 0.0);
}

class StatusCalculatorTest : public ::testing::Test {
protected:
  void SetUp() override {
    calculator_ = std::make_unique<StatusCalculator>();
  }
  
  std::unique_ptr<StatusCalculator> calculator_;
};

TEST_F(StatusCalculatorTest, OKStatus) {
  std::vector<std::unique_ptr<Metric>> metrics;
  metrics.push_back(std::make_unique<Metric>("cpu_usage", 50.0, "percent", "test-node"));
  metrics.push_back(std::make_unique<Metric>("memory_usage", 60.0, "percent", "test-node"));
  metrics.push_back(std::make_unique<Metric>("fake_health", 0.9, "score", "test-node"));
  
  auto status = calculator_->calculateStatus("test-node", metrics);
  EXPECT_TRUE(status);
  EXPECT_EQ(status->getLevel(), StatusLevel::OK);
  EXPECT_TRUE(status->isHealthy());
}

TEST_F(StatusCalculatorTest, WarningStatus) {
  std::vector<std::unique_ptr<Metric>> metrics;
  metrics.push_back(std::make_unique<Metric>("cpu_usage", 85.0, "percent", "test-node"));
  metrics.push_back(std::make_unique<Metric>("memory_usage", 60.0, "percent", "test-node"));
  metrics.push_back(std::make_unique<Metric>("fake_health", 0.9, "score", "test-node"));
  
  auto status = calculator_->calculateStatus("test-node", metrics);
  EXPECT_TRUE(status);
  EXPECT_EQ(status->getLevel(), StatusLevel::WARNING);
  EXPECT_TRUE(status->isWarning());
}

TEST_F(StatusCalculatorTest, CriticalStatus) {
  std::vector<std::unique_ptr<Metric>> metrics;
  metrics.push_back(std::make_unique<Metric>("cpu_usage", 98.0, "percent", "test-node"));
  metrics.push_back(std::make_unique<Metric>("memory_usage", 60.0, "percent", "test-node"));
  metrics.push_back(std::make_unique<Metric>("fake_health", 0.9, "score", "test-node"));
  
  auto status = calculator_->calculateStatus("test-node", metrics);
  EXPECT_TRUE(status);
  EXPECT_EQ(status->getLevel(), StatusLevel::CRITICAL);
  EXPECT_TRUE(status->isCritical());
}


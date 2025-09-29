#include <gtest/gtest.h>
#include "../src/agent/metric_collector.h"
#include <chrono>
#include <thread>

using namespace monitoring;

class MetricCollectorTest : public ::testing::Test {
protected:
  void SetUp() override {
    collector_ = std::make_unique<MetricCollector>("test-node-001");
  }
  
  std::unique_ptr<MetricCollector> collector_;
};

TEST_F(MetricCollectorTest, Constructor) {
  EXPECT_EQ(collector_->getCollectionInterval(), std::chrono::seconds(2));
}

TEST_F(MetricCollectorTest, CollectionInterval) {
  collector_->setCollectionInterval(std::chrono::seconds(5));
  EXPECT_EQ(collector_->getCollectionInterval(), std::chrono::seconds(5));
}

TEST_F(MetricCollectorTest, CollectMetrics) {
  auto metrics = collector_->collectMetrics();
  
  // Should collect at least 3 metrics (CPU, Memory, Health)
  EXPECT_GE(metrics.size(), 3);
  
  // Check that all metrics are valid
  for (const auto& metric : metrics) {
    EXPECT_TRUE(metric->isValid());
    EXPECT_EQ(metric->getNodeId(), "test-node-001");
  }
}

TEST_F(MetricCollectorTest, IndividualMetrics) {
  auto cpu_metric = collector_->collectCpuUsage();
  EXPECT_TRUE(cpu_metric);
  EXPECT_EQ(cpu_metric->getName(), "cpu_usage");
  EXPECT_EQ(cpu_metric->getUnit(), "percent");
  EXPECT_GE(cpu_metric->getValue(), 0.0);
  EXPECT_LE(cpu_metric->getValue(), 100.0);
  
  auto memory_metric = collector_->collectMemoryUsage();
  EXPECT_TRUE(memory_metric);
  EXPECT_EQ(memory_metric->getName(), "memory_usage");
  EXPECT_EQ(memory_metric->getUnit(), "percent");
  EXPECT_GE(memory_metric->getValue(), 0.0);
  EXPECT_LE(memory_metric->getValue(), 100.0);
  
  auto health_metric = collector_->collectFakeHealth();
  EXPECT_TRUE(health_metric);
  EXPECT_EQ(health_metric->getName(), "fake_health");
  EXPECT_EQ(health_metric->getUnit(), "score");
  EXPECT_GE(health_metric->getValue(), 0.0);
  EXPECT_LE(health_metric->getValue(), 1.0);
}


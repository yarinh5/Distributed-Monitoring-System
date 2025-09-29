#include <gtest/gtest.h>
#include "../src/shared/metric.h"
#include <chrono>

using namespace monitoring;

class MetricTest : public ::testing::Test {
protected:
  void SetUp() override {
    metric_ = std::make_unique<Metric>("cpu_usage", 75.5, "percent", "node-001");
  }
  
  std::unique_ptr<Metric> metric_;
};

TEST_F(MetricTest, Constructor) {
  EXPECT_EQ(metric_->getName(), "cpu_usage");
  EXPECT_EQ(metric_->getValue(), 75.5);
  EXPECT_EQ(metric_->getUnit(), "percent");
  EXPECT_EQ(metric_->getNodeId(), "node-001");
  EXPECT_TRUE(metric_->isValid());
}

TEST_F(MetricTest, Setters) {
  metric_->setValue(85.0);
  EXPECT_EQ(metric_->getValue(), 85.0);
  
  auto new_time = std::chrono::system_clock::now();
  metric_->setTimestamp(new_time);
  EXPECT_EQ(metric_->getTimestamp(), new_time);
}

TEST_F(MetricTest, Validity) {
  EXPECT_TRUE(metric_->isValid());
  
  // Test invalid metric
  Metric invalid_metric("", 0.0, "", "");
  EXPECT_FALSE(invalid_metric.isValid());
}

TEST_F(MetricTest, ToString) {
  std::string str = metric_->toString();
  EXPECT_TRUE(str.find("cpu_usage") != std::string::npos);
  EXPECT_TRUE(str.find("75.5") != std::string::npos);
  EXPECT_TRUE(str.find("percent") != std::string::npos);
  EXPECT_TRUE(str.find("node-001") != std::string::npos);
}


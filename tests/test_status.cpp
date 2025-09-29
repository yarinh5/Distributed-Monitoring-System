#include <gtest/gtest.h>
#include "../src/shared/status.h"

using namespace monitoring;

class StatusTest : public ::testing::Test {
protected:
  void SetUp() override {
    status_ = std::make_unique<Status>("node-001", StatusLevel::WARNING, "High CPU usage");
  }
  
  std::unique_ptr<Status> status_;
};

TEST_F(StatusTest, Constructor) {
  EXPECT_EQ(status_->getNodeId(), "node-001");
  EXPECT_EQ(status_->getLevel(), StatusLevel::WARNING);
  EXPECT_EQ(status_->getMessage(), "High CPU usage");
}

TEST_F(StatusTest, Setters) {
  status_->setLevel(StatusLevel::CRITICAL);
  EXPECT_EQ(status_->getLevel(), StatusLevel::CRITICAL);
  
  status_->setMessage("Critical error");
  EXPECT_EQ(status_->getMessage(), "Critical error");
}

TEST_F(StatusTest, Metrics) {
  status_->addMetric("cpu_usage", 85.5);
  status_->addMetric("memory_usage", 90.0);
  
  const auto& metrics = status_->getMetrics();
  EXPECT_EQ(metrics.size(), 2);
  EXPECT_EQ(metrics.at("cpu_usage"), 85.5);
  EXPECT_EQ(metrics.at("memory_usage"), 90.0);
}

TEST_F(StatusTest, HealthChecks) {
  status_->setLevel(StatusLevel::OK);
  EXPECT_TRUE(status_->isHealthy());
  EXPECT_FALSE(status_->isWarning());
  EXPECT_FALSE(status_->isCritical());
  
  status_->setLevel(StatusLevel::WARNING);
  EXPECT_FALSE(status_->isHealthy());
  EXPECT_TRUE(status_->isWarning());
  EXPECT_FALSE(status_->isCritical());
  
  status_->setLevel(StatusLevel::CRITICAL);
  EXPECT_FALSE(status_->isHealthy());
  EXPECT_FALSE(status_->isWarning());
  EXPECT_TRUE(status_->isCritical());
}

TEST_F(StatusTest, LevelString) {
  status_->setLevel(StatusLevel::OK);
  EXPECT_EQ(status_->getLevelString(), "OK");
  
  status_->setLevel(StatusLevel::WARNING);
  EXPECT_EQ(status_->getLevelString(), "WARNING");
  
  status_->setLevel(StatusLevel::CRITICAL);
  EXPECT_EQ(status_->getLevelString(), "CRITICAL");
  
  status_->setLevel(StatusLevel::UNKNOWN);
  EXPECT_EQ(status_->getLevelString(), "UNKNOWN");
}

TEST_F(StatusTest, ToString) {
  status_->addMetric("cpu_usage", 85.5);
  std::string str = status_->toString();
  
  EXPECT_TRUE(str.find("node-001") != std::string::npos);
  EXPECT_TRUE(str.find("WARNING") != std::string::npos);
  EXPECT_TRUE(str.find("High CPU usage") != std::string::npos);
  EXPECT_TRUE(str.find("1") != std::string::npos); // metrics_count
}


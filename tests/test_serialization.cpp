#include <gtest/gtest.h>
#include "../src/shared/serialization.h"
#include "../src/shared/metric.h"
#include "../src/shared/node.h"
#include "../src/shared/status.h"
#include <chrono>

using namespace monitoring;

class SerializationTest : public ::testing::Test {
protected:
  void SetUp() override {
    // Create test objects
    metric_ = std::make_unique<Metric>("cpu_usage", 75.5, "percent", "node-001");
    node_ = std::make_unique<Node>("node-001", "Test Node", "192.168.1.100");
    status_ = std::make_unique<Status>("node-001", StatusLevel::WARNING, "High CPU usage");
    status_->addMetric("cpu_usage", 85.0);
  }
  
  std::unique_ptr<Metric> metric_;
  std::unique_ptr<Node> node_;
  std::unique_ptr<Status> status_;
};

TEST_F(SerializationTest, MetricSerialization) {
  MetricProto proto;
  Serialization::toProto(*metric_, proto);
  
  EXPECT_EQ(proto.name(), "cpu_usage");
  EXPECT_EQ(proto.value(), 75.5);
  EXPECT_EQ(proto.unit(), "percent");
  EXPECT_EQ(proto.node_id(), "node-001");
  
  // Test deserialization
  auto deserialized = Serialization::fromProto(proto);
  EXPECT_EQ(deserialized->getName(), metric_->getName());
  EXPECT_EQ(deserialized->getValue(), metric_->getValue());
  EXPECT_EQ(deserialized->getUnit(), metric_->getUnit());
  EXPECT_EQ(deserialized->getNodeId(), metric_->getNodeId());
}

TEST_F(SerializationTest, NodeSerialization) {
  NodeProto proto;
  Serialization::toProto(*node_, proto);
  
  EXPECT_EQ(proto.id(), "node-001");
  EXPECT_EQ(proto.name(), "Test Node");
  EXPECT_EQ(proto.ip_address(), "192.168.1.100");
  EXPECT_TRUE(proto.is_online());
  
  // Test deserialization
  auto deserialized = Serialization::fromProto(proto);
  EXPECT_EQ(deserialized->getId(), node_->getId());
  EXPECT_EQ(deserialized->getName(), node_->getName());
  EXPECT_EQ(deserialized->getIpAddress(), node_->getIpAddress());
  EXPECT_EQ(deserialized->isOnline(), node_->isOnline());
}

TEST_F(SerializationTest, StatusSerialization) {
  StatusProto proto;
  Serialization::toProto(*status_, proto);
  
  EXPECT_EQ(proto.node_id(), "node-001");
  EXPECT_EQ(proto.level(), StatusLevelProto::WARNING);
  EXPECT_EQ(proto.message(), "High CPU usage");
  EXPECT_EQ(proto.metrics().at("cpu_usage"), 85.0);
  
  // Test deserialization
  auto deserialized = Serialization::fromProto(proto);
  EXPECT_EQ(deserialized->getNodeId(), status_->getNodeId());
  EXPECT_EQ(deserialized->getLevel(), status_->getLevel());
  EXPECT_EQ(deserialized->getMessage(), status_->getMessage());
  EXPECT_EQ(deserialized->getMetrics().at("cpu_usage"), 85.0);
}

TEST_F(SerializationTest, MetricCollectionSerialization) {
  std::vector<std::unique_ptr<Metric>> metrics;
  metrics.push_back(std::make_unique<Metric>("cpu_usage", 75.0, "percent", "node-001"));
  metrics.push_back(std::make_unique<Metric>("memory_usage", 80.0, "percent", "node-001"));
  
  MetricCollectionProto proto;
  Serialization::toProto(metrics, "node-001", proto);
  
  EXPECT_EQ(proto.node_id(), "node-001");
  EXPECT_EQ(proto.metrics_size(), 2);
  EXPECT_EQ(proto.metrics(0).name(), "cpu_usage");
  EXPECT_EQ(proto.metrics(1).name(), "memory_usage");
  
  // Test deserialization
  auto deserialized = Serialization::fromProto(proto);
  EXPECT_EQ(deserialized.size(), 2);
  EXPECT_EQ(deserialized[0]->getName(), "cpu_usage");
  EXPECT_EQ(deserialized[1]->getName(), "memory_usage");
}

TEST_F(SerializationTest, TimestampConversion) {
  auto now = std::chrono::system_clock::now();
  int64_t timestamp = Serialization::toTimestamp(now);
  auto converted = Serialization::fromTimestamp(timestamp);
  
  // Allow for small differences due to precision
  auto diff = std::chrono::duration_cast<std::chrono::seconds>(now - converted);
  EXPECT_LE(diff.count(), 1);
}

TEST_F(SerializationTest, StatusLevelConversion) {
  // Test all status levels
  EXPECT_EQ(Serialization::fromProtoStatus(StatusLevelProto::UNKNOWN), StatusLevel::UNKNOWN);
  EXPECT_EQ(Serialization::fromProtoStatus(StatusLevelProto::OK), StatusLevel::OK);
  EXPECT_EQ(Serialization::fromProtoStatus(StatusLevelProto::WARNING), StatusLevel::WARNING);
  EXPECT_EQ(Serialization::fromProtoStatus(StatusLevelProto::CRITICAL), StatusLevel::CRITICAL);
  
  EXPECT_EQ(Serialization::toProtoStatus(StatusLevel::UNKNOWN), StatusLevelProto::UNKNOWN);
  EXPECT_EQ(Serialization::toProtoStatus(StatusLevel::OK), StatusLevelProto::OK);
  EXPECT_EQ(Serialization::toProtoStatus(StatusLevel::WARNING), StatusLevelProto::WARNING);
  EXPECT_EQ(Serialization::toProtoStatus(StatusLevel::CRITICAL), StatusLevelProto::CRITICAL);
}


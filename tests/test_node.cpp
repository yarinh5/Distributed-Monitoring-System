#include <gtest/gtest.h>
#include "../src/shared/node.h"
#include <chrono>
#include <thread>

using namespace monitoring;

class NodeTest : public ::testing::Test {
protected:
  void SetUp() override {
    node_ = std::make_unique<Node>("node-001", "Test Node", "192.168.1.100");
  }
  
  std::unique_ptr<Node> node_;
};

TEST_F(NodeTest, Constructor) {
  EXPECT_EQ(node_->getId(), "node-001");
  EXPECT_EQ(node_->getName(), "Test Node");
  EXPECT_EQ(node_->getIpAddress(), "192.168.1.100");
  EXPECT_TRUE(node_->isOnline());
}

TEST_F(NodeTest, Setters) {
  node_->setName("Updated Node");
  EXPECT_EQ(node_->getName(), "Updated Node");
  
  node_->setIpAddress("192.168.1.200");
  EXPECT_EQ(node_->getIpAddress(), "192.168.1.200");
  
  node_->setOnline(false);
  EXPECT_FALSE(node_->isOnline());
}

TEST_F(NodeTest, Heartbeat) {
  auto initial_time = node_->getLastSeen();
  
  // Wait a bit to ensure time difference
  std::this_thread::sleep_for(std::chrono::milliseconds(10));
  
  node_->updateHeartbeat();
  auto updated_time = node_->getLastSeen();
  
  EXPECT_GT(updated_time, initial_time);
  EXPECT_TRUE(node_->isOnline());
}

TEST_F(NodeTest, Staleness) {
  // Fresh node should not be stale
  EXPECT_FALSE(node_->isStale(std::chrono::seconds(30)));
  
  // Create a stale node by setting old timestamp
  auto old_time = std::chrono::system_clock::now() - std::chrono::minutes(5);
  node_->setLastSeen(old_time);
  
  EXPECT_TRUE(node_->isStale(std::chrono::seconds(30)));
  EXPECT_FALSE(node_->isStale(std::chrono::minutes(10)));
}

TEST_F(NodeTest, ToString) {
  std::string str = node_->toString();
  EXPECT_TRUE(str.find("node-001") != std::string::npos);
  EXPECT_TRUE(str.find("Test Node") != std::string::npos);
  EXPECT_TRUE(str.find("192.168.1.100") != std::string::npos);
  EXPECT_TRUE(str.find("online") != std::string::npos);
}


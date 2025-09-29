#pragma once

#include "../shared/node.h"
#include "../shared/metric.h"
#include "../shared/monitoring.grpc.pb.h"
#include <memory>
#include <vector>
#include <string>
#include <grpcpp/grpcpp.h>

namespace monitoring {

class GrpcClient {
public:
  GrpcClient(const std::string& server_address);
  ~GrpcClient();
  
  // Communication methods
  void sendMetrics(const std::string& node_id, 
                   const std::vector<std::unique_ptr<Metric>>& metrics);
  void registerNode(const Node& node);
  void sendHeartbeat(const Node& node);
  
  // Status queries
  std::vector<std::unique_ptr<Status>> getStatus(const std::string& node_id = "");
  
  // Connection management
  bool isConnected() const;
  void reconnect();
  
private:
  std::string server_address_;
  std::unique_ptr<MonitoringService::Stub> stub_;
  std::shared_ptr<grpc::Channel> channel_;
  
  void createStub();
};

} // namespace monitoring


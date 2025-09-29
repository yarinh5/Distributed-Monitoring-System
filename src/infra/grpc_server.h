#pragma once

#include "../shared/monitoring.grpc.pb.h"
#include "../collector/collector.h"
#include <memory>
#include <string>
#include <grpcpp/grpcpp.h>

namespace monitoring {

class MonitoringServiceImpl : public MonitoringService::Service {
public:
  MonitoringServiceImpl(std::shared_ptr<Collector> collector);
  
  // gRPC service methods
  grpc::Status SendMetrics(grpc::ServerContext* context,
                          const MetricCollectionProto* request,
                          CollectorResponseProto* response) override;
                          
  grpc::Status GetStatus(grpc::ServerContext* context,
                        const StatusQueryProto* request,
                        StatusResponseProto* response) override;
                        
  grpc::Status RegisterNode(grpc::ServerContext* context,
                           const NodeProto* request,
                           CollectorResponseProto* response) override;
                           
  grpc::Status Heartbeat(grpc::ServerContext* context,
                        const NodeProto* request,
                        CollectorResponseProto* response) override;
                        
private:
  std::shared_ptr<Collector> collector_;
};

class GrpcServer {
public:
  GrpcServer(const std::string& server_address, std::shared_ptr<Collector> collector);
  ~GrpcServer();
  
  void start();
  void stop();
  void wait();
  
  bool isRunning() const { return running_; }
  
private:
  std::string server_address_;
  std::shared_ptr<Collector> collector_;
  std::unique_ptr<grpc::Server> server_;
  std::atomic<bool> running_;
};

} // namespace monitoring


#include "grpc_server.h"
#include "../shared/serialization.h"
#include <grpcpp/grpcpp.h>
#include <iostream>

namespace monitoring {

MonitoringServiceImpl::MonitoringServiceImpl(std::shared_ptr<Collector> collector)
  : collector_(collector) {
}

grpc::Status MonitoringServiceImpl::SendMetrics(grpc::ServerContext* context,
                                               const MetricCollectionProto* request,
                                               CollectorResponseProto* response) {
  try {
    // Convert protobuf to C++ objects
    auto metrics = Serialization::fromProto(*request);
    
    // Process metrics through collector
    collector_->processMetrics(request->node_id(), metrics);
    
    // Set success response
    response->set_success(true);
    response->set_message("Metrics processed successfully");
    response->set_timestamp(Serialization::toTimestamp(std::chrono::system_clock::now()));
    
    return grpc::Status::OK;
    
  } catch (const std::exception& e) {
    response->set_success(false);
    response->set_message("Error processing metrics: " + std::string(e.what()));
    response->set_timestamp(Serialization::toTimestamp(std::chrono::system_clock::now()));
    
    return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
  }
}

grpc::Status MonitoringServiceImpl::GetStatus(grpc::ServerContext* context,
                                             const StatusQueryProto* request,
                                             StatusResponseProto* response) {
  try {
    // Get statuses from collector
    auto statuses = collector_->getStatuses(request->node_id());
    
    // Convert to protobuf
    for (const auto& status : statuses) {
      auto* status_proto = response->add_statuses();
      Serialization::toProto(*status, *status_proto);
    }
    
    response->set_query_time(Serialization::toTimestamp(std::chrono::system_clock::now()));
    
    return grpc::Status::OK;
    
  } catch (const std::exception& e) {
    return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
  }
}

grpc::Status MonitoringServiceImpl::RegisterNode(grpc::ServerContext* context,
                                                const NodeProto* request,
                                                CollectorResponseProto* response) {
  try {
    // Convert protobuf to C++ object
    auto node = Serialization::fromProto(*request);
    
    // Register with collector
    collector_->registerNode(*node);
    
    // Set success response
    response->set_success(true);
    response->set_message("Node registered successfully");
    response->set_timestamp(Serialization::toTimestamp(std::chrono::system_clock::now()));
    
    return grpc::Status::OK;
    
  } catch (const std::exception& e) {
    response->set_success(false);
    response->set_message("Error registering node: " + std::string(e.what()));
    response->set_timestamp(Serialization::toTimestamp(std::chrono::system_clock::now()));
    
    return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
  }
}

grpc::Status MonitoringServiceImpl::Heartbeat(grpc::ServerContext* context,
                                             const NodeProto* request,
                                             CollectorResponseProto* response) {
  try {
    // Convert protobuf to C++ object
    auto node = Serialization::fromProto(*request);
    
    // Update heartbeat in collector
    collector_->updateNodeHeartbeat(*node);
    
    // Set success response
    response->set_success(true);
    response->set_message("Heartbeat received");
    response->set_timestamp(Serialization::toTimestamp(std::chrono::system_clock::now()));
    
    return grpc::Status::OK;
    
  } catch (const std::exception& e) {
    response->set_success(false);
    response->set_message("Error processing heartbeat: " + std::string(e.what()));
    response->set_timestamp(Serialization::toTimestamp(std::chrono::system_clock::now()));
    
    return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
  }
}

GrpcServer::GrpcServer(const std::string& server_address, std::shared_ptr<Collector> collector)
  : server_address_(server_address), collector_(collector), running_(false) {
}

GrpcServer::~GrpcServer() {
  stop();
}

void GrpcServer::start() {
  if (running_) {
    return;
  }
  
  grpc::ServerBuilder builder;
  
  // Add listening port
  builder.AddListeningPort(server_address_, grpc::InsecureServerCredentials());
  
  // Register service
  MonitoringServiceImpl service(collector_);
  builder.RegisterService(&service);
  
  // Build and start server
  server_ = builder.BuildAndStart();
  if (!server_) {
    throw std::runtime_error("Failed to start gRPC server on " + server_address_);
  }
  
  running_ = true;
  std::cout << "gRPC server listening on " << server_address_ << std::endl;
}

void GrpcServer::stop() {
  if (server_) {
    server_->Shutdown();
    running_ = false;
    std::cout << "gRPC server stopped" << std::endl;
  }
}

void GrpcServer::wait() {
  if (server_) {
    server_->Wait();
  }
}

} // namespace monitoring


#include "grpc_client.h"
#include "../shared/serialization.h"
#include <grpcpp/grpcpp.h>
#include <iostream>

namespace monitoring {

GrpcClient::GrpcClient(const std::string& server_address)
  : server_address_(server_address) {
  createStub();
}

GrpcClient::~GrpcClient() = default;

void GrpcClient::createStub() {
  channel_ = grpc::CreateChannel(server_address_, grpc::InsecureChannelCredentials());
  stub_ = MonitoringService::NewStub(channel_);
}

void GrpcClient::sendMetrics(const std::string& node_id, 
                            const std::vector<std::unique_ptr<Metric>>& metrics) {
  if (!stub_) {
    throw std::runtime_error("gRPC client not initialized");
  }
  
  MetricCollectionProto request;
  Serialization::toProto(metrics, node_id, request);
  
  CollectorResponseProto response;
  grpc::ClientContext context;
  
  grpc::Status status = stub_->SendMetrics(&context, request, &response);
  
  if (!status.ok()) {
    throw std::runtime_error("Failed to send metrics: " + status.error_message());
  }
  
  if (!response.success()) {
    throw std::runtime_error("Collector rejected metrics: " + response.message());
  }
}

void GrpcClient::registerNode(const Node& node) {
  if (!stub_) {
    throw std::runtime_error("gRPC client not initialized");
  }
  
  NodeProto request;
  Serialization::toProto(node, request);
  
  CollectorResponseProto response;
  grpc::ClientContext context;
  
  grpc::Status status = stub_->RegisterNode(&context, request, &response);
  
  if (!status.ok()) {
    throw std::runtime_error("Failed to register node: " + status.error_message());
  }
  
  if (!response.success()) {
    throw std::runtime_error("Collector rejected node registration: " + response.message());
  }
}

void GrpcClient::sendHeartbeat(const Node& node) {
  if (!stub_) {
    throw std::runtime_error("gRPC client not initialized");
  }
  
  NodeProto request;
  Serialization::toProto(node, request);
  
  CollectorResponseProto response;
  grpc::ClientContext context;
  
  grpc::Status status = stub_->Heartbeat(&context, request, &response);
  
  if (!status.ok()) {
    throw std::runtime_error("Failed to send heartbeat: " + status.error_message());
  }
  
  if (!response.success()) {
    throw std::runtime_error("Collector rejected heartbeat: " + response.message());
  }
}

std::vector<std::unique_ptr<Status>> GrpcClient::getStatus(const std::string& node_id) {
  if (!stub_) {
    throw std::runtime_error("gRPC client not initialized");
  }
  
  StatusQueryProto request;
  request.set_node_id(node_id);
  request.set_since_timestamp(0); // All time
  
  StatusResponseProto response;
  grpc::ClientContext context;
  
  grpc::Status status = stub_->GetStatus(&context, request, &response);
  
  if (!status.ok()) {
    throw std::runtime_error("Failed to get status: " + status.error_message());
  }
  
  std::vector<std::unique_ptr<Status>> statuses;
  for (const auto& status_proto : response.statuses()) {
    statuses.push_back(Serialization::fromProto(status_proto));
  }
  
  return statuses;
}

bool GrpcClient::isConnected() const {
  if (!channel_) {
    return false;
  }
  
  auto state = channel_->GetState(true);
  return state == GRPC_CHANNEL_READY || state == GRPC_CHANNEL_IDLE;
}

void GrpcClient::reconnect() {
  createStub();
}

} // namespace monitoring


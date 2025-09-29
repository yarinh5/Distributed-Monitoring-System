#include "serialization.h"
#include <chrono>

namespace monitoring {

void Serialization::toProto(const Metric& metric, MetricProto& proto) {
  proto.set_name(metric.getName());
  proto.set_value(metric.getValue());
  proto.set_unit(metric.getUnit());
  proto.set_node_id(metric.getNodeId());
  proto.set_timestamp(toTimestamp(metric.getTimestamp()));
}

void Serialization::toProto(const Node& node, NodeProto& proto) {
  proto.set_id(node.getId());
  proto.set_name(node.getName());
  proto.set_ip_address(node.getIpAddress());
  proto.set_last_seen(toTimestamp(node.getLastSeen()));
  proto.set_is_online(node.isOnline());
}

void Serialization::toProto(const Status& status, StatusProto& proto) {
  proto.set_node_id(status.getNodeId());
  proto.set_level(toProtoStatus(status.getLevel()));
  proto.set_message(status.getMessage());
  proto.set_timestamp(toTimestamp(status.getTimestamp()));
  
  for (const auto& [name, value] : status.getMetrics()) {
    proto.mutable_metrics()->insert({name, value});
  }
}

void Serialization::toProto(const std::vector<std::unique_ptr<Metric>>& metrics, 
                           const std::string& node_id, MetricCollectionProto& proto) {
  proto.set_node_id(node_id);
  proto.set_collection_time(toTimestamp(std::chrono::system_clock::now()));
  
  for (const auto& metric : metrics) {
    auto* metric_proto = proto.add_metrics();
    toProto(*metric, *metric_proto);
  }
}

std::unique_ptr<Metric> Serialization::fromProto(const MetricProto& proto) {
  auto metric = std::make_unique<Metric>(
    proto.name(), 
    proto.value(), 
    proto.unit(), 
    proto.node_id()
  );
  metric->setTimestamp(fromTimestamp(proto.timestamp()));
  return metric;
}

std::unique_ptr<Node> Serialization::fromProto(const NodeProto& proto) {
  auto node = std::make_unique<Node>(
    proto.id(), 
    proto.name(), 
    proto.ip_address()
  );
  node->setLastSeen(fromTimestamp(proto.last_seen()));
  node->setOnline(proto.is_online());
  return node;
}

std::unique_ptr<Status> Serialization::fromProto(const StatusProto& proto) {
  auto status = std::make_unique<Status>(
    proto.node_id(), 
    fromProtoStatus(proto.level()), 
    proto.message()
  );
  status->setTimestamp(fromTimestamp(proto.timestamp()));
  
  for (const auto& [name, value] : proto.metrics()) {
    status->addMetric(name, value);
  }
  
  return status;
}

std::vector<std::unique_ptr<Metric>> Serialization::fromProto(const MetricCollectionProto& proto) {
  std::vector<std::unique_ptr<Metric>> metrics;
  for (const auto& metric_proto : proto.metrics()) {
    metrics.push_back(fromProto(metric_proto));
  }
  return metrics;
}

std::chrono::system_clock::time_point Serialization::fromTimestamp(int64_t timestamp) {
  return std::chrono::system_clock::from_time_t(timestamp);
}

int64_t Serialization::toTimestamp(std::chrono::system_clock::time_point time) {
  return std::chrono::system_clock::to_time_t(time);
}

StatusLevel Serialization::fromProtoStatus(StatusLevelProto level) {
  switch (level) {
    case StatusLevelProto::UNKNOWN: return StatusLevel::UNKNOWN;
    case StatusLevelProto::OK: return StatusLevel::OK;
    case StatusLevelProto::WARNING: return StatusLevel::WARNING;
    case StatusLevelProto::CRITICAL: return StatusLevel::CRITICAL;
    default: return StatusLevel::UNKNOWN;
  }
}

StatusLevelProto Serialization::toProtoStatus(StatusLevel level) {
  switch (level) {
    case StatusLevel::UNKNOWN: return StatusLevelProto::UNKNOWN;
    case StatusLevel::OK: return StatusLevelProto::OK;
    case StatusLevel::WARNING: return StatusLevelProto::WARNING;
    case StatusLevel::CRITICAL: return StatusLevelProto::CRITICAL;
    default: return StatusLevelProto::UNKNOWN;
  }
}

} // namespace monitoring


#pragma once

#include "metric.h"
#include "node.h"
#include "status.h"
#include "monitoring.pb.h"
#include <vector>
#include <memory>

namespace monitoring {

class Serialization {
public:
  // Convert C++ objects to protobuf
  static void toProto(const Metric& metric, MetricProto& proto);
  static void toProto(const Node& node, NodeProto& proto);
  static void toProto(const Status& status, StatusProto& proto);
  static void toProto(const std::vector<std::unique_ptr<Metric>>& metrics, 
                      const std::string& node_id, MetricCollectionProto& proto);
  
  // Convert protobuf to C++ objects
  static std::unique_ptr<Metric> fromProto(const MetricProto& proto);
  static std::unique_ptr<Node> fromProto(const NodeProto& proto);
  static std::unique_ptr<Status> fromProto(const StatusProto& proto);
  static std::vector<std::unique_ptr<Metric>> fromProto(const MetricCollectionProto& proto);
  
  // Utility methods
  static std::chrono::system_clock::time_point fromTimestamp(int64_t timestamp);
  static int64_t toTimestamp(std::chrono::system_clock::time_point time);
  static StatusLevel fromProtoStatus(StatusLevelProto level);
  static StatusLevelProto toProtoStatus(StatusLevel level);
};

} // namespace monitoring


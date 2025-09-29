#include "http_server.h"
#include <httplib.h>
#include <json/json.h>
#include <iostream>
#include <sstream>

namespace monitoring {

HttpServer::HttpServer(int port, std::shared_ptr<Collector> collector)
  : port_(port), collector_(collector), running_(false) {
}

HttpServer::~HttpServer() {
  stop();
}

void HttpServer::start() {
  if (running_) {
    return;
  }
  
  server_ = std::make_unique<httplib::Server>();
  setupRoutes();
  
  // Start server in separate thread
  server_thread_ = std::thread([this]() {
    if (server_->listen("0.0.0.0", port_)) {
      running_ = true;
      std::cout << "HTTP server listening on port " << port_ << std::endl;
    } else {
      std::cerr << "Failed to start HTTP server on port " << port_ << std::endl;
    }
  });
  
  // Give server time to start
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

void HttpServer::stop() {
  if (server_) {
    server_->stop();
    running_ = false;
    
    if (server_thread_.joinable()) {
      server_thread_.join();
    }
    
    std::cout << "HTTP server stopped" << std::endl;
  }
}

void HttpServer::wait() {
  if (server_thread_.joinable()) {
    server_thread_.join();
  }
}

void HttpServer::setupRoutes() {
  // Health check endpoint
  server_->Get("/health", [this](const httplib::Request& req, httplib::Response& res) {
    res.set_content(getHealthJson(), "application/json");
  });
  
  // Get all nodes
  server_->Get("/nodes", [this](const httplib::Request& req, httplib::Response& res) {
    res.set_content(getNodesJson(), "application/json");
  });
  
  // Get all statuses
  server_->Get("/status", [this](const httplib::Request& req, httplib::Response& res) {
    res.set_content(getStatusJson(), "application/json");
  });
  
  // Get status for specific node
  server_->Get("/status/(.*)", [this](const httplib::Request& req, httplib::Response& res) {
    std::string node_id = req.matches[1];
    res.set_content(getStatusJson(node_id), "application/json");
  });
  
  // Root endpoint with basic info
  server_->Get("/", [this](const httplib::Request& req, httplib::Response& res) {
    Json::Value root;
    root["service"] = "Distributed Monitoring System";
    root["version"] = "1.0.0";
    root["endpoints"] = Json::Value(Json::arrayValue);
    root["endpoints"].append("/health");
    root["endpoints"].append("/nodes");
    root["endpoints"].append("/status");
    root["endpoints"].append("/status/{node_id}");
    
    Json::StreamWriterBuilder builder;
    builder["indentation"] = "  ";
    std::string output = Json::writeString(builder, root);
    
    res.set_content(output, "application/json");
  });
}

std::string HttpServer::getStatusJson(const std::string& node_id) {
  Json::Value root;
  root["timestamp"] = static_cast<int64_t>(std::chrono::system_clock::now().time_since_epoch().count());
  
  auto statuses = collector_->getStatuses(node_id);
  root["statuses"] = Json::Value(Json::arrayValue);
  
  for (const auto& status : statuses) {
    Json::Value status_json;
    status_json["node_id"] = status->getNodeId();
    status_json["level"] = status->getLevelString();
    status_json["message"] = status->getMessage();
    status_json["timestamp"] = static_cast<int64_t>(std::chrono::system_clock::to_time_t(status->getTimestamp()));
    
    // Add metrics
    Json::Value metrics_json;
    for (const auto& [name, value] : status->getMetrics()) {
      metrics_json[name] = value;
    }
    status_json["metrics"] = metrics_json;
    
    root["statuses"].append(status_json);
  }
  
  Json::StreamWriterBuilder builder;
  builder["indentation"] = "  ";
  return Json::writeString(builder, root);
}

std::string HttpServer::getNodesJson() {
  Json::Value root;
  root["timestamp"] = static_cast<int64_t>(std::chrono::system_clock::now().time_since_epoch().count());
  
  auto nodes = collector_->getNodes();
  root["nodes"] = Json::Value(Json::arrayValue);
  
  for (const auto& node : nodes) {
    Json::Value node_json;
    node_json["id"] = node->getId();
    node_json["name"] = node->getName();
    node_json["ip_address"] = node->getIpAddress();
    node_json["last_seen"] = static_cast<int64_t>(std::chrono::system_clock::to_time_t(node->getLastSeen()));
    node_json["is_online"] = node->isOnline();
    
    root["nodes"].append(node_json);
  }
  
  Json::StreamWriterBuilder builder;
  builder["indentation"] = "  ";
  return Json::writeString(builder, root);
}

std::string HttpServer::getHealthJson() {
  Json::Value root;
  root["status"] = "healthy";
  root["timestamp"] = static_cast<int64_t>(std::chrono::system_clock::now().time_since_epoch().count());
  root["uptime_seconds"] = collector_->getUptime();
  root["node_count"] = static_cast<int>(collector_->getNodeCount());
  root["status_count"] = static_cast<int>(collector_->getStatusCount());
  
  Json::StreamWriterBuilder builder;
  builder["indentation"] = "  ";
  return Json::writeString(builder, root);
}

} // namespace monitoring


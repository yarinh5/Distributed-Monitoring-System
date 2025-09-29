#pragma once

#include "../collector/collector.h"
#include <memory>
#include <string>
#include <thread>
#include <atomic>

// Forward declaration for cpp-httplib
namespace httplib {
  class Server;
}

namespace monitoring {

class HttpServer {
public:
  HttpServer(int port, std::shared_ptr<Collector> collector);
  ~HttpServer();
  
  void start();
  void stop();
  void wait();
  
  bool isRunning() const { return running_; }
  int getPort() const { return port_; }
  
private:
  void setupRoutes();
  std::string getStatusJson(const std::string& node_id = "");
  std::string getNodesJson();
  std::string getHealthJson();
  
  int port_;
  std::shared_ptr<Collector> collector_;
  std::unique_ptr<httplib::Server> server_;
  std::thread server_thread_;
  std::atomic<bool> running_;
};

} // namespace monitoring


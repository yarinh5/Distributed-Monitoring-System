#include "collector.h"
#include "../infra/grpc_server.h"
#include "../infra/http_server.h"
#include <iostream>
#include <memory>
#include <signal.h>
#include <atomic>

namespace {
  std::atomic<bool> g_running{true};
}

void signalHandler(int signal) {
  if (signal == SIGINT || signal == SIGTERM) {
    std::cout << "\nReceived signal " << signal << ", shutting down..." << std::endl;
    g_running = false;
  }
}

int main(int argc, char* argv[]) {
  // Set up signal handlers
  signal(SIGINT, signalHandler);
  signal(SIGTERM, signalHandler);
  
  // Parse command line arguments
  std::string grpc_address = "0.0.0.0:50051";
  int http_port = 8080;
  
  if (argc > 1) {
    grpc_address = argv[1];
  }
  if (argc > 2) {
    http_port = std::stoi(argv[2]);
  }
  
  std::cout << "Starting Collector:" << std::endl;
  std::cout << "  gRPC Address: " << grpc_address << std::endl;
  std::cout << "  HTTP Port: " << http_port << std::endl;
  
  try {
    // Create collector
    auto collector = std::make_shared<monitoring::Collector>();
    
    // Create gRPC server
    monitoring::GrpcServer grpc_server(grpc_address, collector);
    grpc_server.start();
    
    // Create HTTP server
    monitoring::HttpServer http_server(http_port, collector);
    http_server.start();
    
    std::cout << "Collector started successfully!" << std::endl;
    std::cout << "gRPC endpoint: " << grpc_address << std::endl;
    std::cout << "HTTP endpoint: http://localhost:" << http_port << std::endl;
    std::cout << "Health check: http://localhost:" << http_port << "/health" << std::endl;
    std::cout << "Status API: http://localhost:" << http_port << "/status" << std::endl;
    
    // Keep running until signal received
    while (g_running) {
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    // Stop servers
    std::cout << "Shutting down servers..." << std::endl;
    http_server.stop();
    grpc_server.stop();
    
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }
  
  std::cout << "Collector shutdown complete." << std::endl;
  return 0;
}


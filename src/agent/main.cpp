#include "agent.h"
#include <iostream>
#include <string>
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
  std::string node_id = "agent-001";
  std::string node_name = "Test Agent";
  std::string collector_address = "localhost:50051";
  
  if (argc > 1) {
    node_id = argv[1];
  }
  if (argc > 2) {
    node_name = argv[2];
  }
  if (argc > 3) {
    collector_address = argv[3];
  }
  
  std::cout << "Starting Agent:" << std::endl;
  std::cout << "  Node ID: " << node_id << std::endl;
  std::cout << "  Node Name: " << node_name << std::endl;
  std::cout << "  Collector Address: " << collector_address << std::endl;
  
  try {
    // Create and start agent
    monitoring::Agent agent(node_id, node_name, collector_address);
    agent.start();
    
    // Keep running until signal received
    while (g_running) {
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    // Stop agent
    agent.stop();
    
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }
  
  std::cout << "Agent shutdown complete." << std::endl;
  return 0;
}


#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <string>
#include <vector>
#include <map>
#include <atomic>
#include <signal.h>

// Simple metric structure
struct Metric {
    std::string name;
    double value;
    std::string unit;
    std::string node_id;
    std::chrono::system_clock::time_point timestamp;
    
    Metric(const std::string& n, double v, const std::string& u, const std::string& id)
        : name(n), value(v), unit(u), node_id(id), timestamp(std::chrono::system_clock::now()) {}
};

// Simple status levels
enum class StatusLevel {
    OK = 1,
    WARNING = 2,
    CRITICAL = 3
};

// Simple agent class
// TODO: This should connect to actual collector via gRPC
class SimpleAgent {
private:
    std::string node_id_;
    std::string node_name_;
    std::atomic<bool> running_;
    std::thread collection_thread_;
    std::random_device rd_;
    std::mt19937 gen_;
    std::uniform_real_distribution<double> cpu_dist_;
    std::uniform_real_distribution<double> memory_dist_;
    std::uniform_real_distribution<double> health_dist_;

public:
    SimpleAgent(const std::string& id, const std::string& name)
        : node_id_(id), node_name_(name), running_(false),
          gen_(rd_()), cpu_dist_(0.0, 100.0), memory_dist_(0.0, 100.0), health_dist_(0.0, 1.0) {}

    void start() {
        if (running_) return;
        
        running_ = true;
        collection_thread_ = std::thread(&SimpleAgent::collectionLoop, this);
        
        std::cout << "Agent started: " << node_name_ << " (ID: " << node_id_ << ")" << std::endl;
    }

    void stop() {
        if (!running_) return;
        
        running_ = false;
        if (collection_thread_.joinable()) {
            collection_thread_.join();
        }
        
        std::cout << "Agent stopped: " << node_name_ << std::endl;
    }

private:
    void collectionLoop() {
        while (running_) {
            collectAndDisplayMetrics();
            // TODO: Make this interval configurable
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
    }

    void collectAndDisplayMetrics() {
        // Collect metrics
        // HACK: Using random data for now, should collect real system metrics
        std::vector<Metric> metrics;
        metrics.emplace_back("cpu_usage", cpu_dist_(gen_), "percent", node_id_);
        metrics.emplace_back("memory_usage", memory_dist_(gen_), "percent", node_id_);
        metrics.emplace_back("fake_health", health_dist_(gen_), "score", node_id_);

        // Calculate status
        StatusLevel status = calculateStatus(metrics);
        
        // Display metrics
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto tm = *std::localtime(&time_t);
        
        std::cout << "\n[" << node_name_ << "] " 
                  << std::put_time(&tm, "%H:%M:%S") << " - Status: " 
                  << getStatusString(status) << std::endl;
        
        for (const auto& metric : metrics) {
            std::cout << "   " << metric.name << ": " 
                      << std::fixed << std::setprecision(1) << metric.value 
                      << " " << metric.unit << std::endl;
        }
    }

    StatusLevel calculateStatus(const std::vector<Metric>& metrics) {
        // FIXME: This logic is duplicated in collector, should be shared
        for (const auto& metric : metrics) {
            if (metric.name == "cpu_usage" && metric.value >= 95.0) return StatusLevel::CRITICAL;
            if (metric.name == "cpu_usage" && metric.value >= 80.0) return StatusLevel::WARNING;
            if (metric.name == "memory_usage" && metric.value >= 95.0) return StatusLevel::CRITICAL;
            if (metric.name == "memory_usage" && metric.value >= 85.0) return StatusLevel::WARNING;
            if (metric.name == "fake_health" && metric.value <= 0.3) return StatusLevel::CRITICAL;
            if (metric.name == "fake_health" && metric.value <= 0.7) return StatusLevel::WARNING;
        }
        return StatusLevel::OK;
    }

    std::string getStatusString(StatusLevel level) {
        switch (level) {
            case StatusLevel::OK: return "OK";
            case StatusLevel::WARNING: return "WARNING";
            case StatusLevel::CRITICAL: return "CRITICAL";
            default: return "UNKNOWN";
        }
    }
};

// Global flag for graceful shutdown
std::atomic<bool> g_running{true};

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
    // TODO: Add proper argument parsing library
    std::string node_id = "agent-001";
    std::string node_name = "Test Agent";
    
    if (argc > 1) {
        node_id = argv[1];
    }
    if (argc > 2) {
        node_name = argv[2];
    }
    
    std::cout << "Distributed Monitoring System - Simple Agent" << std::endl;
    std::cout << "================================================" << std::endl;
    std::cout << "Node ID: " << node_id << std::endl;
    std::cout << "Node Name: " << node_name << std::endl;
    std::cout << "Collection Interval: 2 seconds" << std::endl;
    std::cout << "Press Ctrl+C to stop" << std::endl;
    std::cout << "================================================" << std::endl;
    
    try {
        // Create and start agent
        SimpleAgent agent(node_id, node_name);
        agent.start();
        
        // Keep running until signal received
        // HACK: This is not the best way to do this, but it works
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

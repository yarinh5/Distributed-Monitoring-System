#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <string>
#include <vector>
#include <map>
#include <atomic>
#include <mutex>
#include <signal.h>
#include <iomanip>

// Simple metric structure
// TODO: Add validation for metric values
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

// Simple status structure
struct Status {
    std::string node_id;
    StatusLevel level;
    std::string message;
    std::chrono::system_clock::time_point timestamp;
    std::map<std::string, double> metrics;
    
    Status(const std::string& id, StatusLevel l, const std::string& msg)
        : node_id(id), level(l), message(msg), timestamp(std::chrono::system_clock::now()) {}
};

// Simple node structure
struct Node {
    std::string id;
    std::string name;
    std::string ip_address;
    std::chrono::system_clock::time_point last_seen;
    bool is_online;
    
    // Default constructor
    Node() : id(""), name(""), ip_address(""), last_seen(std::chrono::system_clock::now()), is_online(false) {}
    
    Node(const std::string& i, const std::string& n, const std::string& ip)
        : id(i), name(n), ip_address(ip), last_seen(std::chrono::system_clock::now()), is_online(true) {}
};

// Simple collector class
// TODO: This is getting messy, should refactor into separate files
class SimpleCollector {
private:
    std::map<std::string, Node> nodes_;
    std::map<std::string, std::vector<Status>> statuses_;
    mutable std::mutex nodes_mutex_;
    mutable std::mutex statuses_mutex_;
    std::atomic<bool> running_;
    std::thread cleanup_thread_;
    std::chrono::system_clock::time_point start_time_;

public:
    SimpleCollector() : running_(false), start_time_(std::chrono::system_clock::now()) {}

    void start() {
        if (running_) return;
        
        running_ = true;
        cleanup_thread_ = std::thread(&SimpleCollector::cleanupLoop, this);
        
        std::cout << "Collector started!" << std::endl;
        std::cout << "Monitoring dashboard active" << std::endl;
        std::cout << "Press Ctrl+C to stop" << std::endl;
        std::cout << "================================================" << std::endl;
        
        // Start monitoring loop
        // TODO: This blocks the main thread, should be async
        monitoringLoop();
    }

    void stop() {
        if (!running_) return;
        
        running_ = false;
        if (cleanup_thread_.joinable()) {
            cleanup_thread_.join();
        }
        
        std::cout << "Collector stopped." << std::endl;
    }

    void registerNode(const std::string& id, const std::string& name, const std::string& ip) {
        std::lock_guard<std::mutex> lock(nodes_mutex_);
        nodes_[id] = Node(id, name, ip);
        std::cout << "Registered node: " << name << " (ID: " << id << ")" << std::endl;
    }

    void processMetrics(const std::string& node_id, const std::vector<Metric>& metrics) {
        // Calculate status
        StatusLevel level = calculateStatus(metrics);
        std::string message = getStatusMessage(level, metrics);
        
        // Create status
        Status status(node_id, level, message);
        for (const auto& metric : metrics) {
            status.metrics[metric.name] = metric.value;
        }
        
        // Store status
        // TODO: This is inefficient, should use circular buffer
        {
            std::lock_guard<std::mutex> lock(statuses_mutex_);
            statuses_[node_id].push_back(status);
            
            // Keep only last 10 statuses per node
            // HACK: This is temporary until I implement proper circular buffer
            if (statuses_[node_id].size() > 10) {
                statuses_[node_id].erase(statuses_[node_id].begin());
            }
        }
        
        // Update node heartbeat
        {
            std::lock_guard<std::mutex> lock(nodes_mutex_);
            auto it = nodes_.find(node_id);
            if (it != nodes_.end()) {
                it->second.last_seen = std::chrono::system_clock::now();
                it->second.is_online = true;
            }
        }
    }

private:
    void monitoringLoop() {
        while (running_) {
            displayStatus();
            // This is weird but works - 5 second intervals seem to be the sweet spot
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }

    void cleanupLoop() {
        while (running_) {
            std::this_thread::sleep_for(std::chrono::seconds(30));
            if (running_) {
                // TODO: This cleanup is too aggressive, nodes get marked offline too quickly
                cleanupStaleNodes();
            }
        }
    }

    void displayStatus() {
        std::lock_guard<std::mutex> nodes_lock(nodes_mutex_);
        std::lock_guard<std::mutex> statuses_lock(statuses_mutex_);
        
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto tm = *std::localtime(&time_t);
        
        std::cout << "\nSYSTEM STATUS - " << std::put_time(&tm, "%H:%M:%S") << std::endl;
        std::cout << "================================================" << std::endl;
        
        if (nodes_.empty()) {
            std::cout << "No nodes registered" << std::endl;
            return;
        }
        
        for (const auto& [id, node] : nodes_) {
            std::cout << node.name << " (ID: " << id << ") - ";
            
            if (!node.is_online) {
                std::cout << "OFFLINE" << std::endl;
                continue;
            }
            
            auto it = statuses_.find(id);
            if (it != statuses_.end() && !it->second.empty()) {
                const auto& latest_status = it->second.back();
                std::cout << getStatusString(latest_status.level) << std::endl;
                
                // Show metrics
                for (const auto& [name, value] : latest_status.metrics) {
                    std::cout << "   " << name << ": " 
                              << std::fixed << std::setprecision(1) << value;
                    if (name == "cpu_usage" || name == "memory_usage") {
                        std::cout << "%";
                    }
                    std::cout << std::endl;
                }
            } else {
                std::cout << "No data" << std::endl;
            }
        }
        
        // Show uptime
        auto uptime = std::chrono::duration_cast<std::chrono::seconds>(now - start_time_);
        std::cout << "Uptime: " << uptime.count() << " seconds" << std::endl;
        std::cout << "================================================" << std::endl;
    }

    void cleanupStaleNodes() {
        std::lock_guard<std::mutex> lock(nodes_mutex_);
        auto now = std::chrono::system_clock::now();
        auto timeout = std::chrono::seconds(60);
        
        auto it = nodes_.begin();
        while (it != nodes_.end()) {
            if (now - it->second.last_seen > timeout) {
                std::cout << "Removing stale node: " << it->second.name << std::endl;
                it->second.is_online = false;
                // FIXME: This doesn't actually remove the node, just marks it offline
                ++it;
            } else {
                ++it;
            }
        }
    }

    StatusLevel calculateStatus(const std::vector<Metric>& metrics) {
        StatusLevel worst_level = StatusLevel::OK;
        
        // TODO: This logic is getting complex, should extract to separate class
        for (const auto& metric : metrics) {
            if (metric.name == "cpu_usage" && metric.value >= 95.0) {
                worst_level = StatusLevel::CRITICAL;
            } else if (metric.name == "cpu_usage" && metric.value >= 80.0 && worst_level < StatusLevel::WARNING) {
                worst_level = StatusLevel::WARNING;
            } else if (metric.name == "memory_usage" && metric.value >= 95.0) {
                worst_level = StatusLevel::CRITICAL;
            } else if (metric.name == "memory_usage" && metric.value >= 85.0 && worst_level < StatusLevel::WARNING) {
                worst_level = StatusLevel::WARNING;
            } else if (metric.name == "fake_health" && metric.value <= 0.3) {
                worst_level = StatusLevel::CRITICAL;
            } else if (metric.name == "fake_health" && metric.value <= 0.7 && worst_level < StatusLevel::WARNING) {
                worst_level = StatusLevel::WARNING;
            }
        }
        
        return worst_level;
    }

    std::string getStatusMessage(StatusLevel level, const std::vector<Metric>& metrics) {
        switch (level) {
            case StatusLevel::OK:
                return "All systems operational";
            case StatusLevel::WARNING:
                return "Warning conditions detected";
            case StatusLevel::CRITICAL:
                return "Critical conditions detected";
            default:
                return "Unknown status";
        }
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

int main() {
    // Set up signal handlers
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    
    std::cout << "Distributed Monitoring System - Simple Collector" << std::endl;
    std::cout << "==================================================" << std::endl;
    
    try {
        // Create and start collector
        SimpleCollector collector;
        collector.start();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "Collector shutdown complete." << std::endl;
    return 0;
}

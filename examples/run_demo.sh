#!/bin/bash

echo "Starting Distributed Monitoring System Demo..."

# Start collector in background
echo "Starting Collector..."
cd "$(dirname "$0")/.."
./build/collector &
COLLECTOR_PID=$!

# Wait for collector to start
sleep 3

# Start multiple agents
echo "Starting Agent 1..."
./build/agent agent-001 "Production Server 1" localhost:50051 &
AGENT1_PID=$!

sleep 2

echo "Starting Agent 2..."
./build/agent agent-002 "Production Server 2" localhost:50051 &
AGENT2_PID=$!

sleep 2

echo "Starting Agent 3..."
./build/agent agent-003 "Test Server" localhost:50051 &
AGENT3_PID=$!

echo ""
echo "Demo started! You should see:"
echo "- Collector running with gRPC and HTTP servers"
echo "- 3 Agents collecting and sending metrics"
echo ""
echo "HTTP API endpoints:"
echo "- http://localhost:8080/health"
echo "- http://localhost:8080/nodes"
echo "- http://localhost:8080/status"
echo ""
echo "Press Ctrl+C to stop all processes..."

# Function to cleanup processes
cleanup() {
    echo ""
    echo "Stopping demo..."
    kill $COLLECTOR_PID 2>/dev/null
    kill $AGENT1_PID 2>/dev/null
    kill $AGENT2_PID 2>/dev/null
    kill $AGENT3_PID 2>/dev/null
    wait
    echo "Demo stopped."
    exit 0
}

# Set up signal handlers
trap cleanup SIGINT SIGTERM

# Wait for user to stop
wait


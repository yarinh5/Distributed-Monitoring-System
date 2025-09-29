#!/usr/bin/env python3
"""
Simple test script to verify the Distributed Monitoring System
"""

import requests
import time
import json
import sys

def test_http_api():
    """Test the HTTP API endpoints"""
    base_url = "http://localhost:8080"
    
    print("Testing HTTP API endpoints...")
    
    # Test health endpoint
    try:
        response = requests.get(f"{base_url}/health", timeout=5)
        if response.status_code == 200:
            health_data = response.json()
            print(f"✓ Health endpoint: {health_data['status']}")
            print(f"  - Uptime: {health_data['uptime_seconds']}s")
            print(f"  - Node count: {health_data['node_count']}")
            print(f"  - Status count: {health_data['status_count']}")
        else:
            print(f"✗ Health endpoint failed: {response.status_code}")
            return False
    except requests.exceptions.RequestException as e:
        print(f"✗ Health endpoint error: {e}")
        return False
    
    # Test nodes endpoint
    try:
        response = requests.get(f"{base_url}/nodes", timeout=5)
        if response.status_code == 200:
            nodes_data = response.json()
            print(f"✓ Nodes endpoint: {len(nodes_data['nodes'])} nodes")
            for node in nodes_data['nodes']:
                print(f"  - {node['id']}: {node['name']} ({'online' if node['is_online'] else 'offline'})")
        else:
            print(f"✗ Nodes endpoint failed: {response.status_code}")
            return False
    except requests.exceptions.RequestException as e:
        print(f"✗ Nodes endpoint error: {e}")
        return False
    
    # Test status endpoint
    try:
        response = requests.get(f"{base_url}/status", timeout=5)
        if response.status_code == 200:
            status_data = response.json()
            print(f"✓ Status endpoint: {len(status_data['statuses'])} statuses")
            for status in status_data['statuses']:
                print(f"  - {status['node_id']}: {status['level']} - {status['message']}")
        else:
            print(f"✗ Status endpoint failed: {response.status_code}")
            return False
    except requests.exceptions.RequestException as e:
        print(f"✗ Status endpoint error: {e}")
        return False
    
    return True

def main():
    print("Distributed Monitoring System Test")
    print("=" * 40)
    
    # Wait a bit for system to start
    print("Waiting for system to initialize...")
    time.sleep(5)
    
    # Test HTTP API
    if test_http_api():
        print("\n✓ All tests passed!")
        return 0
    else:
        print("\n✗ Some tests failed!")
        return 1

if __name__ == "__main__":
    sys.exit(main())


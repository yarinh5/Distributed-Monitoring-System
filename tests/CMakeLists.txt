# Find GoogleTest
find_package(GTest REQUIRED)

# Test executable
add_executable(monitoring_tests
  test_metric.cpp
  test_node.cpp
  test_status.cpp
  test_agent.cpp
  test_collector.cpp
  test_serialization.cpp
)

target_link_libraries(monitoring_tests
  shared
  GTest::GTest
  GTest::Main
  protobuf::libprotobuf
  gRPC::grpc++
  SQLite::SQLite3
  Threads::Threads
)

# Add test to CTest
add_test(NAME MonitoringTests COMMAND monitoring_tests)


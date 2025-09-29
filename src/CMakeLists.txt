# Shared library for common components
add_library(shared
  shared/metric.cpp
  shared/node.cpp
  shared/status.cpp
  shared/serialization.cpp
)

target_link_libraries(shared
  protobuf::libprotobuf
  gRPC::grpc++
  SQLite::SQLite3
  Threads::Threads
)

# Agent executable
add_executable(agent
  agent/main.cpp
  agent/agent.cpp
  agent/metric_collector.cpp
  infra/grpc_client.cpp
)

target_link_libraries(agent
  shared
  protobuf::libprotobuf
  gRPC::grpc++
  Threads::Threads
)

# Collector executable
add_executable(collector
  collector/main.cpp
  collector/collector.cpp
  collector/status_calculator.cpp
  infra/grpc_server.cpp
  infra/http_server.cpp
)

target_link_libraries(collector
  shared
  protobuf::libprotobuf
  gRPC::grpc++
  SQLite::SQLite3
  Threads::Threads
)

# Generate protobuf files
set(PROTO_FILES
  shared/monitoring.proto
)

foreach(PROTO_FILE ${PROTO_FILES})
  get_filename_component(PROTO_NAME ${PROTO_FILE} NAME_WE)
  
  set(PROTO_SRCS "${CMAKE_CURRENT_BINARY_DIR}/${PROTO_NAME}.pb.cc")
  set(PROTO_HDRS "${CMAKE_CURRENT_BINARY_DIR}/${PROTO_NAME}.pb.h")
  set(GRPC_SRCS "${CMAKE_CURRENT_BINARY_DIR}/${PROTO_NAME}.grpc.pb.cc")
  set(GRPC_HDRS "${CMAKE_CURRENT_BINARY_DIR}/${PROTO_NAME}.grpc.pb.h")
  
  add_custom_command(
    OUTPUT "${PROTO_SRCS}" "${PROTO_HDRS}" "${GRPC_SRCS}" "${GRPC_HDRS}"
    COMMAND protobuf::protoc
    ARGS --grpc_out "${CMAKE_CURRENT_BINARY_DIR}"
         --cpp_out "${CMAKE_CURRENT_BINARY_DIR}"
         --plugin=protoc-gen-grpc=$<TARGET_FILE:gRPC::grpc_cpp_plugin>
         "${CMAKE_CURRENT_SOURCE_DIR}/${PROTO_FILE}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${PROTO_FILE}"
  )
  
  list(APPEND PROTOBUF_SRCS ${PROTO_SRCS})
  list(APPEND PROTOBUF_HDRS ${PROTO_HDRS})
  list(APPEND GRPC_SRCS ${GRPC_SRCS})
  list(APPEND GRPC_HDRS ${GRPC_HDRS})
endforeach()

# Add generated files to targets
target_sources(shared PRIVATE ${PROTOBUF_SRCS} ${GRPC_SRCS})
target_sources(agent PRIVATE ${PROTOBUF_SRCS} ${GRPC_SRCS})
target_sources(collector PRIVATE ${PROTOBUF_SRCS} ${GRPC_SRCS})

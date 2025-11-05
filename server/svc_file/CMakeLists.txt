cmake_minimum_required(VERSION 3.18)

project(svc_file
  LANGUAGES CXX)

set(data_dir ${CMAKE_CURRENT_SOURCE_DIR}/../data)
file(GLOB protoc_file ${data_dir}/../proto/*.proto)
message(STATUS ${data_dir})
if(protoc_file)
    message(STATUS "匹配到proto文件")
    foreach(X ${protoc_file})
        message(STATUS ${X})
    endforeach()
endif()





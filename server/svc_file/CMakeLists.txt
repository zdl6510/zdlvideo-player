cmake_minimum_required(VERSION 3.18)

# 设置项目的名称
project(file_server VERSION 1.0)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}  -std=c++17")
# 执行外部命令，社工车工临时代码文件 cal.pb.cc cal.pb.h
set(data_dir ${CMAKE_CURRENT_SOURCE_DIR}/../data)
set(odb_files ${data_dir}/data.h)

set(proto_dir ${data_dir}/../proto)
file(GLOB proto_files ${proto_dir}/file.proto ${proto_dir}/base.proto ${proto_dir}/message.proto)

if(proto_files)
    message(STATUS "匹配到proto文件")
    foreach(X ${proto_files})
        message (STATUS "proto文件 ${X}")
    endforeach(X ${proto_files})
    
endif()


execute_process(
    COMMAND odb -d mysql --std c++11 --generate-query --generate-schema --profile boost/date-time ${odb_files}
    COMMAND protoc --experimental_allow_proto3_optional -I ${proto_dir} --cpp_out ${CMAKE_CURRENT_BINARY_DIR} ${proto_files}
)

# 添加生成目标
file(GLOB_RECURSE data_files ${data_dir}/*.h ${data_dir}/*.cc)
file(GLOB_RECURSE temp_files ${CMAKE_CURRENT_BINARY_DIR}/*.cc ${CMAKE_CURRENT_BINARY_DIR}/*.cxx)
file(GLOB main_file ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc)
add_executable(${PROJECT_NAME} ${data_files} ${main_file} ${temp_files})


# 设置头文件路径
set(common_dir ${CMAKE_CURRENT_SOURCE_DIR}/../common)
include_directories(${CMAKE_CURRENT_BINARY_DIR})
include_directories(${common_dir})
# file(GLOB_RECURSE COMMON_FILES ${common_dir}/*.h ${common_dir}/*.cc)


include_directories(${data_dir})
#  查找依赖库
find_package(bite_scaffold REQUIRED)

# 链接依赖库
target_link_libraries(${PROJECT_NAME} PRIVATE bite_scaffold::bite_scaffold)
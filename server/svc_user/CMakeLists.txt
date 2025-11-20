# 1. 声明cmake所需版本
cmake_minimum_required(VERSION 3.18)
# 2. 设置工程项目名称（内部会生成一系列的内置变量）
project(svc_user VERSION 1.0)

# 4. 执行外部命令，生成临时代码文件: cal.pb.h cal.pb.cc
set(data_dir ${CMAKE_CURRENT_SOURCE_DIR}/../data)
set(proto_dir ${CMAKE_CURRENT_SOURCE_DIR}/../proto)
set(comm_dir ${CMAKE_CURRENT_SOURCE_DIR}/../common)
set(source_dir ${CMAKE_CURRENT_SOURCE_DIR}/source)

message(STATUS ------------------------------) 
file(GLOB proto_files ${proto_dir}/*.proto)

if(proto_files)
    message(STATUS 匹配到.proto 文件)
    foreach(x ${proto_files})
        message(STATUS ${x})
    endforeach(x ${proro})
endif()



# 3. 添加生成目标（可执行程序）


# file(GLOB_RECURSE client_files ${CMAKE_CURRENT_SOURCE_DIR}/client/*.cc)
# add_executable(user_client ${client_files})
# target_compile_features(user_client PRIVATE cxx_std_17)

# target_link_libraries(user_client PRIVATE bite_scaffold::bite_scaffold)

set(odb_files ${data_dir}/data.h)


execute_process(
    COMMAND odb -d mysql --std c++17 --generate-query --generate-schema --profile boost/date-time ${odb_files}
    COMMAND protoc --experimental_allow_proto3_optional -I ${proto_dir} --cpp_out ${CMAKE_CURRENT_BINARY_DIR} ${proto_files}
)
# 5. 头文件路径设置
include_directories(${comm_dir})
include_directories(${data_dir})
include_directories(${CMAKE_CURRENT_BINARY_DIR})
include_directories(${source_dir})

file(GLOB_RECURSE comm_files   ${comm_dir}/*.cc)
file(GLOB_RECURSE binary_files ${CMAKE_CURRENT_BINARY_DIR}/*.cc ${CMAKE_CURRENT_BINARY_DIR}/*.cxx)
file(GLOB_RECURSE src_files ${CMAKE_CURRENT_SOURCE_DIR}/source/*.cc)
file(GLOB proto_files ${proto_dir}/*.proto)
file(GLOB_RECURSE data_files ${data_dir}/*.cc)

message(STATUS "data_files: ")
foreach(x ${data_files})
    message(STATUS ${x})
endforeach(x)

add_executable(${PROJECT_NAME} ${src_files} ${comm_files} ${data_files} ${binary_files} ${proto_files})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)

# 6. 依赖检查（依赖库的查找以及链接选项的添加）
find_package(bite_scaffold REQUIRED)
# 7. 设置链接库
target_link_libraries(${PROJECT_NAME} PRIVATE bite_scaffold::bite_scaffold)
# INSTALL(TARGETS ${PROJECT_NAME} DESTINATION bin)
# INSTALL(TARGETS user_client DESTINATION bin)
# INSTALL(FILES  ${CMAKE_CURRENT_SOURCE_DIR}/client/jj.jpg DESTINATION bin)
# INSTALL(FILES  ${CMAKE_CURRENT_SOURCE_DIR}/client/movie.mp4 DESTINATION bin)

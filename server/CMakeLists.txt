# 1. 编写一个总的cmake构建规则 针对各个子服务进行构建
#  1. 针对系统中的公共代码进行编译 打包成为库供给给各个子模块使用 （避免各个子模块重复使用编译公共代码）
#  2. 在针对各个子服务进行各自的编译

cmake_minimum_required(VERSION 3.10)

project(videoPlayer VERSION 1.0 
        LANGUAGES CXX)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -std=c++17")


set(data_dir ${CMAKE_CURRENT_SOURCE_DIR}/data)
set(proto_dir ${CMAKE_CURRENT_SOURCE_DIR}/proto)
set(comm_dir ${CMAKE_CURRENT_SOURCE_DIR}/common)

set(odb_file ${data_dir}/data.h)
file(GLOB proto_files ${proto_dir}/*.proto)

message(STATUS ${odb_file})
execute_process(
    COMMAND odb -d mysql --std c++17 --generate-query --generate-schema --profile boost/date-time ${odb_file}
    COMMAND protoc --experimental_allow_proto3_optional -I ${proto_dir} --cpp_out ${CMAKE_CURRENT_BINARY_DIR} ${proto_files}
)


# 收集到的所有的公共文件
file(GLOB common_files ${comm_dir}/*.cc ${data_dir}/*.cc
${CMAKE_CURRENT_BINARY_DIR}/*.cc ${CMAKE_CURRENT_BINARY_DIR}/*.cxx )

if(common_files)
    message(STATUS 匹配到的公共文件： )
    foreach(x ${common_files})
        message(STATUS ${x})
    endforeach(x ${common_files})
    
endif(common_files)

include_directories(${CMAKE_CURRENT_BINARY_DIR})
include_directories(${data_dir})
include_directories(${comm_dir})

# 设置要生成的库文件
add_library(${PROJECT_NAME} STATIC ${common_files})
set_target_properties(${PROJECT_NAME} PROPERTIES 
                        ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/lib)   

find_package(bite_scaffold REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE bite_scaffold::bite_scaffold)

link_directories(${CMAKE_CURRENT_BINARY_DIR}/lib)
set(CMAKE_INSTALL_PREFIX ${CMAKE_CURRENT_BINARY_DIR})

# 接下来添加各个子模块的目录
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/svc_user)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/svc_file)
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/svc_video)
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/svc_transcode)
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/svc_gateway)


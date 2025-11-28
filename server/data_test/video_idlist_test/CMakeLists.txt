# cmake_minimum_required(VERSION 3.18)

# # 设置项目的名称
# project(video VERSION 1.0)
# # 强制设置整个项目的构建方式为debug
# set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)

# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}  -std=c++17")
# 执行外部命令，社工车工临时代码文件 cal.pb.cc cal.pb.h
# set(data_dir ${CMAKE_CURRENT_SOURCE_DIR}/../../data)
# set(odb_files ${data_dir}/data.h)

# set(proto_dir ${data_dir}/../proto)
# file(GLOB proto_files ${proto_dir}/*.proto)



# if(proto_files)
#     message(STATUS "匹配到proto文件")
#     foreach(X ${proto_files})
#         message (STATUS "proto文件 ${X}")
#     endforeach(X ${proto_files})
    
# endif()


# execute_process(
#     COMMAND odb -d mysql --std c++17 --generate-query --generate-schema --profile boost/date-time ${odb_files}
#     COMMAND protoc --experimental_allow_proto3_optional -I ${proto_dir} --cpp_out ${CMAKE_CURRENT_BINARY_DIR} ${proto_files}
# )

# 添加生成目标
# file(GLOB_RECURSE data_files ${data_dir}/*.h ${data_dir}/*.cc)
# file(GLOB_RECURSE temp_files ${CMAKE_CURRENT_BINARY_DIR}/*.cc ${CMAKE_CURRENT_BINARY_DIR}/*.cxx)
# file(GLOB_RECURSE src_files  ${CMAKE_CURRENT_SOURCE_DIR}/*.cc)

# set(common_dir /home/dev/workspace/zdlvidoe-player/server/common)
# file(GLOB common_file ${common_dir}/*.cc)


# add_executable(${PROJECT_NAME} ${data_files} ${src_files} ${temp_files} ${common_file})


# # 设置头文件路径
# include_directories(${CMAKE_CURRENT_BINARY_DIR})
# include_directories(${data_dir})
# include_directories(${common_dir})
# #  查找依赖库
# find_package(bite_scaffold REQUIRED)

# # 链接依赖库
# target_link_libraries(${PROJECT_NAME} PRIVATE bite_scaffold::bite_scaffold)

cmake_minimum_required(VERSION 3.1)
project(videoList VERSION 1.0
        LANGUAGES CXX)


set(data_dir "/home/dev/workspace/zdlvidoe-player/server/data")
include_directories(${data_dir})
set(temp_dir "/home/dev/workspace/zdlvidoe-player/server/build")
include_directories(${temp_dir})
set(common_dir /home/dev/workspace/zdlvidoe-player/server/common)
include_directories(${common_dir})
# 搜集源文件
file (GLOB src_files ${CMAKE_CURRENT_SOURCE_DIR}/*.cc)

add_executable(${PROJECT_NAME} ${src_files})

# 连接库
set(lib "/home/dev/workspace/zdlvidoe-player/server/build/lib")


find_package(bite_scaffold REQUIRED)

target_link_directories(${PROJECT_NAME} PRIVATE ${lib})
target_link_libraries(${PROJECT_NAME} PRIVATE  videoPlayer bite_scaffold::bite_scaffold)
#!/bin/bash

# FDFS配置文件路径
FDFS_CONF="/home/dev/workspace/zdlvidoe-player/server/temp_path/fdfs_client.conf"

# 文件路径列表
PATHS=("group1/M00/00/03/rBIAAml8Y1eAYw3LAJsH3WfKRPY3173834")

# 执行删除操作
for path in "${PATHS[@]}"; do
    if [ -n "$path" ]; then
        /usr/bin/fdfs_delete_file "$FDFS_CONF" "$path"
    fi
done

echo "删除操作完成"
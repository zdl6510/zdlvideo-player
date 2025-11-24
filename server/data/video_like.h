#pragma once
#include <bite_scaffold/odb.h>

#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "data.h"
#include <data-odb.hxx>
#include "remove_cache.h"


namespace vp_data{
    class VideoLikeData{
        public:
        using ptr = std::shared_ptr<VideoLikeData>;
        VideoLikeData(odb::transaction& mtx):_mysql(mtx.database()){};
        void insert(const std::string& vid, const std::string& uid);
        void cancel(const std::string& vid, const std::string& uid);
        bool judge(const std::string& vid, const std::string& uid);
        // 删除所有视频点赞消息,当视频被删除时,使用
        void remove(const std::string& vid);
        private:
        odb::database& _mysql;
    };
}
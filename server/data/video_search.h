#pragma once

#include <bite_scaffold/log.h>
#include "../common/error.h"
#include "data.h"
#include <bite_scaffold/util.h>
#include <bite_scaffold/elastic.h>

namespace vp_data{

    class VideoSearchData {

        public:
        using ptr = std::shared_ptr<VideoSearchData>;
        // 构造函数中不要忘记创建索引
        VideoSearchData(const biteics::ESClient::ptr& _es_client);
        void insert(const string& vid, const string& title, const string& desc, bool status);
        void update(const string& vid, const string& title, const string& desc, bool status);
        void remove(const string& vid);
        void removeAll();
        std::vector<string> search(const string& keyword, int page, int size);
        private:
        biteics::ESClient::ptr _es_client;
        static const string _index_name;
        static const float _title_boost;
        static const float _desc_boost;
        static const string _key_video_id;
        static const string _key_video_title;
        static const string _key_video_desc;
        static const string _key_video_status;
    };
}

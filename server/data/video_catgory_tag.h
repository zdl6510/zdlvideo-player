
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
    using string = std::string;
    class VideoCatgoryTagData{
        public:
        using ptr = std::shared_ptr<VideoCatgoryTagData>;
        VideoCatgoryTagData(odb::transaction& mtx):_mysql(mtx.database()){};
        void insert(const string& vid, unsigned int cid, unsigned int tid);
        void remove(const string& vid);
        void getCatgoryTags(const string& vid, unsigned int& cid, std::vector<unsigned int>& tags);
        private:
        odb::database& _mysql;
    };
}
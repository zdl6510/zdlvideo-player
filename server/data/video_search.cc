#include <video_search.h>

namespace vp_data
{
    const string VideoSearchData::_index_name = "video";
    const float VideoSearchData::_title_boost = 3.0;
    const float VideoSearchData::_desc_boost = 1.0;
    const string VideoSearchData::_key_video_id = "videoId";
    const string VideoSearchData::_key_video_title = "videoTitle";
    const string VideoSearchData::_key_video_desc = "videoDesc";
    const string VideoSearchData::_key_video_status = "videoStatus";
    VideoSearchData::VideoSearchData(const biteics::ESClient::ptr &_es_client) : _es_client(_es_client)
    {
        // 创建索引
        biteics::Indexer indexer(_index_name);
        indexer.tokenizer("ikmax");
        auto video_id = indexer.field(_key_video_id);
        video_id->type("keyword");
        auto video_title = indexer.field(_key_video_title);
        video_title->type("text");
        video_title->analyzer("ikmax");
        video_title->boost(_title_boost);

        auto video_desc = indexer.field(_key_video_desc);
        video_desc->type("text");
        video_desc->analyzer("ikmax");
        video_desc->boost(1.0);

        auto video_status = indexer.field(_key_video_status);
        video_status->type("boolean");
        auto ret = _es_client->create(indexer);
        if (ret == false)
        {
            ERR("create index failed");
            std::abort();
        }
    }
    void VideoSearchData::insert(const string &vid, const string &title, const string &desc, bool status)
    {
        biteics::Inserter inserter(_index_name, vid);
        inserter.add(_key_video_id, vid);
        inserter.add(_key_video_title, title);
        inserter.add(_key_video_desc, desc);
        inserter.add(_key_video_status, status);
        auto ret = _es_client->insert(inserter);
        if (ret == false)
        {
            ERR("insert data to esClient failed");
            throw vp_error::VPException(vp_error::VpError::ELASTIC_OP_ERROR);
        }
    }
    void VideoSearchData::update(const string &vid, const string &title, const string &desc, bool status) {
        biteics::Inserter inserter(_index_name, vid);
        inserter.add(_key_video_id, vid);
        inserter.add(_key_video_title, title);
        inserter.add(_key_video_desc, desc);
        inserter.add(_key_video_status, status);
        auto ret = _es_client->insert(inserter);
        if (ret == false)
        {
            ERR("update data to esClient failed");
            throw vp_error::VPException(vp_error::VpError::ELASTIC_OP_ERROR);
        }
    }
    void VideoSearchData::remove(const string &vid) {
        biteics::Deleter deleter(_index_name, vid);
        auto ret = _es_client->remove(deleter);
        if (ret == false)
        {
            ERR("remove data from esClient failed");
            throw vp_error::VPException(vp_error::VpError::ELASTIC_OP_ERROR);
        }
    }
    void VideoSearchData::removeAll() {
        if (!_es_client->remove(_index_name)){
            ERR("remove all data from esClient failed");
            throw vp_error::VPException(vp_error::VpError::ELASTIC_OP_ERROR);
        }
        
    }

    std::vector<string> VideoSearchData::search(const string &keyword, int page, int size) {
        biteics::Searcher searcher(_index_name);
        auto query = searcher.query();
        auto must = query->must();
        auto mm = query->must()->multi_match();
        mm->appendField(_key_video_title);
        mm->appendField(_key_video_desc);
        mm->setQuery(keyword);

        query->must_not()->term(_key_video_status)->setValue(false);
        searcher.from(page * size);
        searcher.size(size);
        auto res = _es_client->search(searcher);
       if (!res) {
            ERR("从ES中搜索视频信息失败!");
            throw vp_error::VPException(vp_error::VpError::ELASTIC_OP_ERROR);
        }
        std::vector<std::string> result;
        if (!res || (*res).isNull() == true) {
            if (!res) {
                ERR("从ES中搜索视频信息失败!");
            }else {
                ERR("检索结果为空: {}", *biteutil::JSON::serialize(*res));
            }
            return result;
        }
        if ((*res).isArray() == false) {
            throw vp_error::VPException(vp_error::VpError::ELASTIC_OP_ERROR);
        }
        const Json::Value &videos = *res;
        int sz = videos.size();
        for (int i = 0; i < sz; i++) {
            result.push_back(videos[i][_key_video_id].asString());
        }
        return result;
    }
}
#include "svc_data.h"

namespace svc_file
{

    SVCData::SVCData(const biteodb::mysql_settings &ms,
                     const biteredis::redis_settings &rs,
                     const bitemq::MQClient::ptr &mq)
        : _db(biteodb::DBFactory::mysql(ms)),
          _redis(biteredis::RedisFactory::create(rs)),
        //    RemoveCache(bitemq::MQClient::ptr& client, std::shared_ptr<sw::redis::Redis>& redis);
          _cache_sync(vp_data::RemoveCacheFactory::create<>(mq, _redis))
    {
    }

    std::optional<std::string> SVCData::getSessionUser(const std::string &session_id)
    {

        try
        {
            odb::transaction mtx(_db->begin());
            auto &db = mtx.database();
            auto rtx = _redis->transaction(false, false);
            auto r = rtx.redis();
            vp_data::SessionData tbl_session(db, r, _cache_sync);

            auto ss = tbl_session.selectBySid(session_id);
            mtx.commit();
            if (!ss)
            {
                return std::nullopt;
            }
            return *ss->user_id();
        }
        catch (const std::exception &e)
        {
            ERR("SVCData::getSessionUser SESSINO_OD: {}  error: {}", session_id, e.what());
            return std::nullopt;
        }
    }
    // 新增文件元信息
    bool SVCData::newFileMeta(vp_data::File &file)
    {
        try
        {
            odb::transaction mtx(_db->begin());
            auto &db = mtx.database();
            vp_data::FileData tbl_file(db);
            tbl_file.insert(file);
            mtx.commit();
        }
        catch(const std::exception &e){
            ERR("SVCData::newFileMeta FILE_OD: {}  error: {}", file.file_id(), e.what());
            return false;
        }
        return true;
    }
    // 删除文件元信息
    bool SVCData::removeFileMeta(const std::string &file_id)
    {
        try
        {
            odb::transaction mtx(_db->begin());
            auto &db = mtx.database();
            vp_data::FileData tbl_file(db);
            tbl_file.remove(file_id);
            mtx.commit();
        }    
        catch(const std::exception &e){
            ERR("SVCData::removeFileMeta FILE_OD: {}  error: {}", file_id, e.what());
            return false;
        }
        return true;
    }
    // 获取文件原信息
    vp_data::File::ptr SVCData::getFileMeta(const std::string &file_id)
    {

         try
        {
            odb::transaction mtx(_db->begin());
            auto &db = mtx.database();
            vp_data::FileData tbl_file(db);
            auto file = tbl_file.selectById(file_id);
            mtx.commit();
            return file;
        }    
        catch(const std::exception &e){
            ERR("SVCData::removeFileMeta FILE_OD: {}  error: {}", file_id, e.what());
            return nullptr;
        }
    }

    
    
}
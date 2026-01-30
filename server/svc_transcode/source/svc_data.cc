#include "svc_data.h"

namespace svc_transcode
{
    SvcData::SvcData(const std::shared_ptr<odb::database> &mysql) : _mysql(mysql) {}
    vp_data::Video::ptr SvcData::getVideo(const std::string &vid)
    {
        try
        {
            odb::transaction t(_mysql->begin());
            vp_data::VideoDBData vdd(t);
            auto video = vdd.get(vid);
            if (video == nullptr)
            {
                throw vp_error::VPException(vp_error::VpError::VIDEO_NOT_EXISTS);
            }
            t.commit();
            return video;
        }
        catch (const std::exception &e)
        {
            ERR("getVideo error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    vp_data::File::ptr SvcData::getFile(const std::string &fid)
    {
        try
        {
            odb::transaction t(_mysql->begin());
            vp_data::FileData fd(t);
            auto file = fd.selectById(fid);
            if (file == nullptr)
            {
                throw vp_error::VPException(vp_error::VpError::FILE_NOT_EXIST);
            }
            t.commit();
            return file;
        }
        catch (const std::exception &e)
        {
            ERR("getFile error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    void SvcData::setVideo(vp_data::Video::ptr &video)
    {
        try
        {
            odb::transaction t(_mysql->begin());
            vp_data::VideoDBData vdd(t);
            vdd.set(video);
            t.commit();
        }
        catch (const std::exception &e)
        {
            ERR("setVideo error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    void SvcData::setFile(vp_data::File::ptr &file)
    {
        try
        {
            odb::transaction t(_mysql->begin());
            vp_data::FileData fd(t);
            fd.update(*file);
            t.commit();
        }
        catch (const std::exception &e)
        {
            ERR("setFile error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    void SvcData::newFile(vp_data::File &file)
    {
        try{
            odb::transaction t(_mysql->begin());
            vp_data::FileData fd(t);
            fd.insert(file);
            t.commit();
        }catch(const std::exception &e){
            ERR("newFile error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

}
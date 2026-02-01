#include "barrage.h"

namespace vp_data{

        /// @brief 向数据库插入弹幕信息
        /// @param barrage 
        void BarrageData::insert(Barrage& barrage){
            try{
                _mysql.persist(barrage);
            }catch(const odb::exception& e){
                ERR("failed to insert barrage info to database, reason:{}", e.what());
                throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            }
        }
        /// @brief 删除数据库中指定video_id的弹幕信息
        /// @param video_id 
        void BarrageData::remove(const std::string& video_id){
            try{
                using Query = odb::query<Barrage>;
                _mysql.erase_query<Barrage>(Query::video_id == video_id);
            }catch(const odb::exception& e){
                ERR("failed to insert barrage info to database, reason:{}", e.what());
                throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            }
        }
        std::vector<Barrage::ptr> BarrageData::list(const std::string& video_id){
            using Query = odb::query<BarragePtr>;
            std::vector<Barrage::ptr> barrages;
            try{
                auto res = _mysql.query<BarragePtr>(Query::video_id == video_id);
                for(auto& ptr : res){
                    barrages.emplace_back(ptr.barrage);
                }
            }catch(const odb::exception& e){
                ERR("failed to get barrage info from database, reason:{}", e.what());
                throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            }
            return barrages;
        }
    }

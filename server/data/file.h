#pragma once
#include <bite_scaffold/odb.h>
#include "data.h"
#include <data-odb.hxx>

namespace vp_data{
class FileData{
    public:
    FileData(odb::database& db);
    void insert(File &file);
    void update(File&file);
    void remove(const std::string &file_id);
    File::ptr selectById(const std::string &file_id);
    private:
    odb::database& _db;
};
}
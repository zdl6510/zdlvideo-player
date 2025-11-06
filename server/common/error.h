#pragma once
#include <exception>
#include <string>

namespace vp_error
{
    enum class VpError
    {
        SUCCESS = 0,
        INVAILD_SESSION,
        UPLOAD_FILE_TO_FDFS_FAILED,
        DATABASE_OP_FAILED,
        FILE_NOT_EXIST,
        DOWNLOAD_FILE_FROM_FDFS_FAILED
    };

    const char *VpErrorString(VpError error)
    {
        switch (error)
        {
        case VpError::SUCCESS:
            return "Success";
        case VpError::INVAILD_SESSION:
            return "Invalid session";
        case VpError::UPLOAD_FILE_TO_FDFS_FAILED:
            return "Upload file to FDFS failed";
        case VpError::DATABASE_OP_FAILED:
            return "Database operation failed";
        case VpError::FILE_NOT_EXIST:
            return "File not exist";
        case VpError::DOWNLOAD_FILE_FROM_FDFS_FAILED:
            return "Download file from FDFS failed";
        default:    
            return "Unknown error";
        }
    }

    class VpException : public std::exception
    {
    public:
        VpException(VpError error) : m_error(error) {}
        virtual const char *what() const noexcept override
        {
            return VpErrorString(m_error);
        }
        int getCode() const
        {
            return static_cast<int>(m_error);
        }

    private:
        VpError m_error;
    };
}
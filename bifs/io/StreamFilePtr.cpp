#include <sys/types.h>
#include "StreamFilePtr.h"

namespace {
    inline std::unique_ptr<std::istream>* getIStrm(void *cookie)
    {
        return static_cast<std::unique_ptr<std::istream>*>(cookie);
    }

    ssize_t strmIRead(void *cookie, char *buf, size_t size)
    {
        auto& strm = **getIStrm(cookie);
        strm.clear();
        strm.read(buf, size);
        return strm.gcount();
    }

    int strmISeek(void *cookie, off64_t *offset, int whence)
    {
        auto& strm = **getIStrm(cookie);
        std::ios_base::seekdir way;
        switch (whence)
        {
            case SEEK_SET: way = strm.beg; break;
            case SEEK_CUR: way = strm.cur; break;
            case SEEK_END: way = strm.end; break;
            default: return -1;
        }

        strm.clear();
        strm.seekg(*offset, way);

        auto pos = strm.tellg();
        if (pos < 0)
            return -1;

        *offset = pos;
        return 0;
    }
 
    int strmIClose(void *cookie)
    {
        getIStrm(cookie)->reset();
        return 0;
    }

    inline std::unique_ptr<std::ostream>* getOStrm(void *cookie)
    {
        return static_cast<std::unique_ptr<std::ostream>*>(cookie);
    }

    ssize_t strmOWrite(void *cookie, const char *buf, size_t size)
    {
        auto& strm = **getOStrm(cookie);
        strm.clear();
        strm.write(buf, size);
        return strm.tellp();
    }

    int strmOClose(void *cookie)
    {
        getOStrm(cookie)->reset();
        return 0;
    }

    cookie_io_functions_t readFuncs = {
        .read  = strmIRead,
        .write = nullptr,
        .seek  = strmISeek,
        .close = strmIClose
    };

    cookie_io_functions_t writeFuncs = {
        .read  = nullptr,
        .write = strmOWrite,
        .seek  = nullptr,
        .close = strmOClose
    };
}

namespace UTL
{
    FILE* GetStreamFilePtr(std::unique_ptr<std::istream>& fileStrm)
    {
        FILE* file = fopencookie(&fileStrm, "r", readFuncs);
        if (!file)
            throw std::runtime_error("Failed to fopencookie");
        return file;
    }

    FILE* GetStreamFilePtr(std::unique_ptr<std::ostream>& fileStrm)
    {
        FILE* file = fopencookie(&fileStrm, "w", writeFuncs);
        if (!file)
            throw std::runtime_error("Failed to fopencookie");
        return file;
    }

}

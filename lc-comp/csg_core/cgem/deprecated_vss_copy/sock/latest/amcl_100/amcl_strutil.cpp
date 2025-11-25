#include "amcl_strutil.h"
#include <sstream>
#include <iomanip>

AMCL_API void amcl::str::util::formatBufAsHex(const char* pBuf, 
    size_t nBufLen, size_t nBytesPerRow, std::string& sHexBuf)
{
    std::ostringstream ss;
    size_t nCurByte = 0;
    bool bDone = false;
    while(!bDone)
    {
        for(size_t i = 0; i < nBytesPerRow; ++i)
        {
            ss << 
                std::uppercase << 
                std::setw(2) << 
                std::setfill('0') << 
                std::hex << 
                (unsigned char)pBuf[nCurByte++] % 256 << " ";

            if(nCurByte == nBufLen)
            {
                bDone = true;
                break;
            }
        }
        if(!bDone)
        {
            ss << std::endl;
        }
    }
    sHexBuf = ss.str();
}

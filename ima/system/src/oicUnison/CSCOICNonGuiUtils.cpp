#include "CSCOICNonGuiUtils.h"
#include "dev/ini.h"
#include <iostream>

using namespace CSC;
using namespace OIC;

unsigned int CSC::OIC::getIniDataviewerSize(const std::string &fullFilePath)
{
    INI_FILE cfgs(fullFilePath.c_str(), INI_READ_ONLY);
    cfgs.Open();

    unsigned int ioSize = 512*10000;

    if (cfgs.Error() == INI_RET_OK)
    {
        std::string groupName("user_interface");
        std::string ioSizeVarName("oicu_dataviewer_buffer_size");
        cfgs.Seek(groupName.c_str(), ioSizeVarName.c_str());
        if (cfgs.Error() == INI_RET_OK) 
        {
            ioSize = cfgs.ReadUnsigned();
        }
    
        // in case user uses strings, 0, negatives, or stupidly large numbers,
        // enforce bounds 204800 <= returned value <= 0x7FFFFFFF
        if (ioSize < 204800) // old default, use as bare minimum
        {
            ioSize = 204800;
        }
        else if (ioSize > 0x7FFFFFFF)
        {
            ioSize = 0x7FFFFFFF;
        }
    }
    
    cfgs.Close();

    return ioSize;
}


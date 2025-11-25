#include "VI100_SCPI.h"

using namespace std;

/**
 * Constructs SCPI object based on instrument address.
 * Opens the default RM manager and instrument session.
 * Sets the timeout attribute to 5s.
 **/
SCPI::SCPI(const char *instrAddr, bool enableTrace)
{
    showLog = enableTrace;

    memset(this->returnString, 0, sizeof(this->returnString));
    memset(this->stringInput, 0, sizeof(this->stringInput));
    
    std::stringstream usb_str;
    if (strlen(instrAddr) == 0)
    {
        system("lsusb -d 0699:03c7 -v | grep iSerial | awk '{print $(NF)}' > /tmp/vi100_gen_serial");
        std::ifstream file_serial("/tmp/vi100_gen_serial");
        std::string serial((std::istreambuf_iterator<char>(file_serial)), std::istreambuf_iterator<char>());
        serial.erase(std::remove_if(serial.begin(), serial.end(), ::isspace), serial.end());
        
        usb_str.str("");
        usb_str << "USB1::0x0699::0x03c7::" << serial << "::INSTR";
        if(serial.size() == 0) {
            system("lsusb -d 0699:052c -v | grep iSerial | awk '{print $(NF)}' > /tmp/vi100_gen_serial");
            std::string serial((std::istreambuf_iterator<char>(file_serial)), std::istreambuf_iterator<char>());
            serial.erase(std::remove_if(serial.begin(), serial.end(), ::isspace), serial.end());
            
            usb_str.str("");
            usb_str << "USB1::0x0699::0x052c::" << serial << "::INSTR";
            if(serial.size() == 0)
                std::cout << "Don't find the scope's serial number." << std::endl;
        }
    }
    else
    {
        usb_str.str("");
        usb_str << instrAddr;
        system("lsusb -d 0699:03c7 -v | grep iSerial | awk '{print $(NF)}' > /tmp/vi100_gen_serial");
        std::ifstream file_serial("/tmp/vi100_gen_serial");
        std::string serial((std::istreambuf_iterator<char>(file_serial)), std::istreambuf_iterator<char>());
        serial.erase(std::remove_if(serial.begin(), serial.end(), ::isspace), serial.end());
        int len = usb_str.str().find(serial);
        if(len < 0 && serial.size() > 0) {
            usb_str.str("");
            usb_str << "USB1::0x0699::0x03c7::" << serial << "::INSTR";
        }
        if(len < 0 && serial.size() == 0) {
            system("lsusb -d 0699:052c -v | grep iSerial | awk '{print $(NF)}' > /tmp/vi100_gen_serial");
            std::ifstream file_serial("/tmp/vi100_gen_serial");
            std::string serial((std::istreambuf_iterator<char>(file_serial)), std::istreambuf_iterator<char>());
            serial.erase(std::remove_if(serial.begin(), serial.end(), ::isspace), serial.end());
            len = usb_str.str().find(serial);
            if(len <= 0 || serial.size() == 0)
                std::cout << "Don't find the scope's serial number." << len << std::endl;
            else
                usb_str << "USB1::0x0699::0x052c::" << serial << "::INSTR";
        }
    }
    if(showLog)
        std::cout << "usb_str: " << usb_str.str() << std::endl;
    this->status = rsOpenDefaultRM(&this->defaultRM);
    if (this->status < VI_SUCCESS)
    {
        printf("Could not open a session to the VISA Resource Manager!\n");
        this->status = rsClose(this->defaultRM);
        // exit (EXIT_FAILURE);
    }

    this->status = rsOpen(this->defaultRM, (ViRsrc) usb_str.str().c_str(), VI_NULL, VI_NULL, &this->instr);
    if (this->status < VI_SUCCESS)
    {
        printf ("Cannot open a session to the device.\n");
        this->status = rsClose(this->instr);
        this->status = rsClose(this->defaultRM);
        // exit (EXIT_FAILURE);
    }

    this->status = rsSetAttribute(this->instr, VI_ATTR_TMO_VALUE, 5000);

    if (!this->identifyObject())
    {
        printf("Unable to read the device Identification.\n");
        this->status = rsClose(this->instr);
        this->status = rsClose(this->defaultRM);
        // exit(EXIT_FAILURE);
    }

    this->setupDataTransferLengths();

}

/**
 * Closes the instrument and resource manager session.
 * This is important to do before the object goes out of scope and for garbage collection purposes.
 **/
SCPI::~SCPI()
{
    this->status = rsClose(this->instr);
    this->status = rsClose(this->defaultRM);
}

void SCPI::cleanup()
{
    memset(this->returnString, 0, sizeof(this->returnString));
    memset(this->stringInput, 0, sizeof(this->stringInput));
}

/**
 * Queries the instrument using the *IDN? query.
 **/
int SCPI::identifyObject()
{
    int ret = 1;
    strcpy(this->stringInput, "*IDN?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    this->cleanup();
    return ret;
}

DataEncoding SCPI::queryDataEncodingType()
{
    strcpy(this->stringInput, "DATA:ENCDG?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query encoding type?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    DataEncoding ret;

    auto itr = EnumMap::EncodingMap.find(queryVal);

    if (itr == EnumMap::EncodingMap.end()) {
        return DATA_ENCODING_INVALID;
    }
    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;
}


int SCPI::setDataEncodingType(DataEncoding enc)
{
    int ret = 1;
    auto itr = std::find_if(EnumMap::EncodingMap.begin(), EnumMap::EncodingMap.end(),
                            [&enc](const std::pair<std::string, DataEncoding> &p)
                            {
                                return (enc == p.second);
                            });

    if (itr == EnumMap::EncodingMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "DATA:ENCDG ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

ChannelSource SCPI::queryChannelSource()
{
    strcpy(this->stringInput, "DATA:SOURCE?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query channel source?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    ChannelSource ret;

    auto itr = EnumMap::ChannelSrcMap.find(queryVal);

    if (itr == EnumMap::ChannelSrcMap.end()) {
        return CHANNEL_SRC_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;
}


int SCPI::setChannelSource(ChannelSource src)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&src](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (src == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "DATA:SOURCE ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

DataWidth SCPI::queryDataWidth()
{
    strcpy(this->stringInput, "DATA:WIDTH?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query data width?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    DataWidth ret;

    auto itr = EnumMap::DataWidthMap.find(queryVal);

    if (itr == EnumMap::DataWidthMap.end()) {
        return DATA_WIDTH_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;

}

int SCPI::setDataWidth(DataWidth width)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::DataWidthMap.begin(), EnumMap::DataWidthMap.end(),
                            [&width](const std::pair<std::string, DataWidth> &p)
                            {
                                return (width == p.second);
                            });

    if (itr == EnumMap::DataWidthMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "DATA:WIDTH ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

float SCPI::queryYMult()
{
    strcpy(this->stringInput, "WFMOUTPRE:YMULT?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query y mult?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried ymult value is %0.5f\n", ret);

    this->yMult = ret;

    return ret;

}

float SCPI::queryYZero()
{
    strcpy(this->stringInput, "WFMOUTPRE:YZERO?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query y zero?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried yzero value is %0.5f\n", ret);

    this->yZero = ret;

    return ret;

}

float SCPI::queryYOff()
{
    strcpy(this->stringInput, "WFMOUTPRE:YOFF?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query y off?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried off value is %0.5f\n", ret);

    this->yOff = ret;

    return ret;

}

float SCPI::queryXIncr()
{
    strcpy(this->stringInput, "WFMOUTPRE:XINCR?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query x Incr?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried xIncr value is %0.12f\n", ret);

    this->xIncr = ret;

    return ret;
}

FloatS SCPI::queryChannelScale(ChannelSource ch)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, dataStr.c_str());
    strcat(this->stringInput, ":SCALE?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query channel scale?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried scale value is %0.12f\n", ret);

    this->xIncr = ret;

    FloatS channelScale(ret);

    return channelScale;
}

int SCPI::setChannelScale(ChannelSource ch, FloatS val)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;
    snprintf(this->stringInput, sizeof(this->stringInput), "%s:SCALE %.6f", dataStr.c_str(), val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

FloatS SCPI::queryChannelTermination(ChannelSource ch)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, dataStr.c_str());
    strcat(this->stringInput, ":TERmination?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query channel termination?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried termination value is %0.12f\n", ret);

    this->xIncr = ret;

    FloatS channelTermination(ret);

    return channelTermination;
}

int SCPI::setChannelTermination(ChannelSource ch, Termination mode)
{

    auto itrCh = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &pCh)
                            {
                                return (ch == pCh.second);
                            });

    auto itrMode = std::find_if(EnumMap::TerminationMap.begin(), EnumMap::TerminationMap.end(),
                            [&mode](const std::pair<std::string, Termination> &pMode)
                            {
                                return (mode == pMode.second);
                            });

    if (itrCh == EnumMap::ChannelSrcMap.end() || itrMode == EnumMap::TerminationMap.end())
    {
        std::cout << "Unable to set channel type to an invalid mode." << std::endl;
        return 0;
    }

    //falls out of scope once dataStr falls out of scope
    std::string chStr   = itrCh->first;
    std::string modeStr = itrMode->first;
    snprintf(this->stringInput, sizeof(this->stringInput), "%s:TERMINATION %s", chStr.c_str(), modeStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;
        
    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

FloatS SCPI::queryChannelPosition(ChannelSource ch)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, dataStr.c_str());
    strcat(this->stringInput, ":POSITION?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query channel position?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried position value is %0.12f\n", ret);

    this->xIncr = ret;

    FloatS channelPosition(ret);
    return channelPosition;
}

int SCPI::setChannelPosition(ChannelSource ch, FloatS val)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;
    snprintf(this->stringInput, sizeof(this->stringInput), "%s:POSITION %.6f", dataStr.c_str(), val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

int SCPI::setChannelOffset(ChannelSource ch, FloatS val)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set <ChannelSource ch>." << std::endl;
        return 0;
    }

    std::string dataStr = itr->first;
    snprintf(this->stringInput, sizeof(this->stringInput), "%s:OFFSET %.6f", dataStr.c_str(), val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

ChannelSource SCPI::queryControlledChannel()
{
    strcpy(this->stringInput, "SELECT:CONTROL?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query channel waveform?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    ChannelSource ret;

    auto itr = EnumMap::ChannelSrcMap.find(queryVal);

    if (itr == EnumMap::ChannelSrcMap.end()) {
        return CHANNEL_SRC_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;
}


int SCPI::setControlledChannel(ChannelSource src)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&src](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (src == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "SELECT:CONTROL ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

int SCPI::disableControlledChannel(ChannelSource src)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&src](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (src == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "SELECT:");
    strcat(this->stringInput, dataStr.c_str());
    strcat(this->stringInput, " OFF");

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

int SCPI::setChannelCouplingMode(ChannelSource ch, ChannelCouplingMode mode)
{

    auto itrCh = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &pCh)
                            {
                                return (ch == pCh.second);
                            });

    auto itrMode = std::find_if(EnumMap::ChannelCouplingModeMap.begin(), EnumMap::ChannelCouplingModeMap.end(),
                            [&mode](const std::pair<std::string, ChannelCouplingMode> &pMode)
                            {
                                return (mode == pMode.second);
                            });

    if (itrCh == EnumMap::ChannelSrcMap.end() || itrMode == EnumMap::ChannelCouplingModeMap.end())
    {
        std::cout << "Unable to set channel type to an invalid mode." << std::endl;
        return 0;
    }

    //falls out of scope once dataStr falls out of scope
    std::string chStr   = itrCh->first;
    std::string modeStr = itrMode->first;
    snprintf(this->stringInput, sizeof(this->stringInput), "%s:COUPLING %s", chStr.c_str(), modeStr.c_str());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

// This command specifies the selectable low-pass bandwidth limit filter for channel <x>
int SCPI::setChannelBandwidth(ChannelSource ch, FloatS val)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set <ChannelSource ch>." << std::endl;
        return 0;
    }

    std::string dataStr = itr->first;
    snprintf(this->stringInput, sizeof(this->stringInput), "%s:BANDwidth %.6f", dataStr.c_str(), val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

FloatS SCPI::queryHorizontalScale()
{
    strcpy(this->stringInput, "HORIZONTAL:MAIN:SCALE?");


    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query horizontal scale?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried position value is %0.12f\n", ret);


    FloatS horizontalScale(ret);
    this->cleanup();

    return horizontalScale;

}

int SCPI::setHorizontalScale(FloatS val)
{
    snprintf(this->stringInput, sizeof(this->stringInput), "HORIZONTAL:MAIN:SCALE %.12f", val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

TriggerMode SCPI::queryTriggerMode()
{
    strcpy(this->stringInput, "TRIGGER:A:MODE?");

    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query trigger a mode?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    TriggerMode ret;

    auto itr = EnumMap::TriggerModeMap.find(queryVal);

    if (itr == EnumMap::TriggerModeMap.end()) {
        return TRIGGER_MODE_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;

}

int SCPI::setTriggerMode(TriggerMode mode)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::TriggerModeMap.begin(), EnumMap::TriggerModeMap.end(),
                            [&mode](const std::pair<std::string, TriggerMode> &p)
                            {
                                return (mode == p.second);
                            });

    if (itr == EnumMap::TriggerModeMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "TRIGGER:A:MODE ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

TriggerType SCPI::queryTriggerType()
{
    strcpy(this->stringInput, "TRIGGER:A:TYPE?");

    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query trigger a mode?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    TriggerType ret;

    auto itr = EnumMap::TriggerTypeMap.find(queryVal);

    if (itr == EnumMap::TriggerTypeMap.end()) {
        return TRIGGER_TYPE_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;

}

//Only supporting EDGE - no matter what you set it's going to stay at EDGE triggering..
int SCPI::setTriggerType(TriggerType type)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::TriggerTypeMap.begin(), EnumMap::TriggerTypeMap.end(),
                            [&type](const std::pair<std::string, TriggerType> &p)
                            {
                                return (type == p.second);
                            });

    if (itr == EnumMap::TriggerTypeMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "TRIGGER:A:TYPE ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

TriggerEdgeSlope SCPI::queryTriggerEdgeSlope()
{
    strcpy(this->stringInput, "TRIGGER:A:EDGE:SLOPE?");

    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query trigger a mode?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    TriggerEdgeSlope ret;

    auto itr = EnumMap::TriggerEdgeSlopeMap.find(queryVal);

    if (itr == EnumMap::TriggerEdgeSlopeMap.end()) {
        return TRIGGER_EDGE_SLOPE_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;

}

int SCPI::setTriggerEdgeSlope(TriggerEdgeSlope slope)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::TriggerEdgeSlopeMap.begin(), EnumMap::TriggerEdgeSlopeMap.end(),
                            [&slope](const std::pair<std::string, TriggerEdgeSlope> &p)
                            {
                                return (slope == p.second);
                            });

    if (itr == EnumMap::TriggerEdgeSlopeMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "TRIGGER:A:EDGE:SLOPE ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}


FloatS SCPI::queryRecordLength()
{
    strcpy(this->stringInput, "HORIZONTAL:RECORDLENGTH?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query channel source?" << std::endl;
        //larger error handling?
    }
    std::string queryStrVal = this->getQueryVal(query_return);
    this->cleanup();

    float ret = this->strToFloat(queryStrVal);


    FloatS recordLength(ret);

    return recordLength;

}

int SCPI::setRecordLength(FloatS length)
{
    snprintf(this->stringInput, sizeof(this->stringInput), "HORIZONTAL:RECORDLENGTH %8f", length.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

FloatS SCPI::queryTriggerLevel()
{
    strcpy(this->stringInput, "TRIGGER:A:LEVEL?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query trigger level?" << std::endl;
        //larger error handling?
    }
    std::string queryStrVal = this->getQueryVal(query_return);
    this->cleanup();

    float ret = this->strToFloat(queryStrVal);


    FloatS triggerLevel(ret);

    return triggerLevel;

}

int SCPI::setTriggerLevel(FloatS length)
{
    snprintf(this->stringInput, sizeof(this->stringInput), "TRIGGER:A:LEVEL %2.8f", length.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

ChannelSource SCPI::queryTriggerEdgeSource()
{
    strcpy(this->stringInput, "TRIGGER:A:EDGE:SOURCE?");
    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to trigger edge source?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    ChannelSource ret;

    auto itr = EnumMap::ChannelSrcMap.find(queryVal);

    if (itr == EnumMap::ChannelSrcMap.end()) {
        return CHANNEL_SRC_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;
}

int SCPI::setTriggerEdgeCouplingMode(TriggerEdgeCouplingMode mode)
{
    auto itr = std::find_if(EnumMap::TriggerEdgeCouplingModeMap.begin(), EnumMap::TriggerEdgeCouplingModeMap.end(),
                            [&mode](const std::pair<std::string, TriggerEdgeCouplingMode> &p)
                            {
                                return (mode == p.second);
                            });

    if (itr == EnumMap::TriggerEdgeCouplingModeMap.end())
    {
        std::cout << "Unable to set trigger edge coupling type to an valid mode." << std::endl;
        return 0;
    }

    //falls out of scope once dataStr falls out of scope
    std::string dataStr   = itr->first;
    snprintf(this->stringInput, sizeof(this->stringInput), "TRIGGER:A:EDGE:COUPLING %s", dataStr.c_str());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

int SCPI::setTriggerEdgeSource(ChannelSource src)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&src](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (src == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "TRIGGER:A:EDGE:SOURCE ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

// MEASUrement:IMMed:TYPe
// This command specifies the immediate measurement type.
int SCPI::setImmedMeasType(ImmediateMeasurementType type)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::ImmedMeasTypeMap.begin(), EnumMap::ImmedMeasTypeMap.end(),
                            [&type](const std::pair<std::string, ImmediateMeasurementType> &p)
                            {
                                return (type == p.second);
                            });

    if (itr == EnumMap::ImmedMeasTypeMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "MEASUREMENT:IMMED:TYPE ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

string SCPI::queryImmedMeasType()
{
    strcpy(this->stringInput, "MEASUREMENT:IMMED:TYPE?");
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query the immediate measurement type?" << std::endl;
    }
    std::string queryStrVal = this->getQueryVal(query_return);
    this->cleanup();

    return queryStrVal;
};

int SCPI::setAcquireMode()
{
    strcpy(this->stringInput, "ACQUIRE::MODE PEAKDETECT ");

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;    
}

FloatS SCPI::queryHorizontalPosition()
{
    strcpy(this->stringInput, "HORIZONTAL:POSITION?");
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0) {
        std::cout << "Unable to query horizontal position?" << std::endl;
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    this->cleanup();

    float ret = this->strToFloat(queryStrVal);

    FloatS horizontalPosition(ret);

    return horizontalPosition;
}

int SCPI::setHorizontalPosition(FloatS val)
{
    SCPI::setScopeCommand("HORizontal:DELay:STATe OFF");
    snprintf(this->stringInput, sizeof(this->stringInput), "HORIZONTAL:POSITION %2.0f", val.GetScalarValue());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
    
}

FloatS SCPI::queryImmedMeasValue()
{
    strcpy(this->stringInput, "MEASUREMENT:IMMED:VALUE?");
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0) {
        std::cout << "Unable to query trigger level?" << std::endl;
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    this->cleanup();

    float ret = this->strToFloat(queryStrVal);

    FloatS triggerLevel(ret);

    return triggerLevel;
}

int SCPI::setProbeGain(ChannelSource ch, FloatS val)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }
    // EX: CH2:PROBE:GAIN 0.1
    //falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;
    snprintf(this->stringInput, sizeof(this->stringInput), "%s:PROBE:GAIN %.6f", dataStr.c_str(), val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}
    
FloatS SCPI::queryProbeGain(ChannelSource ch)
{
    auto itr = std::find_if(EnumMap::ChannelSrcMap.begin(), EnumMap::ChannelSrcMap.end(),
                            [&ch](const std::pair<std::string, ChannelSource> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelSrcMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, dataStr.c_str());
    // CH2:PROBE:GAIN?
    strcat(this->stringInput, ":PROBE:GAIN?");
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query probe gain?" << std::endl;
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried probe gain value is %0.5f\n", ret);

    this->xIncr = ret;

    FloatS probeGain(ret);

    return probeGain;
}

string SCPI::queryFileSystem()
{
    strcpy(this->stringInput, "FILESystem?");
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query FileSystem?" << std::endl;
    }
    std::string queryStrVal = this->getQueryVal(query_return);
    this->cleanup();

    return queryStrVal;
};

int SCPI::saveImage(string filePath)
{
    snprintf(this->stringInput, sizeof(this->stringInput), "SAVe:IMAGe \"%s\"", filePath.c_str());
    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
};

int SCPI::Clear()
{
    snprintf(this->stringInput, sizeof(this->stringInput), "CLEAR");
    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
};

int SCPI::autoSet()
{
    snprintf(this->stringInput, sizeof(this->stringInput), "AUTOSET EXECUTE");
    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
};

double* SCPI::getWaveformCurveData(ChannelSource ch, float &channelScale, int &length)
{

    if (this->queryChannelSource() != ch)
    {
        this->setChannelSource(ch);
    }
    if (this->queryDataWidth() != DATA_WIDTH_1)
    {
        this->setDataWidth(DATA_WIDTH_1);
    }
    if (this->queryDataEncodingType() != DATA_ENCODING_RPB)
    {
        this->setDataEncodingType(DATA_ENCODING_RPB);
    }

    //algorithm for setting maximum and minimum points given waveform values?
    strcpy(this->stringInput, "HEADER OFF");
    this->writeString(this->stringInput);

    this->cleanup();

    strcpy(this->stringInput, "CURVE?\n");
    this->writeString(this->stringInput);

    char curveBuff[16];
    ViUInt32 retCount;

    //block data: #<x><yyy><data><newline>

    //getting the #
    //int retval;
    this->status = rsRead(this->instr, (ViBuf) curveBuff, 1, &retCount);
    this->handleFailures("Unable to read 1 character into curvebuff\n");
    if (*curveBuff != '#')
    {
        std::cout << " Unable to parse curve first character" << std::endl;
        std::cout << "Character is: " << *curveBuff << std::endl;
        return NULL;
    }

    //getting the "X" - number of y bytes
    memset(curveBuff, 0, sizeof(curveBuff));
    this->status = rsRead(this->instr, (ViBuf) curveBuff, 1, &retCount);
    int sizeOfReturnBytes = *curveBuff - '0';


    //getting the "Y" - number of bytes
    memset(curveBuff, 0, sizeof(curveBuff));
    this->status = rsRead(this->instr, (ViBuf) curveBuff, (ViUInt32) sizeOfReturnBytes, &retCount);
    curveBuff[sizeOfReturnBytes] = 0;
    int byteCount = atoi((char *) curveBuff);
    if (showLog)
        printf("Size of returned bytes : %d\t Byte Count %d\n", sizeOfReturnBytes, byteCount);
    double *waveformData;


    unsigned char* rdBuffer = (unsigned char *)malloc(byteCount);

    if (!rdBuffer)
    {
        std::cout << "Not enough memory to instantiate buffer..." << std::endl;
    }

    this->status = rsRead(this->instr, (ViBuf) rdBuffer, (ViUInt32) byteCount, &retCount);

    //float scaledTimeData[byteCount];

    waveformData = (double*) malloc(byteCount*sizeof(double));
    if (!waveformData)
    {
        std::cout << "Not enough memory to instantiate waveform data buffer" << std::endl;
    }

    unsigned char *p = rdBuffer;

    float yMult = this->queryYMult();
    float yZero = this->queryYZero();
    float yOff  = this->queryYOff();
    float xIncr = this->queryXIncr();

    for (long k = 0; k < byteCount; k++)
    {
        /** waveformData = (data - yOffset) * yMultipler + yZero (y=mx+b) **/

        waveformData[k] = (((double) *p - yOff) * yMult) + yZero;
        p++;
    }
    free(rdBuffer);
    strcpy(this->stringInput, "HEADER ON");
    this->writeString(this->stringInput);

    channelScale = xIncr;
    length = byteCount;

    return waveformData;

}

FloatS1D SCPI::readOscilloscopeData(ChannelSource ch, float &channelScale)
{
    int length;
    double* data = this->getWaveformCurveData(ch, channelScale, length);
    FloatS1D f(length);
    double *p = data;
    for (RWFloatS1DIter fiter = f.Begin(); !fiter.End(); ++fiter)
    {
        *fiter = *p;
        p++;
//        std::cout << "setting val to " << *fiter << std::endl;
    }

    return f;

}


void SCPI::setupDataTransferLengths()
{
    strcpy(this->stringInput, "DATA:START 1");
    this->writeString(this->stringInput);

    this->cleanup();

    strcpy(this->stringInput, "DATA:STOP 2000000");
    this->writeString(this->stringInput);

    this->cleanup();

}


float SCPI::strToFloat(std::string query)
{
    if (showLog)
        std::cout << "QueryStrVal is: " << query << std::endl;
    std::stringstream ss;
    float f;
    ss << query;
    ss >> f;

    if (ss.fail())
    {
        printf("String stream failed\n");
    }
    return f;

}

double SCPI::strToDouble(std::string query)
{
    if (showLog)
        std::cout << "QueryStrVal is: " << query << std::endl;\
    std::stringstream ss;
    double d;
    ss << query;
    ss >> d;

    if (ss.fail())
    {
        printf("String stream failed\n");
    }
    return d;

}

int SCPI::writeString(const char* strInput)
{
    int ret = 1;
    ViUInt32 retCount;
    this->status = rsWrite(this->instr, (ViBuf) strInput, (ViUInt32) strlen(strInput), &retCount);
    if (showLog)
        printf("Wrote %d bytes\n", retCount);

    std::string err_msg("Unable to write the string: ");
    err_msg += strInput;
    ret = this->handleFailures(err_msg);
    return ret;
}

std::string SCPI::queryString(const char* strInput, uint32_t &retCount)
{

    if (!this->writeString(strInput))
    {
        return "";
    }

    this->readString(retCount);

    if ((retCount == 0) || (!this->returnString))
    {
        return "";
    }

    std::string query_return(this->returnString, this->returnString + retCount);
    if (showLog)
        std::cout << "Data read from queryString() w: " << query_return << std::endl;
    this->cleanup();
    return query_return;
}

int SCPI::readString(uint32_t &retCount)
{
    //long unsigned int retViCount = retCount;
    this->status = rsRead(this->instr, this->returnString, sizeof(this->returnString), &retCount);
    //this->status = rsRead(this->instr, this->returnString, sizeof(this->returnString), &retCount);
    std::string err_msg("Unable to read the requested string.");
    int ret = this->handleFailures(err_msg);
    if (showLog)
    {
        printf("Read %d bytes\n", retCount);
        printf("Data read from readString(): %s\n", this->returnString);
    }
    return ret;

}


int SCPI::handleFailures(std::string errorMessage)
{
    int ret = 1;
    if (this->status < VI_SUCCESS)
    {
        printf("[HANDLE FAILURE]: Completion Code is %X\n", this->status);
        std::cout << errorMessage << std::endl;
        ret = (rsClose(this->instr) < VI_SUCCESS) ? 0 : 1;
        ret = (rsClose(this->defaultRM) < VI_SUCCESS) ? 0 : 1;
    }
    return ret;
}
const ViSession SCPI::getDefaultRMSession()
{
    return this->defaultRM;
}

const ViSession SCPI::getInstrSession()
{
    return this->instr;
}

int SCPI::setAfgArbitraryEmemGenerate(AfgArbitraryEmemGenerate waveform)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::AfgArbitraryEmemGenerateMap.begin(), EnumMap::AfgArbitraryEmemGenerateMap.end(),
                            [&waveform](const std::pair<std::string, AfgArbitraryEmemGenerate> &p)
                            {
                                return (waveform == p.second);
                            });

    if (itr == EnumMap::AfgArbitraryEmemGenerateMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "AFG:ARBitrary:EMEM:GENerate ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

AfgArbitraryEmemGenerate SCPI::queryAfgArbitraryEmemGenerate()
{
    strcpy(this->stringInput, "AFG:ARBitrary:EMEM:GENerate?");

    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg arbiyrary emem generate a mode?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    AfgArbitraryEmemGenerate ret;

    auto itr = EnumMap::AfgArbitraryEmemGenerateMap.find(queryVal);

    if (itr == EnumMap::AfgArbitraryEmemGenerateMap.end()) {
        return AFG_ARBITRARY_EMEM_GENERATE_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;

}

int SCPI::setAfgOutputLoadImpedance(AfgOutputLoadImpedance mode)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::AfgOutputLoadImpedanceMap.begin(), EnumMap::AfgOutputLoadImpedanceMap.end(),
                            [&mode](const std::pair<std::string, AfgOutputLoadImpedance> &p)
                            {
                                return (mode == p.second);
                            });

    if (itr == EnumMap::AfgOutputLoadImpedanceMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "AFG:OUTPut:LOAd:IMPEDance ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

AfgOutputLoadImpedance SCPI::queryAfgOutputLoadImpedance()
{
    strcpy(this->stringInput, "AFG:OUTPut:LOAd:IMPEDance?");

    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg output load impedance a mode?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    AfgOutputLoadImpedance ret;

    auto itr = EnumMap::AfgOutputLoadImpedanceMap.find(queryVal);

    if (itr == EnumMap::AfgOutputLoadImpedanceMap.end()) {
        return AFG_OUTPUT_LOAD_IMPEDANCE_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;

}

int SCPI::setAfgArbitraryArbLabel(ChannelIndex ch, string label)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::ChannelIndexMap.begin(), EnumMap::ChannelIndexMap.end(),
                            [&ch](const std::pair<std::string, ChannelIndex> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelIndexMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    
    strcpy(this->stringInput, "AFG:ARBitrary:ARB");
    // AFG:ARBitrary:ARB4:LABel
    strcat(this->stringInput, dataStr.c_str());
    strcat(this->stringInput, ":LABel");

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

string SCPI::queryAfgArbitraryArbLabel(ChannelIndex ch)
{
    auto itr = std::find_if(EnumMap::ChannelIndexMap.begin(), EnumMap::ChannelIndexMap.end(),
                            [&ch](const std::pair<std::string, ChannelIndex> &p)
                            {
                                return (ch == p.second);
                            });

    if (itr == EnumMap::ChannelIndexMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    //strcpy(this->stringInput, dataStr.c_str());
    strcpy(this->stringInput, "AFG:ARBitrary:ARB");
    // AFG:ARBitrary:ARB4:LABel?
    strcat(this->stringInput, dataStr.c_str());
    strcat(this->stringInput, ":LABel?");
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg arbitrary label?" << std::endl;
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    this->cleanup();

    return queryStrVal;
}

FloatS SCPI::queryAfgAmplitude()
{
    strcpy(this->stringInput, "AFG:AMPLitude?");


    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg amplitude value?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried afg amplitude value is %0.12f\n", ret);


    FloatS afgAmplitude(ret);
    this->cleanup();

    return afgAmplitude;

}

int SCPI::setAfgAmplitude(FloatS val)
{
    snprintf(this->stringInput, sizeof(this->stringInput), "AFG:AMPLitude %.12f", val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

FloatS SCPI::queryAfgOffset()
{
    strcpy(this->stringInput, "AFG:OFFSet?");


    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg offset value?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried afg offset value is %0.12f\n", ret);


    FloatS afgOffset(ret);
    this->cleanup();

    return afgOffset;

}

int SCPI::setAfgOffset(FloatS val)
{
    snprintf(this->stringInput, sizeof(this->stringInput), "AFG:OFFSet %.12f", val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

FloatS SCPI::queryAfgPeriod()
{
    strcpy(this->stringInput, "AFG:PERIod?");


    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg period value?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried afg period value is %0.12f\n", ret);


    FloatS afgPeriod(ret);
    this->cleanup();

    return afgPeriod;

}

int SCPI::setAfgPeriod(FloatS val)
{
    snprintf(this->stringInput, sizeof(this->stringInput), "AFG:PERIod %.12f", val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

int SCPI::setAfgFunction(AfgArbitraryEmemGenerate waveform)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::AfgArbitraryEmemGenerateMap.begin(), EnumMap::AfgArbitraryEmemGenerateMap.end(),
                            [&waveform](const std::pair<std::string, AfgArbitraryEmemGenerate> &p)
                            {
                                return (waveform == p.second);
                            });

    if (itr == EnumMap::AfgArbitraryEmemGenerateMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "AFG:FUNCtion ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

AfgArbitraryEmemGenerate SCPI::queryAfgFunction()
{
    strcpy(this->stringInput, "AFG:FUNCtion?");

    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg function a mode?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    AfgArbitraryEmemGenerate ret;

    auto itr = EnumMap::AfgArbitraryEmemGenerateMap.find(queryVal);

    if (itr == EnumMap::AfgArbitraryEmemGenerateMap.end()) {
        return AFG_ARBITRARY_EMEM_GENERATE_INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;
}

int SCPI::setAfgOutputState(AfgOutputState state)
{
    int ret = 1;
    //since we are using C++11, can't use generic templates :(
    auto itr = std::find_if(EnumMap::AfgOutputStateMap.begin(), EnumMap::AfgOutputStateMap.end(),
                            [&state](const std::pair<std::string, AfgOutputState> &p)
                            {
                                return (state == p.second);
                            });

    if (itr == EnumMap::AfgOutputStateMap.end())
    {
        std::cout << "Unable to set encoding type to an invalid value." << std::endl;
        return 0;
    }

    //val falls out of scope once dataStr falls out of scope
    std::string dataStr = itr->first;

    strcpy(this->stringInput, "AFG:OUTPut:STATE ");
    strcat(this->stringInput, dataStr.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

AfgOutputState SCPI::queryAfgOutputState()
{
    strcpy(this->stringInput, "AFG:OUTPut:STATE?");

    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg output state a mode?" << std::endl;
        //larger error handling?
    }

    std::string queryVal = this->getQueryVal(query_return);

    AfgOutputState ret;

    auto itr = EnumMap::AfgOutputStateMap.find(queryVal);

    if (itr == EnumMap::AfgOutputStateMap.end()) {
        return AFG_OUTPUT_STATE__INVALID;
    }

    if (showLog)
        std::cout << "Iterator Value is: " << itr->first << "\tMap value is " << itr->second <<  std::endl;

    ret = itr->second;

    this->cleanup();

    return ret;
}

FloatS SCPI::queryAfgRampSymmetry()
{
    strcpy(this->stringInput, "AFG:RAMP:SYMmetry?");


    //ViUInt32 retCount;
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0)
    {
        std::cout << "Unable to query afg ramp symmetry value?" << std::endl;
        //larger error handling?
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    float ret = this->strToFloat(queryStrVal);
    if (showLog)
        printf("The queried afg ramp symmetry value is %0.12f\n", ret);


    FloatS afgAmplitude(ret);
    this->cleanup();

    return afgAmplitude;

}

int SCPI::setAfgRampSymmetry(FloatS val)
{
    snprintf(this->stringInput, sizeof(this->stringInput), "AFG:RAMP:SYMmetry %.12f", val.GetScalarValue());

    int ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;

}

int SCPI::setScopeCommand(string command)
{
    int ret = 1;

    strcpy(this->stringInput, command.c_str());

    if (showLog)
        std::cout << "writing the string: " << this->stringInput << std::endl;

    ret = this->writeString(this->stringInput);
    this->cleanup();

    return ret;
}

FloatS SCPI::queryScopeCommand(string command)
{
    strcpy(this->stringInput, command.c_str());
    uint32_t retCount;
    std::string query_return = this->queryString(this->stringInput, retCount);
    if (retCount == 0) {
        std::cout << "Unable to query " << this->stringInput << std::endl;
    }

    std::string queryStrVal = this->getQueryVal(query_return);
    this->cleanup();

    float ret = this->strToFloat(queryStrVal);

    FloatS value(ret);

    return value;
}

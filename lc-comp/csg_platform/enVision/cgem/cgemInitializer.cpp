#include "EquipCtrl.h"
#include "cgemInitializer.h"
#include "cgemCmdProcessor.h"

#include <fstream>
#include <sstream>
#include <iostream>

namespace
{

const char g_szFROM[]                       = "GGUI";
const char g_szLogDir[]                     = "equipLog";
const char g_szLogFileName[]                = "cgem.log";
const char szCFG_EquipLib_CfgFile[]         = "EquipLib_CfgFile";
const char szCFG_EquipLib_PPTempl[]         = "EquipLib_PPTempl";
const char szCFG_EquipLib_Name[]            = "EquipLib_Name";
const char szCFG_AdminPassword[]            = "AdminPassword";
const char szCFG_FileLog_Enable[]           = "FileLog_Enable";
const char szCFG_FileLog_MaxFileSize[]      = "FileLog_MaxFileSize";
const char szCFG_FileLog_Overwrite[]        = "FileLog_Overwrite";
const char szCFG_ScreenLog_Enable[]         = "ScreenLog_Enable";
const char szCFG_ScreenLog_RefreshInterval[]= "ScreenLog_RefreshInterval";
const char szCFG_ScreenLog_MaxLinesCount[]  = "ScreenLog_MaxLinesCount";

const char szCFG_LogDetails_LogMsgSendRecv[]= "LogDetails_LogMsgSendRecv";

const bool DEFAULT_SCREEN_LOG_ENA           = true;     
const int  DEFAULT_SCREEN_LOG_REFRESH       = 10;     
const bool DEFAULT_FILE_LOG_ENA             = false;
const int  DEFAULT_LOG_FILE_SIZE            = 256;
const int  DEFAULT_LOG_FILE_OWER            = false;
const int  DEFAULT_LOG_SCREEN_SIZE          = 2048;
const bool DEFAULT_LOG_MSG_SEND_RECV        = false;

const char g_szTEMINAL_TEXT[]               = "Terminal text message"
                                              " acknowledge status";
};


static const char* g_szCGEM_GUI_PATH  = "CGEM_HOME";

// This is declared in cgemapi2.so, need to put in header later.
// for now, just direct accesssing during linkage.
bool makeDirIfMissing(const std::string& whichDir);

cgemProvider::cgemProvider(const std::string& strConfigPath, const std::string& strLogPath, 
                           const std::string& strTesterName)
  : m_pDrv(NULL)
  , m_bLogInfoChanged(false)
  , m_bPauseLog(false)
{

    m_logInfo.m_bFLEnable = DEFAULT_FILE_LOG_ENA;
    m_logInfo.m_nFLMaxSize = DEFAULT_LOG_FILE_SIZE;
    m_logInfo.m_bFLOverwrite = DEFAULT_LOG_FILE_OWER;
    m_logInfo.m_bSLEnable = DEFAULT_SCREEN_LOG_ENA;
    m_logInfo.m_nSLRefreshInterval = DEFAULT_SCREEN_LOG_REFRESH;
    m_logInfo.m_nSLMaxLines = DEFAULT_LOG_SCREEN_SIZE;
    m_logInfo.m_bLogMsgSendRecv = DEFAULT_LOG_MSG_SEND_RECV;

    m_sRTPath = strConfigPath;


    bool l_useCgemEnv = false;

    if(!getRTPath(m_sRTPath, l_useCgemEnv))
    {
//        setMode(MODE_VIEWER);
        return;
    }
    
    if(!readConfig(m_sRTPath))
    {
//        setMode(MODE_VIEWER);
        return;
    }

    
    if(!initLogFile((l_useCgemEnv ? m_sEquipCfgDir : strLogPath), l_useCgemEnv))
    {
//        setMode(MODE_VIEWER);
        return;
    }

/* During the Unison build, can reivew it a template PP file is required,
 * in enVision mode, we are not usig it.
    if(!loadPPTempl(m_sEquipPPTemplFile))
    {
//        setMode(MODE_VIEWER);
        return;
    }
*/
    //WARNING: do not move the block below, timers should 
    //be initialized after readConfig() and before equipInit

    //BLOCK Begin

/*
    //Timers initialization:
    //Log timer: used to periodically examine the log and output its content
    //to the log window
    m_pTimerLog = new wxTimer(this, TIMER_LOG);
    m_pTimerLog->Start(m_logInfo.m_nSLRefreshInterval);
   
    //Log timer: used to periodically examine equipment states and 
    //output their descriptions to appropriate windows
    m_pTimerStates = new wxTimer(this, TIMER_STATES);
    m_pTimerStates->Start(10);
*/
    logInfo(">>>>Begin cgemEvxa session<<<<");

    //BLOCK End
 
    try
    {
        cgem::EquipLibIF cgemEvxaIf;

        cgemEvxaIf.pfnGetVersionStr        = cgemEvxaAPI::cgemGetVersionStr;    
        cgemEvxaIf.pfnGetName              = cgemEvxaAPI::cgemGetName;          
        cgemEvxaIf.pfnGetDesc              = cgemEvxaAPI::cgemGetDesc;          
        cgemEvxaIf.pfnInitEquipLib         = cgemEvxaAPI::cgemInitEquipLib;
        cgemEvxaIf.pfnDoneEquipLib         = cgemEvxaAPI::cgemDoneEquipLib;     
        cgemEvxaIf.pfnCanClose             = cgemEvxaAPI::cgemCanClose;         
        cgemEvxaIf.pfnShowEqConsole        = cgemEvxaAPI::cgemShowEqConsole;
        cgemEvxaIf.pfnHostRC               = cgemEvxaAPI::cgemHostRC;
        cgemEvxaIf.pfnHostERC              = cgemEvxaAPI::cgemHostERC;
        cgemEvxaIf.pfnPPValidate           = cgemEvxaAPI::cgemPPValidate;
        cgemEvxaIf.pfnGetProcessStateDesc  = cgemEvxaAPI::cgemGetProcessStateDesc;
        cgemEvxaIf.pfnGetProcessStateEvent = cgemEvxaAPI::cgemGetProcessStateEvent;
        cgemEvxaIf.pfnGoRemote             = cgemEvxaAPI::cgemGoRemote;         
        cgemEvxaIf.pfnGoLocal              = cgemEvxaAPI::cgemGoLocal;          
        cgemEvxaIf.pfnUpdatePPIDList       = cgemEvxaAPI::cgemUpdatePPIDList;   
        cgemEvxaIf.pfnHostSetECBefore      = cgemEvxaAPI::cgemHostSetECBefore;
        cgemEvxaIf.pfnHostSetECAfter       = cgemEvxaAPI::cgemHostSetECAfter;
        cgemEvxaIf.pfnGetARAMSCode         = cgemEvxaAPI::cgemGetARAMSCode;
        cgemEvxaIf.pfnOnControlStateChange = cgemEvxaAPI::cgemOnControlStateChange;
        cgemEvxaIf.pfnOnLinkStateChange    = cgemEvxaAPI::cgemOnLinkStateChange;
        cgemEvxaIf.pfnOnSpoolStateChange   = cgemEvxaAPI::cgemOnSpoolStateChange;
        cgemEvxaIf.pfnOnProcessStateChange   = cgemEvxaAPI::cgemOnProcessStateChange;
        cgemEvxaIf.pfnDisplayTerminalMessage   = cgemEvxaAPI::cgemDisplayTerminalMessage;


        // A temporary hack to pass EquipLibIF* pointer to this class without changing
        // base class in cgemapi2.so (for to keep it still usable for original cgemGUI).
        // (aararaty)
        char szHackParamStr[30];
        strcpy(szHackParamStr, "cgemEvxaHack");
        *((cgem::EquipLibIF**)(szHackParamStr + 14)) = &cgemEvxaIf;


        m_pDrv = cgem::EquipCtrl::getInstance(szHackParamStr, m_sEquipCfgFile.c_str(), 
                                              m_sEquipCfgDir.c_str(), &m_log);

        m_pDrv->setTesterName(strTesterName);

        if(m_logInfo.m_bLogMsgSendRecv)
        {
            m_pDrv->setLogVerbosity(cgem::cgLV_01);
        }
        else
        {
            m_pDrv->setLogVerbosity(cgem::cgLV_00);
        }

//        wxString sEquipLib;
//        sEquipLib.Printf("%s [%s - %s]", g_szAPPNAME, m_pDrv->getDesc(),
//            m_pDrv->getHSMSDesc());
//        SetTitle(sEquipLib);
        
        //switch to operator mode
//        setMode(MODE_OPER);
    }
    catch (cgem::CGEMErr& GErr) 
    {
        logErr(GErr.what());
//        setMode(MODE_VIEWER);
    }
    catch (std::bad_alloc const&)
    {
        logErr("Memory allocation error");
//        setMode(MODE_VIEWER);
    }
    catch (...)
    {
        logErr("Unknown error while creating equipment controller");
//        setMode(MODE_VIEWER);
    }
}


cgemProvider::~cgemProvider()
{
}


void cgemProvider::logErr(const char* pszMessage)
{
    m_log.add(cgem::Errr, g_szFROM, pszMessage);
    std::cerr << pszMessage;
}

void cgemProvider::logInfo(const char* pszMessage, bool bShowMsg)
{
    m_log.add(cgem::Info, g_szFROM, pszMessage);
    if(bShowMsg)
    {
        std::cerr << pszMessage;
    }
}

void cgemProvider::logWarn(const char* pszMessage, bool bShowMsg)
{
    m_log.add(cgem::Warn, g_szFROM, pszMessage);
    if(bShowMsg)
    {
        std::cerr << pszMessage;
    }
}


/*  Let it stay for quarantin for some time

void cgemProvider::setLogInfo(const LogInfo& li)
{
    m_logInfo = li;

    if(m_logInfo.m_bLogMsgSendRecv)
    {
        m_pDrv->setLogVerbosity(cgem::cgLV_01);
    }
    else
    {
        m_pDrv->setLogVerbosity(cgem::cgLV_00);
    }

    m_bLogInfoChanged = true;
}
*/

bool cgemProvider::getRTPath(std::string& sRTPath, bool& usingEnv)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet

    // agilliga: On enVision/Unison, environment variables should be avoided, only use if the default
    // setting is not available.
    // The config files for CGEM will be located in /opt/ltx/testers/<tester_name>/pwrup

    std::string sCfgPath = sRTPath;

    //read the szCGEM_GUI_PATH environment variable value
    
    usingEnv = false;
    char* szCfgPath = getenv(g_szCGEM_GUI_PATH);
    if(szCfgPath != NULL) {
        sCfgPath = szCfgPath;
        usingEnv = true;
    }

    //check if the path referenced by szCGEM_GUI_PATH exists
    if(0 != access(sCfgPath.c_str(), F_OK))
    {
        std::cerr << "ERROR: The path '" << sCfgPath.c_str() << "' referenced by '" << g_szCGEM_GUI_PATH
                  << " environment variable does not exist!" << std::endl;

        return false;
    }

    //append the trailing backslash if not present
    char c = sCfgPath.c_str()[strlen(sCfgPath.c_str()) - 1];
    if(c != '/')
    {
        sCfgPath += "/";
    }

    sRTPath = sCfgPath;

   return true;
}


bool cgemProvider::initLogFile(const std::string& sCfgDir, bool extendPath)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet
    bool bRet = false;

    std::string sLogFilePath(sCfgDir);
    if (extendPath) sLogFilePath += g_szLogDir;
    
    makeDirIfMissing(sLogFilePath);

    sLogFilePath += "/";

    std::string sLogFileName = sLogFilePath + g_szLogFileName;

    try
    {
        cgem::File file(sLogFileName.c_str(), "wb");

        m_logInfo.m_sLogFilePath = sLogFilePath;
        m_logInfo.m_sLogFileName = sLogFileName;

        bRet = true;
    }
    catch(...)
    {
        std::cerr << "Unable to open the '" << sLogFileName.c_str() 
                  << "' file for writing.\nMake sure if this file is accessible for writing!" << std::endl;
    }

    return bRet;
}


bool cgemProvider::readConfig(const std::string& sRTPath)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet

    //create the config file full name
//    wxString sCfgFullName = wxString::Format("%s%s.ini", 
//        sRTPath.c_str(), g_szAPPNAME);

//    if(!File::isExist(sCfgFullName.c_str()))
//    {
//        wxString sMsg = wxString::Format("Unable to read the '%s'"
//            " configuration file.\n"
//            "Make sure if this file exist and accessible for reading!", 
//            sCfgFullName.c_str());
//        wxMessageBox(sMsg, g_szAPPNAME, wxICON_ERROR, this);
//        return false;
//    }

    //initialize the INI file
//    wxFileConfig config(g_szAPPNAME, wxEmptyString, sCfgFullName);
//    config.SetExpandEnvVars();
   
    //read the config file values
//    if (!config.Read(szCFG_EquipLib_Name, &m_sEquipLib)) 
//    {
//        logParamCFG(szCFG_EquipLib_Name);
//        return false;
//    }
//    m_sEquipLib = "";

    m_sEquipCfgDir = sRTPath; 

    //append the trailing backslash if not present
    char c = m_sEquipCfgDir.c_str()[strlen(m_sEquipCfgDir.c_str()) - 1];
    if(c != '/')
    {
        m_sEquipCfgDir += "/";
    }

//    if (!config.Read(szCFG_EquipLib_CfgFile, &m_sEquipCfgFile)) 
//    {
//        logParamCFG(szCFG_EquipLib_CfgFile);
//        return false;
//    }

    m_sEquipCfgFile = m_sEquipCfgDir + "cgemEvxa-1.0.0.0.xml";

//    if (!config.Read(szCFG_EquipLib_PPTempl, &m_sEquipPPTemplFile)) 
//    {
//        logParamCFG(szCFG_EquipLib_PPTempl);
//        return false;
//    }
    m_sEquipPPTemplFile = "cgemEvxa_PP-1.0.0.0.xml";

    m_sEquipPPTemplFile = m_sEquipCfgDir + m_sEquipPPTemplFile;

    //TODO: add parameters validation code!

    //read the config file values
//    if (!config.Read(szCFG_AdminPassword, &m_sAdminPassword)) 
//    {
//        m_sAdminPassword = "";   
//    }

//    if (!config.Read(szCFG_FileLog_Enable, &m_logInfo.m_bFLEnable)) 
//    {
//        logParamCFG(szCFG_FileLog_Enable, DEFAULT_FILE_LOG_ENA);
//    }
    m_logInfo.m_bFLEnable = DEFAULT_FILE_LOG_ENA;

//    if (!config.Read(szCFG_ScreenLog_RefreshInterval, 
//        &m_logInfo.m_nSLRefreshInterval)) 
//    {
//        logParamCFG(szCFG_ScreenLog_RefreshInterval, DEFAULT_SCREEN_LOG_REFRESH);
//    }
    m_logInfo.m_nSLRefreshInterval = DEFAULT_SCREEN_LOG_REFRESH;

//    if (!config.Read(szCFG_FileLog_MaxFileSize, &m_logInfo.m_nFLMaxSize)) 
//    {
//        logParamCFG(szCFG_FileLog_MaxFileSize, DEFAULT_LOG_FILE_SIZE);
//    }
    m_logInfo.m_nFLMaxSize = DEFAULT_LOG_FILE_SIZE;

//    if (!config.Read(szCFG_FileLog_Overwrite, &m_logInfo.m_bFLOverwrite)) 
//    {
//        logParamCFG(szCFG_FileLog_Overwrite, DEFAULT_LOG_FILE_OWER);
//    }
    m_logInfo.m_bFLOverwrite = DEFAULT_LOG_FILE_OWER;

//    if (!config.Read(szCFG_ScreenLog_Enable, &m_logInfo.m_bSLEnable)) 
//    {
//        logParamCFG(szCFG_ScreenLog_Enable, DEFAULT_SCREEN_LOG_ENA);
//    }
    m_logInfo.m_bSLEnable = DEFAULT_SCREEN_LOG_ENA;

//    if (!config.Read(szCFG_ScreenLog_MaxLinesCount, &m_logInfo.m_nSLMaxLines)) 
//    {
//        logParamCFG(szCFG_ScreenLog_MaxLinesCount, DEFAULT_LOG_SCREEN_SIZE);
//    }
    m_logInfo.m_nSLMaxLines = DEFAULT_LOG_SCREEN_SIZE;

//    if (!config.Read(szCFG_LogDetails_LogMsgSendRecv, &m_logInfo.m_bLogMsgSendRecv)) 
//    {
//        logParamCFG(szCFG_LogDetails_LogMsgSendRecv, DEFAULT_LOG_MSG_SEND_RECV);
//    }
    m_logInfo.m_bLogMsgSendRecv = DEFAULT_LOG_MSG_SEND_RECV;

    return true;
}


bool cgemProvider::writeConfigLog(const std::string& sRTPath)
{
    // TODO: OTHER_ATENTION
    return true;
}

bool cgemProvider::loadPPTempl(const std::string& sEquipPPTemplFile)
{
    //WARNING: this function should not write anything to log
    //because the log is not initialized yet
    bool bRet = false;

    signed int lFileSize = cgem::File::getSize(sEquipPPTemplFile.c_str());
    if(lFileSize == 0)
    {
        std::cerr << "The '" << sEquipPPTemplFile << "' equipment PP template file does not exist!" << std::endl;

        return bRet;
    }

    char* pBuf = NULL;
    try
    {
        pBuf = new char[lFileSize + 1];

        cgem::File file(sEquipPPTemplFile.c_str(), "rb");
        file.read(pBuf, sizeof(char), lFileSize);
        pBuf[lFileSize] = '\0';
        
        m_sPPTempl = pBuf;

        delete[] pBuf;
        bRet = true;
    }
    catch(...)
    {
        delete[] pBuf;
        std::cerr << "Unable to open the '" << sEquipPPTemplFile << "' file for reading.\n"
                     "Make sure if this file is accessible for reading!" << std::endl; 
    }

    return bRet;
}


void cgemProvider::outputToLogWnd(const cgem::LogItem* pLogItem)
{
    cgemASSERT(pLogItem != NULL);
    
    std::string sData = pLogItem->szTimeStamp;
    sData += "\t";
    sData += cgem::LogCollector::getLogTypeDesc(pLogItem->type);
    sData += "\t";
    sData += pLogItem->szFrom;
    sData += "\t";
    sData += pLogItem->szMsg;
    sData += "\n";

    std::cout << sData << std::endl;
}


void cgemProvider::outputToLogFile(const cgem::LogItem* pLogItem)
{
    cgemASSERT(pLogItem != NULL);

    std::string sData = pLogItem->szTimeStamp;
    sData += "\t";
    sData += cgem::LogCollector::getLogTypeDesc(pLogItem->type);
    sData += "\t";
    sData += pLogItem->szFrom;
    sData += "\t";
    sData += pLogItem->szMsg;
    sData += "\n";

    const char* pszLogFileName = m_logInfo.m_sLogFileName.c_str();
    const char* pszLogFilePath = m_logInfo.m_sLogFilePath.c_str();

    try
    {
        if (cgem::File::getSize(pszLogFileName) < 
            m_logInfo.m_nFLMaxSize * 1000)
        {
            cgem::File file(pszLogFileName, "ab");
            file.write(sData.c_str(), sData.size(), 1);
        }
        else
        {
            if(m_logInfo.m_bFLOverwrite)
            {
                std::fstream fi;
                fi.open(pszLogFileName, std::ios_base::in);

                std::stringbuf sb;
                fi >> &sb;
                fi.close();

                std::string data = sb.str();

                size_t dataSize = data.size();
                size_t dataOffset = 0;

                size_t nFileSizeBytes = (size_t)m_logInfo.m_nFLMaxSize * 1000;

                while ((dataSize - dataOffset) > nFileSizeBytes)
                {
                    std::string::size_type pos = data.find("\n", dataOffset);
                    if(pos == std::string::npos)
                    {
                        break;
                    }
                    dataOffset = pos + 1; //because "\n" is 1 char
                }

                cgem::File file(pszLogFileName, "wb");
                file.write(data.c_str() + dataOffset, 
                    data.size() - dataOffset, 1);
                file.write(sData.c_str(), sData.size(), 1);
            }
            else
            {
                char buf[64] = {0};

                time_t ltime;
                struct tm* today;

                time(&ltime);
                today = localtime(&ltime);
                strftime(buf, 63, "%m%d%Y%H%M%S", today);

                static int iSault = 0;

                std::string sTmpFileName;
                format(sTmpFileName, "%scgem_%s%02d.log", 
                    pszLogFilePath, buf, (iSault++)%32);

                cgem::File::rename(pszLogFileName, sTmpFileName.c_str());

                cgem::File file(pszLogFileName, "wb");
                file.write(sData.c_str(), sData.size(), 1);
            }   
        }
    }
    catch(cgem::CGEMErr& gerr)
    {
        std::cerr << gerr.what() << std::endl;
    }
}

/*
void cgemProvider::refreshStates()
{
    if(!m_pDrv)
    {
        return;
    }


    //refresh link state if needed/changed
    static eCGLinkState prevLinkState = cgLinkUndef;
    eCGLinkState linkState = m_pDrv->getLinkState();
    if(prevLinkState == cgLinkUndef || 
        linkState != prevLinkState)
    {
        m_statCommState->SetLabel(CGStatesDesc::getLinkStateDesc(linkState));
        
        if (linkState == cgLinkDisabled)
        {
            m_btnLink->SetLabel(_("&Enable Link"));
            m_imCommState->SetBitmap(StateImages(ID_BITMAP_RED_LIGHT));
        }
        else if (linkState == cgLinkEnabledNotComm)
        {
            m_btnLink->SetLabel(_("&Disable Link"));
            m_imCommState->SetBitmap(StateImages(ID_BITMAP_YELLOW_LIGHT));
        }
        else
        {
            m_btnLink->SetLabel(_("&Disable Link"));
            m_imCommState->SetBitmap(StateImages(ID_BITMAP_GREEN_LIGHT));
        }

        prevLinkState = linkState;
    }

    //refresh control state if needed/changed
    static eCGControlState prevControlState = cgCntlPowerOn;
    eCGControlState controlState = m_pDrv->getControlState();
    if(prevControlState == cgCntlPowerOn || 
        controlState != prevControlState)
    {
        m_statControlState->SetLabel(
            CGStatesDesc::getControlStateDesc(controlState));

        if(controlState == cgEquipOffline)
        {
            m_btnControl->Enable(false);
            m_btnControlOffOn->SetLabel(_("Go O&nline"));
        }
        else if(controlState == cgAttemptOnline)
        {
            // No Action this is a substate of Off-Line 
            // CGEM will make another transition after the request
            // to go online is either accepted or rejected.
        }
        else if(controlState == cgHostOffline)
        {
            m_btnControl->Enable(false);
            m_btnControlOffOn->SetLabel(_("Go &Offline"));
        }
        else if(controlState == cgOnlineLocal)  
        {
            m_btnControl->Enable(true);
            m_btnControl->SetLabel(_("Go &Remote"));
            m_btnControlOffOn->SetLabel(_("Go &Offline"));
        }
        else if(controlState == cgOnlineRemote)  
        {
            m_btnControl->Enable(true);
            m_btnControl->SetLabel(_("Go &Local"));
            m_btnControlOffOn->SetLabel(_("Go &Offline"));
        }
        else
        {
            //do nothing
        }
        prevControlState = controlState;
    }

    //refresh spool state if needed/changed
    static eCGSpoolState prevSpoolState  = cgSpoolUndef;
    eCGSpoolState SpoolState  = m_pDrv->getSpoolState();

    if(prevSpoolState == cgSpoolUndef || 
        SpoolState != prevSpoolState)
    {
        m_statSpoolState->SetLabel(
            CGStatesDesc::getSpoolStateDesc(SpoolState));
        if (SpoolState == cgSpoolInactive)
        {
            m_imSpoolState->SetBitmap(StateImages(ID_BITMAP_GREEN_LIGHT));
        }
        else
        {
            m_imSpoolState->SetBitmap(StateImages(ID_BITMAP_RED_LIGHT));
        }

        prevSpoolState = SpoolState;
    }

    //refresh Process state if needed/changed
    static int iPrevProcessState  = -1;
    int iProcessState  = m_pDrv->getCurProcessState();

    if(iPrevProcessState == -1 || 
        iProcessState != iPrevProcessState)
    {
        m_statProcessState->SetLabel(m_pDrv->getProcessStateDesc(iProcessState));
        iPrevProcessState = iProcessState;
    }
    
    //refresh ARAMS state if needed/changed
    static wxString sPrevARState = "N/A";

    const char* pszARCurState = m_pDrv->getARAMS()->getCurSubstateCode();
    wxString sCurARState(pszARCurState);
    sCurARState += ":";
    sCurARState += m_pDrv->getARAMS()->getCurSubstateText();

    if(sCurARState != sPrevARState)
    {

        m_statAramsState->SetLabel(sCurARState);
        eARAMSState as = ARAMSCtrl::getARAMSBasicState(pszARCurState);

        if(as == PRODUCTIVE)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_GREEN_LIGHT));
        }
        else if(as == STANDBY)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_YELLOW_LIGHT));
        }
        else if(as == ENGINEERING)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_BLUE_LIGHT));
        }
        else if(as == SCHEDULED_DOWNTIME)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_LRED_LIGHT));                
        }
        else if(as == UNSCHEDULED_DOWNTIME)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_RED_LIGHT));                
        }
        else if(as == NON_SCHEDULED_TIME)
        {
            m_imAramsState->SetBitmap(StateImages(ID_BITMAP_GREY_LIGHT));                
        }
        else
        {
            //other states processing goes here
        }

        sPrevARState = sCurARState;
    }
}
*/

int cgemProvider::CheckEvents()
{
    if(NULL == cgemEvxaEventCollector::GetInstancePtr())
        return -1;

    cgemEvxaEvent* pEvent = NULL;

//    bool ok = true;
    while(NULL != (pEvent = cgemEvxaEventCollector::GetInstancePtr()->Pop()))
    {
        if(cgemEvxaEvent::EVT_RESTART_TESTER == pEvent->GetID())
            return 1;

        // ok &= ProcessEvent(pEvent);
        ProcessEvent(pEvent);

        // We procesed and pop'd the event from a FIFO, we must delete
        delete pEvent;
        pEvent = NULL;

    }

    return 0;
}


bool cgemProvider::ProcessEvent(cgemEvxaEvent* pEvent)
{
    if(NULL == pEvent)
        return false;


    bool ok = true;

    if(pEvent->GetID() >= cgemEvxaEvent::EVTS_COMMAND_BEGIN)
    {
        if(NULL == cgemCommandProcessor::GetInstancePtr())
            return false;

        ok = cgemCommandProcessor::GetInstancePtr()->ProcessEvent(pEvent);
    }
    else
    {
        switch(pEvent->GetID())
        {
            case cgemEvxaEvent::EVT_LOG_INFO:    logInfo(pEvent->GetText(), (1 == pEvent->GetInt(0)));
                                                    break;
            case cgemEvxaEvent::EVT_LOG_WARNING: logWarn(pEvent->GetText(), (1 == pEvent->GetInt(0)));
                                                    break;
            case cgemEvxaEvent::EVT_LOG_ERROR:   logErr(pEvent->GetText());
                                                    break;
            default: ok = false;
        }
    }
    return ok;
}


void cgemProvider::onTimerLog()
{
    if(m_bPauseLog)
    {
        return;
    }

    std::list<cgem::LogItem*> lstLog;
    m_log.get(lstLog);

    if(!lstLog.empty())
    {
        std::list<cgem::LogItem*>::iterator iter;
        for(iter = lstLog.begin(); iter != lstLog.end(); ++iter)
        {
            cgem::LogItem* pLogItem = (*iter);

            if(m_logInfo.m_bSLEnable)
            {
                outputToLogWnd(pLogItem);
            }

            if(m_logInfo.m_bFLEnable)
            {
                outputToLogFile(pLogItem);
            }
        }

//        if(m_logInfo.m_bSLEnable)
//        {
//            long lCount = (long)m_lstLog->GetItemCount() - 1;
//            if(lCount)
//            {
//                m_lstLog->EnsureVisible(lCount);
//            }
//        }
        m_log.free(lstLog);
    }
}


void logInfo(const std::string& sMsg, bool bCallAttention)
{
    cgemASSERT(cgemEvxaEventCollector::GetInstancePtr());
    cgemEvxaEvent* pEvent = new cgemEvxaEvent(cgemEvxaEvent::EVT_LOG_INFO, sMsg.c_str());
    pEvent->SetInt(0, bCallAttention ? 1 : 0);
    cgemEvxaEventCollector::GetInstancePtr()->Push(pEvent);
}


void logWarn(const std::string& sMsg, bool bCallAttention)
{
    cgemASSERT(cgemEvxaEventCollector::GetInstancePtr());
    cgemEvxaEvent* pEvent = new cgemEvxaEvent(cgemEvxaEvent::EVT_LOG_WARNING, sMsg.c_str());
    pEvent->SetInt(0, bCallAttention ? 1 : 0);
    cgemEvxaEventCollector::GetInstancePtr()->Push(pEvent);
}


void logErrr(const std::string& sMsg)
{
    cgemASSERT(cgemEvxaEventCollector::GetInstancePtr());
    cgemEvxaEvent* pEvent = new cgemEvxaEvent(cgemEvxaEvent::EVT_LOG_ERROR, sMsg.c_str());
    cgemEvxaEventCollector::GetInstancePtr()->Push(pEvent);
}


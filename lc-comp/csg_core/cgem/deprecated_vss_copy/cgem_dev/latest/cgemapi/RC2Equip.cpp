//-----------------------------------------------------------------------------
//
//  Workfile:       RC2Equip.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           9/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for all equipment dependent classes, that should
//                  communicate with CGEM.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           9/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "RC2Equip.h"
#include "EquipCntl.h"
#include "Logger.h"

#include <iostream>
#include <sys/timeb.h>
#include <time.h>

//support for opendir/readdir functions, 
//needed to read directory content
#ifndef WIN32
    #include <sys/types.h>
    #include <sys/stat.h>
    #include <dirent.h>
#endif

RC2Equip::RC2Equip()
{
    m_pEquipCntl = NULL;
    m_bTerminalTextReceived = false;
}

RC2Equip::~RC2Equip()
{

}

void RC2Equip::setProcessState(SECS_U1 CurrentState, SECS_U1 PreviousState) 
throw (CGEMErr)
{
    //when we change the process state it is necessary to perform
    //the following steps:
    //1. Set the GemProcessState SV
    //2. Set the GemPreviousProcessState SV
    //3. Signal the GemProcessStateChange to the host
    m_pEquipCntl->setVarValue("GemProcessState", &CurrentState);
    m_pEquipCntl->setVarValue("GemPreviousProcessState", &PreviousState);

    m_pEquipCntl->setEvent("GemProcessStateChange");
    m_pEquipCntl->getLog()->add(Info, "PSCH", "GemProcessStateChange");
}

void RC2Equip::setPPOperationStatus(const char* pszPPID, ePPOperation ppOper) 
throw (CGEMErr)
{
    m_pEquipCntl->setVarValue("GemPPChangeName", pszPPID, strlen(pszPPID));
    m_pEquipCntl->setVarValue("GemPPChangeStatus", &ppOper);
    
    m_pEquipCntl->setEvent("GemPPChangeEvent");
}

void RC2Equip::setPPExecVar(const char* pszPPID) 
throw (CGEMErr)
{
    m_pEquipCntl->setVarValue("GemPPExecName", pszPPID, strlen(pszPPID));
}

SECS_BYTE RC2Equip::getCommAck()
{
    return 0;
}

SECS_BYTE RC2Equip::getOfflineAck()
{
    return 0;
}

SECS_BYTE RC2Equip::getOnlineAck()
{
    SECS_BYTE ONLACK;

    eCGControlState curCntlState = m_pEquipCntl->getControlState();

    if (curCntlState == cgOnlineLocal ||
                curCntlState == cgOnlineRemote)
    {
        ONLACK = 2;
    }
    else if(curCntlState == cgEquipOffline)
    {
        ONLACK = 1;
    }
    else
    {
        ONLACK = 0;
    }
    
    return ONLACK;
}

SECS_BYTE RC2Equip::getEAC(VID uiID, CDataItem& diValue)
{
    SECS_BYTE  EAC = 0; // return code 
                        // 0 - accepted
                        // 1 - denied, at least one constant does not exist
                        // 2 - denied, busy
                        // 3 - denied, at least one constant out of range
                        // 4-63 - reserved, other equipment specific error

    return EAC;
}

SECS_BYTE RC2Equip::getTIAC(const char* pszDateTime, SECS_COUNT nFormat)
{
    SECS_BYTE TIAC = 0; //0 = OK
                        //1 = Error, not done
                        //2-63 Reserved    
    tm hostTime;
    memset(&hostTime, 0, sizeof(hostTime));

    if (nFormat == 12)
    {
        // 12 digits (YYMMDDHHmmSS) format
        sscanf( pszDateTime, "%2d%2d%2d%2d%2d%2d",
                &hostTime.tm_year,
                &hostTime.tm_mon,
                &hostTime.tm_mday,
                &hostTime.tm_hour,
                &hostTime.tm_min,
                &hostTime.tm_sec
              );
        
        if (hostTime.tm_year < 70) 
        {
            hostTime.tm_year += 2000;
        } 
        else 
        {
            hostTime.tm_year += 1900;
        }

        hostTime.tm_year -= 1900;
        hostTime.tm_mon -=1;
    }
    else if (nFormat == 16)
    {
        // 16 digits (YYYYMMDDHHmmSScc) format
        sscanf( pszDateTime, "%4d%2d%2d%2d%2d%2d",
                &hostTime.tm_year,
                &hostTime.tm_mon,
                &hostTime.tm_mday,
                &hostTime.tm_hour,
                &hostTime.tm_min,
                &hostTime.tm_sec
              );

        hostTime.tm_year -= 1900;
        hostTime.tm_mon -=1;
    }
    else
    {
        return 1;
    }

    try 
    {
        //do not use DST
        hostTime.tm_isdst = -1;

        time_t ht = mktime(&hostTime);
        if (ht != -1)
        {
            //store the host time in HostTimeWhenHostSetTime EC variable
            m_pEquipCntl->setVarValue("HostTimeWhenHostSetTime", &ht, 1);

            //store the current local time in LocalTimeWhenHostSetTime EC variable
            struct timeb curTime;
	        ftime(&curTime);
            struct tm* localTime = localtime(&curTime.time);

            time_t lt = mktime(localTime);

            if (lt != -1)
            {
                m_pEquipCntl->setVarValue("LocalTimeWhenHostSetTime", &lt, 1);
            }
            else
            {
                TIAC = 1;
            }
        }
        else
        {
            TIAC = 1;
        }
        
    }
    catch (CGEMErr)
    {
        TIAC = 1;   
    }

    return TIAC;
}

SECS_BYTE RC2Equip::getPPGNT(const char* pszPPID, SECS_U8 uiLength)
{
    SECS_B PPGNT = 0;   //Process program grant status, 1 byte
    
                        //0 = OK
                        //1 = Already have
                        //2 = No space
                        //3 = Invalid PPID
                        //4 = Busy, try later
                        //5 = Will not accept
                        //>5 = Other error
                        //6-63 Reserved

    if (strlen(pszPPID) > MAX_PPID)
    {
        PPGNT = 3;
    }

    return PPGNT;
}

SECS_BYTE RC2Equip::hostPPSend(const char* PPID, unsigned char* pBody, 
                     uint32 uiSize)
{
    SECS_B ACKC7 = 6;   //Acknowledge code, 1 byte

                        //0 = Accepted
                        //1 = Permission not granted
                        //2 = Length error
                        //3 = Matrix overflow
                        //4 = PPID not found
                        //5 = Mode unsupported
                        //>5 = Other error
                        //6-63 Reserved

    std::string sFileName;
    mapPPtoFile((const char*)PPID, sFileName);
    
    if (validatePP(PPID, pBody, uiSize) && strlen(PPID) <= MAX_PPID)
    {
        FILE* pp = NULL; 
        if((pp = fopen(sFileName.c_str(), "wb")) != NULL )
        {
            fwrite(pBody, sizeof(unsigned char), uiSize, pp);

            fflush(pp);
            fclose(pp);

            ACKC7 = 0;
        }
        else
        {
            ACKC7 = 1;
        }
    }
    else
    {
        ACKC7 = 1;
    }
        
    return ACKC7;
}

void RC2Equip::mapPPtoFile(const char* PPID, std::string& sFileName)
{
    char szFileName[PATH_MAX + 1];
    if (m_pEquipCntl->getPPDir())
    {
        //Map the PPID to the real file name
        sprintf(szFileName, "%s/%s", m_pEquipCntl->getPPDir(), PPID);
    }
    else
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2EQUIP", 
            "GemPPDir variable is not set, unable to access PP directory");
    }

    sFileName = szFileName;
}

bool RC2Equip::validatePP(const char* PPID, unsigned char* pBody, 
                          uint32 uiSize)
{
    bool bRet = false;   
    
    if (uiSize != 0)
    {
        bRet = true;
     }

    return bRet;
}

int RC2Equip::getPPSize(const char* PPID)
{
    int iRet = -1; //error

    std::string sFileName;
    mapPPtoFile(PPID, sFileName);

    FILE* pp = NULL; 
    if((pp = fopen(sFileName.c_str(), "rb")) != NULL )
    {
        int nRes = fseek(pp, 0L, SEEK_SET);
            nRes = fseek(pp, 0L, SEEK_END);

        long position = ftell(pp);
        if (position)
        {
            iRet = position;
        }
        fclose(pp);
    }
    return iRet;
}

bool RC2Equip::getPPData(const char* PPID, unsigned char* pBody, 
                         uint32 uiSize)
{
    bool bRet = false;

    std::string sFileName;
    mapPPtoFile(PPID, sFileName);
    
    FILE* pp = NULL; 

    if((pp = fopen(sFileName.c_str(), "rb")) != NULL )
    {
        int iCount = fread(pBody, sizeof(unsigned char), uiSize, pp);
        if (iCount)
        {
            bRet = true;
        }
        fclose(pp);
    }
    
    return bRet;   
}

bool RC2Equip::writePPData(const char* PPID, unsigned char* pBody, 
                 uint32 uiSize)
{
    bool bRet = false;

    std::string sFileName;
    mapPPtoFile(PPID, sFileName);    

    if (validatePP(PPID, pBody, uiSize))
    {
        FILE* pp = NULL; 
        int nCount = 0;
        if((pp = fopen(sFileName.c_str(), "wb")) != NULL )
        {
            nCount = fwrite(pBody, sizeof(unsigned char), uiSize, pp);
            if (nCount)
            {
                bRet = true;
            }
            fflush(pp);
            fclose(pp);
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "The process program %s validation failed", PPID);
        m_pEquipCntl->getLog()->add(Info,  "RC2EQUIP", sErrDesc.c_str());

        try
        {
            //this is strange, but SECSIM PRO's i_pp gem compliancy
            //script does not accepts GemBadPPDownload event if 
            //it is sent immediately after we figure out that 
            //the Process program is invalid(suspected something 
            //wrong in SECSIM PRO), so we need to wait a little.

            Thread::sleep(1000);
            m_pEquipCntl->setEvent("GemBadPPDownload");
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, 
                "RC2EQUIP", E.what());
        }
    }

    return bRet;
}

bool RC2Equip::deletePP(const char* PPID)
{
    bool bRet = false;

    std::string sFileName;
    mapPPtoFile(PPID, sFileName);
    
    
    FILE* pp = NULL; 
    if((pp = fopen(sFileName.c_str(), "rb")) != NULL )
    {
        fclose(pp);
        if (remove(sFileName.c_str()) != -1)
        {
            bRet = true;
        }
    }
    return bRet;
}

void RC2Equip::getPPList(std::list<std::string>& lstPP)
{
#ifdef WIN32

    WIN32_FIND_DATA FileData; 
    HANDLE hSearch; 
    char szDirPath[PATH_MAX + 1]; 
    char szNewPath[PATH_MAX + 1]; 


    if(m_pEquipCntl->getPPDir())
    {
        sprintf(szNewPath, "%s", m_pEquipCntl->getPPDir());
    
        //storing the current directory
        GetCurrentDirectory(PATH_MAX, szDirPath);

        if (SetCurrentDirectory(szNewPath))
        {
            // Start searching for all files in the current directory. 
            hSearch = FindFirstFile("*.*", &FileData); 
            if (hSearch != INVALID_HANDLE_VALUE) 
            { 
                addFoundPPtoList(FileData, lstPP);
            
                bool bFinished = false;
                while (!bFinished) 
                { 
                    if (FindNextFile(hSearch, &FileData)) 
                    {
                        addFoundPPtoList(FileData, lstPP);
                    }
                    else
                    {
                        bFinished = true; 
                    }
                } 
                // Close the search handle. 
                FindClose(hSearch);
            }
            SetCurrentDirectory(szDirPath);
        }
        else
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2EQUIP", 
                "PP directory does not exist");
        }
    }
    else
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2EQUIP", 
            "GemPPDir variable is not set, unable to access PP directory");
    }

#else

    const char* szDir = m_pEquipCntl->getPPDir(); //current directory
    if (szDir)
    {
        DIR* dir = NULL;;
        struct dirent* entry;
        char szEntryPath[PATH_MAX + 1];
        size_t pathLen;

        //Copy the dir name to the szEntryPath
        strncpy(szEntryPath, szDir, sizeof(szEntryPath));
        pathLen = strlen(szDir);

        if (szEntryPath[pathLen - 1] != '/')
        {
            szEntryPath[pathLen] = '/';
            szEntryPath[pathLen + 1] = '\0';
            ++pathLen;
        }

        //Starting the directory processing
        dir = opendir(szDir);

        if (dir != NULL)
        {
            while((entry = readdir(dir)) != NULL)
            {
                strncpy(szEntryPath + pathLen, entry->d_name, 
                    sizeof(szEntryPath) - pathLen);

                struct stat st;
                lstat(szEntryPath, &st);

                if (S_ISREG(st.st_mode))
                {
                    lstPP.push_back(entry->d_name);
                }
            }
            closedir(dir);
        }
        else
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2EQUIP", 
                "PP directory does not exist");
        }
    }
    else
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2EQUIP", 
            "GemPPDir variable is not set, unable to access PP directory");
    }


#endif //#ifdef WIN32
}


#ifdef WIN32
void RC2Equip::addFoundPPtoList(WIN32_FIND_DATA& FileData, 
                                std::list<std::string>& lstPP)
{
    char* pchFileName = FileData.cFileName;
    if (strcmp(pchFileName, ".") != 0 && 
        strcmp(pchFileName, "..") != 0 &&
        !(FileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
    {
        char* pchItem = new char[MAX_PPID + 1];
        memset(pchItem, 0, MAX_PPID + 1);

        //avoid the problems with buffer overflow
        if (strlen(FileData.cFileName) <= MAX_PPID)
            strcpy(pchItem, FileData.cFileName);
        else
            strncpy(pchItem, FileData.cFileName, MAX_PPID);

        lstPP.push_back(pchItem);

        delete[] pchItem;
    }
}
#endif

eHCACK RC2Equip::hostRemoteCommand(CDataItem& diCommand, 
                                   CDataItem& diRespond)
{
    return HCACK_CMD_NOT_EXIST;
}


SECS_B RC2Equip::terminalDisplaySingle(SECS_B TID, const char* pszText)
{
    SECS_B ACKC10 = 0;  //Acknowledge Code, 1 byte

                        //0 = Accepted for display
                        //1 = Message will not be displayed
                        //2 = Terminal not available
                        //3-63 Reserved

    terminalTextReceived();

    return ACKC10;
}

SECS_B RC2Equip::terminalDisplayMulti(SECS_B TID, 
                                      std::list<std::string>& lstTextLines)
{
    SECS_B ACKC10 = 0;  //Acknowledge Code, 1 byte

                        //0 = Accepted for display
                        //1 = Message will not be displayed
                        //2 = Terminal not available
                        //3-63 Reserved

    terminalTextReceived();
    
    return ACKC10;
}

void RC2Equip::terminalTextRecognized()
{
    m_bTerminalTextReceived = false;
}


bool RC2Equip::isTerminalTextReceived()
{
    return m_bTerminalTextReceived;
}

void RC2Equip::terminalTextReceived()
{
    m_bTerminalTextReceived = true;
}

bool RC2Equip::noteControlStateChange(eCGControlState PrevState, 
                                    eCGControlState CurState)
{
    m_pEquipCntl->getLog()->add(DiagL05, "CSCH", "Current control state: %s", 
        CGStatesDesc::getControlStateDesc(CurState));

    return true;
}

void RC2Equip::noteLinkStateChange(eCGLinkState PrevState, 
                         eCGLinkState CurState)
{
    m_pEquipCntl->getLog()->add(DiagL05, "LSCH", "Current link state: %s", 
        CGStatesDesc::getLinkStateDesc(CurState));
}

void RC2Equip::noteSpoolStateChange(eCGSpoolState PrevState, 
                          eCGSpoolState CurState)
{
    m_pEquipCntl->getLog()->add(DiagL05, "SSCH", "Current spool state: %s", 
        CGStatesDesc::getSpoolStateDesc(CurState));
}

void RC2Equip::noteVarValueChange(VID uiVarID)
{
    m_pEquipCntl->getLog()->add(DiagL05, "VCH", 
        "Variable with ID = %u is changed", uiVarID);
}

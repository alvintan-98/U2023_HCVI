//-----------------------------------------------------------------------------
//
//  Workfile:       FileQueue.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           16/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Implements a ring queue of FIFO type for the 
//                  fixed size data items stored in the file.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           16/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------
#include "FileQueue.h"
#include <time.h>
#include <assert.h>
#include "Logger.h"

#include <vector>

FileQueue::FileQueue()
{
    memset(&m_hdr, 0, sizeof(m_hdr));

    m_sFileName = "";
    m_uiItemMaxSize = 0;
    m_uiItemsMaxCount = 0;
    m_uiItemsActualCount = 0;
    m_uiHeadPos = 0;
    m_uiTailPos = 0;

    m_bFull = false;
    m_bIsInitialized = false;
}

FileQueue::~FileQueue()
{

}

eFQErr FileQueue::init(const char* pszFileName, uint32 uiItemMaxSize,
                       uint32 uiItemsMaxCount)
{
    eFQErr ret = FQ_UNKNOWN_ERR;
    if (pszFileName && uiItemMaxSize && uiItemsMaxCount)
    {
        m_sFileName = pszFileName;
        m_uiItemMaxSize = uiItemMaxSize;
        m_uiItemsMaxCount = uiItemsMaxCount + 1;

        FILE* pFile = fopen(pszFileName, "rb");
        if(pFile == NULL)
        {
            //file doesn't exist, we will create a new one
            ret = createFile(m_sFileName.c_str(), 
                m_uiItemMaxSize, m_uiItemsMaxCount);
        }
        else
        {
            //file exist, we are going to read its header and initialize
            //internal structures
            ret = initFromFile(pFile, m_uiItemMaxSize, m_uiItemsMaxCount);
            fclose(pFile);
        }
    }
    else
    {
        ret = FQ_WRONG_INIT_PARAM;
    }

    if(ret == FQ_OK)
    {
        m_bIsInitialized = true;
    }
        
    return ret;
}

eFQErr FileQueue::push(const void* pvData, uint32 uiActualSize)
{
    eFQErr ret = FQ_UNKNOWN_ERR;

    if (!pvData || (uiActualSize > m_uiItemMaxSize))
    {
        //we will not store invalid data items
        return FQ_WRONG_DATAITEM;
    }

    if(!m_bIsInitialized)
    {
        return FQ_NOT_INITIALIZED;
    }
    
    //Step1: Get the tail
    long lOffset = getTailOffset();    

    //Step2: Write data to the file in the tail position
    ret = writeTo(lOffset, pvData, uiActualSize);

    //Step3: Update the head and tail
    if (ret == FQ_OK)
    {
        ++m_uiTailPos;

        if (m_uiTailPos == m_uiItemsMaxCount)
        {
            //ensure 'ring' property of buffer
            m_uiTailPos = 0;
        }

        if(m_bFull)
        {
            //ensure 'ring' property of buffer
            m_uiHeadPos = (m_uiHeadPos + 1) % m_uiItemsMaxCount;
        }

        if(!m_bFull)
        {
            ++m_uiItemsActualCount;

            //vector with n elements contains a queue with n-1 element
            //(one empty for the tail)
            if (m_uiItemsActualCount == m_uiItemsMaxCount - 1)
            {
                m_bFull = true; 
            }
        }

        /*
        Logger::dbgAdd(NULL, "Head %u, Tail %u, Actual Count %u", 
            m_uiHeadPos, m_uiTailPos, m_uiItemsActualCount);
        */

        ret = updateHeader();

        if (ret == FQ_OK)
        {
            lOffset = lOffset = getTailOffset();
            ret = writeZeroesTo(lOffset);
        }
    }

    return ret;
}   

eFQErr FileQueue::pop()
{
    eFQErr ret = FQ_UNKNOWN_ERR;

    if(!m_bIsInitialized)
    {
        return FQ_NOT_INITIALIZED;
    }

    if(m_uiTailPos == m_uiHeadPos || 
       m_uiItemsActualCount == 0)
    {
        return FQ_NO_DATAITEM;
    }

    long lOffset = getHeadOffset();

    ret = writeZeroesTo(lOffset);

    if (ret == FQ_OK)
    {
        //because we remove the current head, the new 
        //head will be the next element
        ++m_uiHeadPos;
    
        //and actual element count is decreased also
        --m_uiItemsActualCount;

        if (m_bFull)
        {
            //even if one element is removed from the queue
            //it becomes to filled partially
            m_bFull = false;
        }
        if (m_uiHeadPos == m_uiItemsMaxCount)
        {
            //ensure 'ring' property of buffer
            m_uiHeadPos = 0;
        }

        /*
        Logger::dbgAdd(NULL, "Head %u, Tail %u, Actual Count %u", 
            m_uiHeadPos, m_uiTailPos, m_uiItemsActualCount);
        */

        ret = updateHeader();
    }
    return ret;
}


eFQErr FileQueue::topData(void* pvData, uint32& uiActualSize) 
{
    eFQErr ret = FQ_UNKNOWN_ERR;
    
    if (!pvData || (uiActualSize > m_uiItemMaxSize))
    {
        return FQ_WRONG_DATAITEM;
    }

    if(!m_bIsInitialized)
    {
        return FQ_NOT_INITIALIZED;
    }

    if(m_uiTailPos == m_uiHeadPos || 
       m_uiItemsActualCount == 0)
    {
        return FQ_NO_DATAITEM;
    }
    
    //Step 1: Get head offset
    long lOffset = getHeadOffset(); 

    //Step2: Read data from the file from head position
    ret = readDataFrom(lOffset, pvData, uiActualSize);
    
    return ret;
}


eFQErr FileQueue::topInfo(ItemHeader& itemHdr)
{
    eFQErr ret = FQ_UNKNOWN_ERR;

    if(!m_bIsInitialized)
    {
        return FQ_NOT_INITIALIZED;
    }

    if(m_uiTailPos == 0 &&
       m_uiHeadPos == 0)
    {
        return FQ_NO_DATAITEM;
    }

    //Step 1: Get head offset
    long lOffset = getHeadOffset();    
    
    //Step2: Read data from the file from head position
    ret = readHeaderFrom(lOffset, itemHdr);

    return ret;
}

bool FileQueue::isEmpty()const 
{
    return m_uiItemsActualCount ? false : true;
}

eFQErr FileQueue::removeAll()
{
    eFQErr ret = FQ_UNKNOWN_ERR;
    
    if(!m_bIsInitialized)
    {
        return FQ_NOT_INITIALIZED;
    }

    ret = createFile(m_sFileName.c_str(), 
        m_uiItemMaxSize, m_uiItemsMaxCount);

    return ret;
}

eFQErr FileQueue::createFile(const char* pszFileName, uint32 uiItemMaxSize, 
                             uint32 uiItemsMaxCount)
{
    eFQErr ret = FQ_UNKNOWN_ERR;

    FILE* pFile = fopen(pszFileName, "w+b");
    if(pFile == NULL)
    {
        //we can not create a file for read and write
        ret = FQ_IO_ERR;
    }
    else
    {
        //creating file header
        strcpy(m_hdr.szSignature, DESC_FQ_SIGN);
        m_hdr.uiMagic = DESC_FQ_MAGIC;
        m_hdr.uiLastHeadPos = 0;
        m_hdr.uiLastTailPos = 0;
        m_hdr.uiLastItemMaxSize = uiItemMaxSize;
        m_hdr.uiLastItemsMaxCount = uiItemsMaxCount;
        m_hdr.uiLastItemsActualCount = 0;

        int iWritten = fwrite(&m_hdr, sizeof(m_hdr), 1, pFile);
        if(iWritten)
        {
            uint32 uiCurPos = sizeof(m_hdr);

            fseek(pFile, uiCurPos, SEEK_SET);
            uint32 uiCount = 0;

            //Data item header
            ItemHeader itemHdr;
            memset(&itemHdr, 0, sizeof(itemHdr));

            //Actual data item
            char* itemBuf = new char[uiItemMaxSize];
            if (itemBuf)
            {
                memset(itemBuf, 0, uiItemMaxSize);

                while (uiCount < uiItemsMaxCount)
                {
                    //allocating the space in the file for data items    

                    iWritten = fwrite(&itemHdr, sizeof(itemHdr), 1, pFile);
                    if (iWritten)
                    {
                        iWritten = fwrite(itemBuf, uiItemMaxSize, 1, pFile);   

                        if (!iWritten)
                        {
                            ret = FQ_WRITE_ERR;
                            break;
                        }
                    }
                    else
                    {
                        ret = FQ_WRITE_ERR;
                        break;
                    }
                    
                    //everything is OK, writing next portion
                    ++uiCount;
                }

                delete[] itemBuf;
            }
            else
            {
                ret = FQ_BUFF_ALLOC_ERR;
            }

            if (uiCount == uiItemsMaxCount)
            {
                ret = FQ_OK;
                fflush(pFile);
                fclose(pFile);
            }
        }
        else
        {
            ret = FQ_WRITE_ERR;
        }    
    }

    return ret;
}

eFQErr FileQueue::initFromFile(FILE* pFile, uint32 uiItemMaxSize, 
                               uint32 uiItemsMaxCount)
{
    eFQErr ret = FQ_UNKNOWN_ERR;

    //temporary header struct
    Header hdr;

    int iRead = fread(&hdr, sizeof(hdr), 1, pFile);
    if(iRead)
    {
        if(strcmp(hdr.szSignature, DESC_FQ_SIGN) == 0 &&
           hdr.uiMagic == DESC_FQ_MAGIC)
        {
            if (hdr.uiLastItemMaxSize == uiItemMaxSize &&
                hdr.uiLastItemsMaxCount == uiItemsMaxCount)
            {
                m_hdr = hdr;
                
                m_uiItemMaxSize = m_hdr.uiLastItemMaxSize;
                m_uiItemsMaxCount = m_hdr.uiLastItemsMaxCount;
                m_uiItemsActualCount = m_hdr.uiLastItemsActualCount;
                m_uiHeadPos = m_hdr.uiLastHeadPos;
                m_uiTailPos = m_hdr.uiLastTailPos;
                m_bFull = m_hdr.bFull;
                
                ret = FQ_OK;
            }
            else
            {
                ret = FQ_WRONG_SIZING;
            }
        }
        else
        {
            ret = FQ_WRONG_FILE;
        }
    }
    else
    {
        ret = FQ_READ_ERR;
    }

    return ret;
}

eFQErr FileQueue::updateHeader()
{
    eFQErr ret = FQ_UNKNOWN_ERR;

    FILE* pFile = fopen(m_sFileName.c_str(), "r+b");
    if(pFile == NULL)
    {
        ret = FQ_IO_ERR;
    }
    else
    {

        //store current position in file 
        long lPos = ftell(pFile);
    
        if (lPos != -1L)
        {
            //seek to begin of file
            int iSeekRes = fseek(pFile, 0, SEEK_SET);
    
            if(iSeekRes == 0)
            {
                //update header

                m_hdr.uiLastItemMaxSize = m_uiItemMaxSize;
                m_hdr.uiLastItemsMaxCount = m_uiItemsMaxCount;
                m_hdr.uiLastItemsActualCount = m_uiItemsActualCount;
                m_hdr.uiLastHeadPos = m_uiHeadPos;
                m_hdr.uiLastTailPos = m_uiTailPos;
                m_hdr.bFull = m_bFull;

                int iWritten = fwrite(&m_hdr, sizeof(m_hdr), 
                    1, pFile);

                if(iWritten)
                {
                    ret = FQ_OK;
                }
                else
                {
                    ret = FQ_WRITE_ERR;   
                }
            }
            else
            {
                ret = FQ_WRITE_ERR;
            }
            if (ret == FQ_OK)
            {
                //restore current position in file 
                iSeekRes = fseek(pFile, lPos, SEEK_SET);
                if (iSeekRes != 0)
                {
                    ret = FQ_IO_ERR;
                }
            }
        }
        else
        {
            ret = FQ_IO_ERR;
        }

        fflush(pFile);
        fclose(pFile);
    }
    return ret;
}

eFQErr FileQueue::writeTo(long lPos, const void* pvData, 
                          uint32 uiActualSize)
{
    eFQErr ret = FQ_UNKNOWN_ERR;
    
    FILE* pFile = fopen(m_sFileName.c_str(), "r+b");
    if(pFile != NULL)
    {
        int iSeekRes = fseek(pFile, lPos, SEEK_SET);
    
        if(iSeekRes == 0)
        {
            //creating the header for data item to be written
            ItemHeader iHdr;
            memset(&iHdr, 0, sizeof(iHdr));

            strcpy(iHdr.szDateTime,getTimeStamp());
            iHdr.uiDataActualSize = uiActualSize;
        
            //writing header
            int iWritten = fwrite(&iHdr, sizeof(iHdr), 1, pFile);
            if(iWritten)
            {
                //writing data
                iWritten = fwrite(pvData, uiActualSize, 1, pFile);
                if(iWritten)
                {
                    ret = FQ_OK;
                }
                else
                {
                    ret = FQ_WRITE_ERR;   
                }
            }
            else
            {
                ret = FQ_WRITE_ERR;   
            }
        }
        else
        {
            ret = FQ_IO_ERR;
        }
        fflush(pFile);
        fclose(pFile);
    }
    else
    {
        ret = FQ_IO_ERR;
    }

    return ret;
}

eFQErr FileQueue::readDataFrom(long lPos, void* pvItemData, 
                               uint32 uiActualSize)
{
    eFQErr ret = FQ_UNKNOWN_ERR;
    
    FILE* pFile = fopen(m_sFileName.c_str(), "r+b");
    if(pFile != NULL)
    {
        int iSeekRes = fseek(pFile, lPos, SEEK_SET);
    
        if(iSeekRes == 0)
        {
            //reading header
            ItemHeader itemHeader;
            int iRead = fread(&itemHeader, sizeof(itemHeader), 1, pFile);
            if(iRead)
            {
                //reading data
                iRead = fread(pvItemData, uiActualSize, 1, pFile);
                if(iRead)
                {
                    ret = FQ_OK;
                }
                else
                {
                    ret = FQ_READ_ERR;   
                }
            }
            else
            {
                ret = FQ_READ_ERR;   
            }
        }
        else
        {
            ret = FQ_IO_ERR;
        }
        fflush(pFile);
        fclose(pFile);
    }
    else
    {
        ret = FQ_IO_ERR;
    }

    return ret;
}


eFQErr FileQueue::readHeaderFrom(long lPos, ItemHeader& itemHdr)
{
    eFQErr ret = FQ_UNKNOWN_ERR;
    
    FILE* pFile = fopen(m_sFileName.c_str(), "r+b");
    if(pFile != NULL)
    {
        int iSeekRes = fseek(pFile, lPos, SEEK_SET);
    
        if(iSeekRes == 0)
        {
            //reading header
            int iRead = fread(&itemHdr, sizeof(itemHdr), 1, pFile);
            if(iRead)
            {
                ret = FQ_OK;
            }
        }
        else
        {
            ret = FQ_READ_ERR;   
        }
        fclose(pFile);
    }
    else
    {
        ret = FQ_IO_ERR;
    }

    return ret;
}


eFQErr FileQueue::writeZeroesTo(long lPos)
{
    eFQErr ret = FQ_UNKNOWN_ERR;
    
    int iDataItemSize = sizeof(ItemHeader) + m_uiItemMaxSize;
    char chZero = '\0';
        
    FILE* pFile = fopen(m_sFileName.c_str(), "r+b");
    if(pFile != NULL)
    {
        int iSeekRes = fseek(pFile, lPos, SEEK_SET);
        if(iSeekRes == 0)
        {
            int iWritten=0;
            for (int i = 0; i < iDataItemSize; i++)
            {
                iWritten = fwrite(&chZero, sizeof(char), 1, pFile);
            }
            if(iWritten)
            {
                ret = FQ_OK;
            }
            else
            {
                ret = FQ_WRITE_ERR;   
            }

            fflush(pFile);
            fclose(pFile);
        }
        else
        {
            ret = FQ_IO_ERR;
        }
    }
    else
    {
        ret = FQ_IO_ERR;
    }

    return ret;
}

long FileQueue::getHeadOffset()
{
    static uint32 uiPrefix = sizeof(Header);
    static uint32 uiItemTotalSize = sizeof(ItemHeader) + m_uiItemMaxSize;

    return (uiPrefix  + m_uiHeadPos * uiItemTotalSize); 
}

long FileQueue::getTailOffset()
{
    static uint32 uiPrefix = sizeof(Header);
    static uint32 uiItemTotalSize = sizeof(ItemHeader) + m_uiItemMaxSize;

    return (uiPrefix  + m_uiTailPos * uiItemTotalSize); 
}

const char* FileQueue::getTimeStamp()
{
    time_t ltime;
    struct tm* today;
    
    static char szTimeStamp[MAX_DATE_TIME_LEN + 1];

    time(&ltime);
    today = localtime(&ltime);
    strftime(szTimeStamp, MAX_DATE_TIME_LEN,  "%Y%m%d%H%M%S", today);

    return szTimeStamp;

}

eFQErr FileQueue::getUserData(void* pvData, uint32 uiMaxSize)
{
    assert(pvData != NULL);

    eFQErr ret = FQ_UNKNOWN_ERR;

    if (uiMaxSize > DESC_FQ_USERDATA_LEN)
    {
       ret = FQ_WRONG_SIZING;
    }
    else
    {
        FILE* pFile = fopen(m_sFileName.c_str(), "r+b");
        if(pFile == NULL)
        {
            ret = FQ_IO_ERR;
        }
        else
        {
            //temporary header struct
            Header hdr;

            int iRead = fread(&hdr, sizeof(hdr), 1, pFile);
            if(iRead)
            {
                memcpy(pvData, hdr.szUserHeader, uiMaxSize);
                ret = FQ_OK;
            }
            else
            {
                ret = FQ_READ_ERR;
            }
            fflush(pFile);
            fclose(pFile);
        }
    }
    return ret;   
}

eFQErr FileQueue::setUserData(const void* pvData, uint32 uiMaxSize)
{
    assert(pvData != NULL);

    eFQErr ret = FQ_UNKNOWN_ERR;

    FILE* pFile = fopen(m_sFileName.c_str(), "r+b");
    if(pFile == NULL)
    {
        ret = FQ_IO_ERR;
    }
    else
    {
        //store current position in file 
        long lPos = ftell(pFile);
    
        if (lPos != -1L)
        {
            //seek to begin of file
            int iSeekRes = fseek(pFile, 0, SEEK_SET);
    
            if(iSeekRes == 0)
            {
                //update header

                m_hdr.uiLastItemMaxSize = m_uiItemMaxSize;
                m_hdr.uiLastItemsMaxCount = m_uiItemsMaxCount;
                m_hdr.uiLastItemsActualCount = m_uiItemsActualCount;
                m_hdr.uiLastHeadPos = m_uiHeadPos;
                m_hdr.uiLastTailPos = m_uiTailPos;
                m_hdr.bFull = m_bFull;

                memcpy(m_hdr.szUserHeader, pvData, uiMaxSize);

                int iWritten = fwrite(&m_hdr, sizeof(m_hdr), 
                    1, pFile);

                if(iWritten)
                {
                    ret = FQ_OK;
                }
                else
                {
                    ret = FQ_WRITE_ERR;   
                }
            }
            else
            {
                ret = FQ_WRITE_ERR;
            }
            if (ret == FQ_OK)
            {
                //restore current position in file 
                iSeekRes = fseek(pFile, lPos, SEEK_SET);
                if (iSeekRes != 0)
                {
                    ret = FQ_IO_ERR;
                }
            }
        }
        else
        {
            ret = FQ_IO_ERR;
        }

        fflush(pFile);
        fclose(pFile);
    }
    return ret;
}

const char* FileQueue::getErrorDesc(eFQErr err)
{
    if (err == FQ_OK)
    {
        return "FileQueue: No error";
    }
    else if (err == FQ_WRONG_INIT_PARAM)
    {
        return "FileQueue: Wrong initial parameter(s) given";
    }
    else if (err == FQ_WRONG_FILE)
    {
        return "FileQueue: Wrong file format";
    }
    else if (err == FQ_WRONG_SIZING)
    {
        return "FileQueue: Existing file has different message size/count"\
            " attributes";
    }
    else if (err == FQ_IO_ERR)
    {
        return "FileQueue: File I/O error";
    }
    else if (err == FQ_READ_ERR)
    {
        return "FileQueue: File read error";
    }
    else if (err == FQ_WRITE_ERR)
    {
        return "FileQueue: File write error";
    }
    else if (err == FQ_BUFF_ALLOC_ERR)
    {
        return "FileQueue: Memory buffer allocation error";
    }
    else if (err == FQ_WRONG_DATAITEM)
    {
        return "FileQueue: Wrong data item";
    }
    else if (err == FQ_NO_DATAITEM)
    {
        return "FileQueue: Queue contains no data";
    }
    else if (err == FQ_NOT_INITIALIZED)
    {
        return "FileQueue: Queue has not been initialized yet";
    }
    else
    {
        return "FileQueue: unknown  error";
    }
}


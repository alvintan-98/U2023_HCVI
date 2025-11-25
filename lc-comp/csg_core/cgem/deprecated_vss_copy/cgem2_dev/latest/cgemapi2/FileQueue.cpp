//-----------------------------------------------------------------------------
//
//  Workfile:       FileQueue.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Implements a ring queue of FIFO type for the 
//                  fixed size data items stored in the file.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           23/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "FileQueue.h"

#define DESC_FQ_SIGN    "FQUE1.0"
#define DESC_FQ_MAGIC   0x0010F7A7

using namespace cgem;

FileQueue::FileQueue(const char* pszFileName,unsigned long ulItemMaxSize,
                     unsigned long ulItemsMaxCount) throw (CGEMErr)
    : m_sFileName(pszFileName)
    , m_ulItemMaxSize(ulItemMaxSize)
    , m_ulItemsMaxCount(ulItemsMaxCount + 1)
    , m_ulItemsActualCount(0)
    , m_ulTailPos(0)
    , m_ulHeadPos(0)
    , m_bFull(false)
{
    memset(&m_hdr, 0, sizeof(m_hdr));

    if(File::isExist(pszFileName))
    {
        //file exists, we are going to read its header and initialize
        //internal structures
        initFromFile(pszFileName, m_ulItemMaxSize, m_ulItemsMaxCount);
    }
    else
    {
        //file doesn't exist, we will create a new one
        createFile(pszFileName, m_ulItemMaxSize, m_ulItemsMaxCount);
    }
}

FileQueue::~FileQueue()
{

}

void FileQueue::push(const void* pvData, unsigned long ulActualSize)
throw (CGEMErr)
{
    if (!pvData || (ulActualSize > m_ulItemMaxSize))
    {
        CGEMErr("Error: trying to push wrong data to the file queue");
    }

    //Step1: Get the tail
    long lOffset = getTailOffset();    

    //Step2: Write data to the file in the tail position
    writeTo(lOffset, pvData, ulActualSize);

    //Step3: Update the head and tail
    ++m_ulTailPos;

    if (m_ulTailPos == m_ulItemsMaxCount)
    {
        //ensure 'ring' property of buffer
        m_ulTailPos = 0;
    }

    if(m_bFull)
    {
        //ensure 'ring' property of buffer
        m_ulHeadPos = (m_ulHeadPos + 1) % m_ulItemsMaxCount;
    }
    else
    {
        ++m_ulItemsActualCount;
        //vector with n elements contains a queue with n-1 element
        //(one empty for the tail)
        if (m_ulItemsActualCount == m_ulItemsMaxCount - 1)
        {
            m_bFull = true; 
        }
    }
     
    updateHeader();
}   

void FileQueue::pop()
throw (CGEMErr)
{
    if(m_ulTailPos == m_ulHeadPos || m_ulItemsActualCount == 0)
    {
        CGEMErr("Error: file queue contains no data to pop");
    }

    //because we remove the current head, the new 
    //head will be the next element
    ++m_ulHeadPos;

    //and actual element count is decreased also
    --m_ulItemsActualCount;

    if (m_bFull)
    {
        //even if one element is removed from the queue
        //it becomes to filled partially
        m_bFull = false;
    }
    if (m_ulHeadPos == m_ulItemsMaxCount)
    {
        //ensure 'ring' property of buffer
        m_ulHeadPos = 0;
    }

    updateHeader();
}


void FileQueue::topData(void* pvData, unsigned long& ulActualSize)
throw (CGEMErr)
{
    if (!pvData || (ulActualSize > m_ulItemMaxSize))
    {
        CGEMErr("Error: trying to get wrong data from the file queue");
    }

    if(m_ulTailPos == m_ulHeadPos || m_ulItemsActualCount == 0)
    {
        CGEMErr("Error: file queue contains no data to get");
    }

    //Read data from the file's head position
    readDataFrom(getHeadOffset(), pvData, ulActualSize);
}


void FileQueue::topInfo(ItemHeader& itemHdr)
throw (CGEMErr)
{
    if(m_ulTailPos == m_ulHeadPos || m_ulItemsActualCount == 0)
    {
        CGEMErr("Error: file queue contains no data to get");
    }

    //Read data from the file's head position
    readHeaderFrom(getHeadOffset(), itemHdr);
}

bool FileQueue::isEmpty()const 
{
    return m_ulItemsActualCount ? false : true;
}

void FileQueue::removeAll()
throw (CGEMErr)
{
    createFile(m_sFileName.c_str(), m_ulItemMaxSize, m_ulItemsMaxCount);
}

void FileQueue::createFile(const char* pszFileName, 
                           unsigned long ulItemMaxSize, 
                           unsigned long ulItemsMaxCount)
throw (CGEMErr)
{
    File file(pszFileName, "w+b");
 
    //creating file header
    strcpy(m_hdr.szSignature, DESC_FQ_SIGN);
    m_hdr.ulMagic = DESC_FQ_MAGIC;
    m_hdr.ulLastHeadPos = 0;
    m_hdr.ulLastTailPos = 0;
    m_hdr.ulLastItemMaxSize = ulItemMaxSize;
    m_hdr.ulLastItemsMaxCount = ulItemsMaxCount;
    m_hdr.ulLastItemsActualCount = 0;

    file.write(&m_hdr, sizeof(m_hdr), 1);
    file.seekTo(sizeof(m_hdr), SEEK_SET);

    //Data item header
    ItemHeader itemHdr;
    memset(&itemHdr, 0, sizeof(itemHdr));

    //Actual data item
    char* itemBuf = new char[ulItemMaxSize];
    memset(itemBuf, 0, ulItemMaxSize);

    unsigned long ulCount = 0;
    while (ulCount < ulItemsMaxCount)
    {
        //allocating the space in the file for data items    
        file.write(&itemHdr, sizeof(itemHdr), 1);
        file.write(itemBuf, ulItemMaxSize, 1);
        ++ulCount;
    }

    delete[] itemBuf;
}

void FileQueue::initFromFile(const char* pszFileName, 
                             unsigned long ulItemMaxSize, 
                             unsigned long ulItemsMaxCount)
throw (CGEMErr)
{
    File file(pszFileName, "rb");

    //temporary header struct
    Header hdr;
    memset(&hdr, 0, sizeof(hdr));
    
    file.read(&hdr, sizeof(hdr), 1);
    
    if(strcmp(hdr.szSignature, DESC_FQ_SIGN) == 0 &&
        hdr.ulMagic == DESC_FQ_MAGIC)
    {
        if (hdr.ulLastItemMaxSize == ulItemMaxSize &&
            hdr.ulLastItemsMaxCount == ulItemsMaxCount)
        {
            m_hdr = hdr;
            m_ulItemMaxSize = m_hdr.ulLastItemMaxSize;
            m_ulItemsMaxCount = m_hdr.ulLastItemsMaxCount;
            m_ulItemsActualCount = m_hdr.ulLastItemsActualCount;
            m_ulHeadPos = m_hdr.ulLastHeadPos;
            m_ulTailPos = m_hdr.ulLastTailPos;
            m_bFull = m_hdr.bFull;
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: %s file contains wrong data!",
                pszFileName);
            throw CGEMErr(sErrDesc);
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: %s file type is wrong!",
            pszFileName);
        throw CGEMErr(sErrDesc);
    }
}

void FileQueue::updateHeader()
throw (CGEMErr)
{
    File file(m_sFileName.c_str(), "r+b");
    
    //store current position in file 
    long lPos = file.getCurPos();

    //seek to begin of file
    file.seekTo(0, SEEK_SET);
        
    //update header
    m_hdr.ulLastItemMaxSize = m_ulItemMaxSize;
    m_hdr.ulLastItemsMaxCount = m_ulItemsMaxCount;
    m_hdr.ulLastItemsActualCount = m_ulItemsActualCount;
    m_hdr.ulLastHeadPos = m_ulHeadPos;
    m_hdr.ulLastTailPos = m_ulTailPos;
    m_hdr.bFull = m_bFull;

    file.write(&m_hdr, sizeof(m_hdr), 1);
            
    //restore current position in file
    file.seekTo(lPos, SEEK_SET);
}

void FileQueue::writeTo(long lPos, const void* pvData, 
                        unsigned long ulActualSize) 
throw (CGEMErr)
{
    File file(m_sFileName.c_str(), "r+b");
    file.seekTo(lPos, SEEK_SET);

    //creating the header for data item to be written
    ItemHeader itemHdr;
    memset(&itemHdr, 0, sizeof(itemHdr));
    
    strcpy(itemHdr.szDateTime,getTimeStamp());
    itemHdr.ulDataActualSize = ulActualSize;

    //writing header
    file.write(&itemHdr, sizeof(itemHdr), 1);
    //writing data
    file.write(pvData, ulActualSize, 1);
}

void FileQueue::readDataFrom(long lPos, void* pvItemData, 
                             unsigned long ulActualSize)
throw (CGEMErr)
{
    File file(m_sFileName.c_str(), "r+b");
    file.seekTo(lPos, SEEK_SET);

    //reading header
    ItemHeader itemHdr;
    memset(&itemHdr, 0, sizeof(itemHdr));
    
    file.read(&itemHdr, sizeof(itemHdr), 1);
    
    //reading data
    file.read(pvItemData, ulActualSize, 1);
}


void FileQueue::readHeaderFrom(long lPos, ItemHeader& itemHdr)
throw (CGEMErr)
{
    File file(m_sFileName.c_str(), "r+b");
    file.seekTo(lPos, SEEK_SET);
    
    //reading header
    file.read(&itemHdr, sizeof(itemHdr), 1);
}

long FileQueue::getHeadOffset()
{
    return sizeof(Header) + m_ulHeadPos * (sizeof(ItemHeader) + 
        m_ulItemMaxSize);
}

long FileQueue::getTailOffset()
{
    return sizeof(Header)  + m_ulTailPos * (sizeof(ItemHeader) + 
        m_ulItemMaxSize); 
}

const char* FileQueue::getTimeStamp()
{
    static char szTimeStamp[MAX_TIMESTAMP_STR + 1];

    time_t ltime;
    time(&ltime);
    struct tm* today = localtime(&ltime);
    strftime(szTimeStamp, MAX_TIMESTAMP_STR,  "%Y%m%d%H%M%S", today);

    return szTimeStamp;
}

void FileQueue::getUserData(void* pvData, unsigned long ulMaxSize)
throw (CGEMErr)
{
    if (!pvData || (ulMaxSize > DESC_FQ_USERDATA_LEN))
    {
        CGEMErr("Error: trying to get wrong user data from the file queue");
    }
    
    File file(m_sFileName.c_str(), "r+b");

    //temporary header struct
    Header hdr;
    memset(&hdr, 0, sizeof(hdr));
    
    file.read(&hdr, sizeof(hdr), 1);
    memcpy(pvData, hdr.szUserHeader, ulMaxSize);
}

void FileQueue::setUserData(const void* pvData, unsigned long ulMaxSize)
throw (CGEMErr)
{
    File file(m_sFileName.c_str(), "r+b");
    
    //seek to begin of file
    file.seekTo(0, SEEK_SET);
            
    //update header
    m_hdr.ulLastItemMaxSize = m_ulItemMaxSize;
    m_hdr.ulLastItemsMaxCount = m_ulItemsMaxCount;
    m_hdr.ulLastItemsActualCount = m_ulItemsActualCount;
    m_hdr.ulLastHeadPos = m_ulHeadPos;
    m_hdr.ulLastTailPos = m_ulTailPos;
    m_hdr.bFull = m_bFull;

    memcpy(m_hdr.szUserHeader, pvData, ulMaxSize);
    
    //write the header to the file
    file.write(&m_hdr, sizeof(m_hdr), 1);
}

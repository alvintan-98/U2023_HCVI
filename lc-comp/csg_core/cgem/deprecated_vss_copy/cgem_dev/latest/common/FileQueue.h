#ifndef FileQueue_h_included
#define FileQueue_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       FileQueue.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TypeDef.h"

#define MAX_DATE_TIME_LEN   16
#define MAX_FQ_SIGN         7

enum eFQErr
{
    FQ_OK,
    FQ_WRONG_INIT_PARAM,
    FQ_WRONG_FILE,
    FQ_WRONG_SIZING,
    FQ_IO_ERR,
    FQ_READ_ERR,
    FQ_WRITE_ERR,
    FQ_BUFF_ALLOC_ERR,
    FQ_WRONG_DATAITEM,
    FQ_NO_DATAITEM,
    FQ_NOT_INITIALIZED,
    FQ_UNKNOWN_ERR
};

#define DESC_FQ_SIGN            "FQUE1.0"
#define DESC_FQ_MAGIC           0x0010F7A7

#define DESC_FQ_USERDATA_LEN    1024 * 10 

/**
* <p>Implements a ring queue of FIFO type for the 
* fixed size data items stored in the file.</p>
*
* <p>When the queue becomes full, adding a new element 
* to the queue cause the removing of the oldest element.</p>
*
* <p>File queue stores its previous state in the file</p>
*/
class FileQueue  
{
public:

    struct ItemHeader
    {
        char   szDateTime[MAX_DATE_TIME_LEN + 1];
        uint32 uiDataActualSize;
    };
    
    /**
    * Constructor.
    */
	FileQueue();
    
    /**
    * Destructor.
    */
	virtual ~FileQueue();
    
    /**
    * Initializes file queue. If the queue file already exists, items that
    * should be added will be inserted to the queue file in appropriate
    * positions, otherwise a new file is created. This function should be
    * called before any queue access function, otherwise FQ_NOT_INITIALIZED
    * will be retrurned by a queue access function.
    *
    * @param    pszFileName zero terminated string represents
    *           the name of file queue.
    *
    * @param    uiItemMaxSize the maximal size in bytes of a single item, stored
    *           in the queue.
    *
    * @param    uiItemsMaxCount the maximal number of items, stored 
    *           in the file queue.
    *
    * @return   eFQErr code represents the status of file queue 
    *           initialization.
    */
    eFQErr init(const char* pszFileName, uint32 uiItemMaxSize, 
        uint32 uiItemsMaxCount);

    /**
    * Pushes the item, represented as a buffer in the memory of given size
    * to the file queue.
    *
    * @param    pvData pointer to the buffer contains the data that should 
    *           be stored in the queue.
    *
    * @param    uiActualSize number of bytes that should be read from the
    *           buffer, pointed by pvData.
    *
    * @return   eFQErr code represents the status of operation.
    */
    eFQErr push(const void* pvData, uint32 uiActualSize);

    /**
    * Removes the top item from file queue.
    *
    * @return   eFQErr code represents the status of operation.
    */
    eFQErr pop();

    /**
    * Gets the top item data from file queue.
    *
    * @param    pvData pointer to the buffer that will 
    *           contain the data item, stored in the queue.
    *
    * @param    uiActualSize size of buffer, stored in the queue
    *
    * @return   eFQErr code represents the status of operation.
    */
    eFQErr topData(void* pvData, uint32& uiActualSize);
    
    /**
    * Gets the top item header from file queue.
    *
    * @param    itemHdr reference to ItemHdr structure contains 
    *           stored in the queue data item header
    *
    * @return   eFQErr code represents the status of operation.
    */
    eFQErr topInfo(ItemHeader& itemHdr);

    /**
    * Gets the name of queue file.
    *
    * @return   zero terminated string represents the name of queue file.
    */
    const char* getFileName() const 
    {
        return m_sFileName.c_str();
    }

    /**
    * Gets the queue data item max size in bytes.
    *
    * @return   an unsigned integer, represents the queue data 
    *           item max size in bytes.
    */
    uint32 getItemMaxSize() const 
    {
        return m_uiItemMaxSize;
    }

    /**
    * Gets the max count of items stored in the queue.
    *
    * @return   an unsigned integer, represents the max count 
    *           of items stored in the queue.
    */
    uint32 getItemsMaxCount() const 
    {
        return m_uiItemsMaxCount;
    }

    /**
    * Gets the actual count of items stored in the queue.
    *
    * @return   an unsigned integer, represents the actual count 
    *           of items stored in the queue.
    */
    uint32 getItemsActualCount() const 
    {
        return m_uiItemsActualCount;
    }

    /**
    * Gets the empty status of the queue
    *
    * @return   true for an empty queue, false otherwise
    */
    bool isEmpty() const;

    /**
    * Remove all elements from the file queue
    *
    * @return   eFQErr code represents the status of operation.
    */
    eFQErr removeAll();

    /**
    * Gets the user defined data stored in the FileQueue
    *
    * @param    pvData pointer to the buffer that contains user
    *           defined data stored in the queue file.
    *   
    * @param    uiMaxSize max size of user data block stored inf the
    *           queue file.
    *
    * @return   eFQErr code represents the status of operation.
    */
    eFQErr getUserData(void* pvData, uint32 uiMaxSize);

    /**
    * Sets the user defined data that should be stored in the FileQueue
    *
    * @param    pvData pointer to the buffer that contains user
    *           defined data stored in the queue file.
    *   
    * @param    uiMaxSize max size of user data block stored inf the
    *           queue file.
    *
    * @return   eFQErr code represents the status of operation.
    */
    eFQErr setUserData(const void* pvData, uint32 uiMaxSize);

    static const char* getErrorDesc(eFQErr err);

    bool isFull() const
    {
        return m_bFull;
    }

protected:

    struct Header
    {
        char   szSignature[MAX_FQ_SIGN + 1];
        uint32 uiMagic;
        uint32 uiLastTailPos;
        uint32 uiLastHeadPos;
        uint32 uiLastItemMaxSize;
        uint32 uiLastItemsMaxCount;
        uint32 uiLastItemsActualCount;
        bool   bFull;
        char   szUserHeader[DESC_FQ_USERDATA_LEN];
    };

private:
    eFQErr  createFile(const char* pszFileName, uint32 uiItemMaxSize, 
        uint32 uiItemsMaxCount);

    eFQErr  initFromFile(FILE* pFile, uint32 uiItemMaxSize, 
        uint32 uiItemsMaxCount);

    eFQErr  writeZeroesTo(long lPos);
    eFQErr  writeTo(long lPos, const void* pvData, uint32 uiActualSize);
    
    eFQErr  readHeaderFrom(long lPos, ItemHeader& itemHdr);
    eFQErr  readDataFrom(long lPos, void* pvItemData, uint32 uiActualSize);

    eFQErr  updateHeader();

    long    getHeadOffset();
    long    getTailOffset();

    const char* getTimeStamp();

    Header  m_hdr;

    std::string m_sFileName;
    uint32  m_uiItemMaxSize;
    uint32  m_uiItemsMaxCount;
    uint32  m_uiItemsActualCount;
    uint32  m_uiTailPos;
    uint32  m_uiHeadPos;
    bool    m_bFull;
    bool    m_bIsInitialized;

    long    m_lCurFilePos;
   
};

#endif // #ifndef FileQueue_h_included

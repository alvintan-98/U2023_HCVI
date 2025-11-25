#ifndef FileQueue_h_included
#define FileQueue_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       FileQueue.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"

namespace cgem
{

#define DESC_FQ_USERDATA_LEN    10240
#define MAX_FQ_SIGN             7

class FileQueue
{
public:

    struct ItemHeader
    {
        char   szDateTime[MAX_TIMESTAMP_STR + 1];
        unsigned long ulDataActualSize;
    };

    /**
    * Constructor. If the queue file already exists, items that
    * should be added will be inserted to the queue file in appropriate
    * positions, otherwise a new file is created. 
    *
    * @param    pszFileName zero terminated string represents
    *           the name of file queue.
    *
    * @param    ulItemMaxSize the maximal size in bytes of a single item, 
    *           stored in the queue.
    *
    * @param    ulItemsMaxCount the maximal number of items, stored 
    *           in the file queue.
    *
    * @throws   CGEMErr exception.
    */
    FileQueue(const char* pszFileName, unsigned long ulItemMaxSize, 
        unsigned long ulItemsMaxCount) throw (CGEMErr);

    virtual ~FileQueue(void);
    
    /**
    * Pushes the item, represented as a buffer in the memory of given size
    * to the file queue.
    *
    * @param    pvData pointer to the buffer contains the data that should 
    *           be stored in the queue.
    *
    * @param    ulActualSize number of bytes that should be read from the
    *           buffer, pointed by pvData.
    *
    * @throws   CGEMErr exception.
    */
    void push(const void* pvData, unsigned long ulActualSize) throw (CGEMErr);

    /**
    * Removes the top item from file queue.
    *
    * @throws   CGEMErr exception.
    */
    void pop() throw (CGEMErr);

    /**
    * Gets the top item data from file queue.
    *
    * @param    pvData pointer to the buffer that will 
    *           contain the data item, stored in the queue.
    *
    * @param    ulActualSize size of buffer, stored in the queue.
    *
    * @throws   CGEMErr exception.
    */
    void topData(void* pvData, unsigned long& ulActualSize) throw (CGEMErr);

    /**
    * Gets the top item header from file queue.
    *
    * @param    itemHdr reference to ItemHdr structure contains 
    *           stored in the queue data item header
    *
    * @throws   CGEMErr exception.
    */
    void topInfo(ItemHeader& itemHdr) throw (CGEMErr);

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
    unsigned long getItemMaxSize() const 
    {
        return m_ulItemMaxSize;
    }

    /**
    * Gets the max count of items stored in the queue.
    *
    * @return   an unsigned integer, represents the max count 
    *           of items stored in the queue.
    */
    unsigned long getItemsMaxCount() const 
    {
        return m_ulItemsMaxCount;
    }

    /**
    * Gets the actual count of items stored in the queue.
    *
    * @return   an unsigned integer, represents the actual count 
    *           of items stored in the queue.
    */
    unsigned long getItemsActualCount() const 
    {
        return m_ulItemsActualCount;
    }

    /**
    * Gets the empty status of the queue.
    *
    * @return   true for an empty queue, false otherwise.
    */
    bool isEmpty() const;

    /**
    * Remove all elements from the file queue.
    *
    * @throws   CGEMErr exception.
    */
    void removeAll() throw (CGEMErr);

    /**
    * Gets the user defined data stored in the FileQueue.
    *
    * @param    pvData pointer to the buffer that contains user
    *           defined data stored in the queue file.
    *   
    * @param    ulMaxSize max size of user data block stored inf the
    *           queue file.
    *
    * @throws   CGEMErr exception.
    */
    void getUserData(void* pvData, unsigned long ulMaxSize) 
        throw (CGEMErr);

    /**
    * Sets the user defined data that should be stored in the FileQueue
    *
    * @param    pvData pointer to the buffer that contains user
    *           defined data stored in the queue file.
    *   
    * @param    ulMaxSize max size of user data block stored inf the
    *           queue file.
    *
    * @throws   CGEMErr exception.
    */
    void setUserData(const void* pvData, unsigned long ulMaxSize) 
        throw (CGEMErr);

    bool isFull() const
    {
        return m_bFull;
    }

protected:

    //#pragma pack(push, 1)
    struct Header
    {
        char   szSignature[MAX_FQ_SIGN + 1];
        unsigned long ulMagic;
        unsigned long ulLastTailPos;
        unsigned long ulLastHeadPos;
        unsigned long ulLastItemMaxSize;
        unsigned long ulLastItemsMaxCount;
        unsigned long ulLastItemsActualCount;
        bool   bFull;
        char   szUserHeader[DESC_FQ_USERDATA_LEN];
    };
    //#pragma pack(pop, 1)

private:

    void createFile(const char* pszFileName, 
        unsigned long ulItemMaxSize, 
        unsigned long ulItemsMaxCount) throw (CGEMErr);

    void initFromFile(const char* pszFileName, 
        unsigned long ulItemMaxSize, 
        unsigned long ulItemsMaxCount) throw (CGEMErr);
    
    void writeTo(long lPos, const void* pvData, 
        unsigned long ulActualSize) throw (CGEMErr);

    void readHeaderFrom(long lPos, 
        ItemHeader& itemHdr) throw (CGEMErr);
    
    void readDataFrom(long lPos, void* pvItemData, 
        unsigned long ulActualSize) throw (CGEMErr);

    void updateHeader() throw (CGEMErr);

    long getHeadOffset();
    
    long getTailOffset();

    const char* getTimeStamp();
    
    Header          m_hdr;
    long            m_lCurFilePos;
    std::string     m_sFileName;
    unsigned long   m_ulItemMaxSize;
    unsigned long   m_ulItemsMaxCount;
    unsigned long   m_ulItemsActualCount;
    unsigned long   m_ulTailPos;
    unsigned long   m_ulHeadPos;
    bool            m_bFull;
};

}; //namespace amcl

#endif // #ifndef FileQueue_h_included

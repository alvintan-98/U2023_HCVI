#ifndef CfgNVM_h_included
#define CfgNVM_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgNVM.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           24/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM configuration non-volatile memory
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           24/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TypeDef.h"
#include "CGEMErr.h"
#include "Threads.h"
#include "secsapi.h"

typedef std::map<VID, CDataItem*,std::less<VID> > MapNVMItems;
typedef std::pair<VID, CDataItem*>                PairNVMItems;
typedef std::list<CDataItem*>                     ListDataItems;

#define MAX_MSG_SIZE 0x00800000

/**
* GEM configuration non-volatile memory.
*/
class CfgNVM  
{
public:
    
    /**
    * Constructor
    */
	CfgNVM();
    
    /**
    * Destructor
    */
	virtual ~CfgNVM();
    
    /**
    * Initializes non-volatile memory.
    *
    * @param    pszFileName zero terminated string represents
    *           the name of file, associated with non-volatile memory.
    * 
    * @throws   CGEMErr exception.
    */
    void init(const char* pszFileName) throw (CGEMErr);

    /**
    * Adds data item to the non-volatile memory.
    *
    * @param    uiID id of item that should be stored in NVM file.
    *
    * @param    diValue reference to CDataItem object that should be stored 
    *           in NVM file.
    * 
    * @throws   CGEMErr exception.
    */
    void addItem(VID uiID, const CDataItem& diValue) throw (CGEMErr);

    /**
    * Removes data item from the non-volatile memory.
    *
    * @param    uiID id of item that should be removed from the NVM file.
    * 
    * @throws   CGEMErr exception.
    */
    void removeItem(VID uiID) throw (CGEMErr);

    /**
    * Removes all data items from the non-volatile memory.
    *
    * @throws   CGEMErr exception.
    */
    void removeAllItems() throw (CGEMErr);

    /**
    * Gets data item from the non-volatile memory.
    *
    * @param    uiID id of item that should be retrieved from the NVM file.
    *
    * @param    diValue reference to CDataItem object that should 
    *           be retrieved from NVM file.
    * 
    * @throws   CGEMErr exception.
    */
    void getItem(VID uiID, CDataItem& diValue) throw (CGEMErr);

    /**
    * Gets the first data item from the non-volatile memory.
    *
    * @param    uiID reference to id of first data item stored in NVM file
    *
    * @param    diValue reference to CDataItem object of 
    *           first data item stored in NVM file
    * 
    * @throws   CGEMErr exception.
    */
    void getFirstItem(VID& uiID, CDataItem& diValue) throw (CGEMErr);
    
    /**
    * Gets the next data item from the non-volatile memory.
    *
    * @param    uiID reference to id of next data item stored in NVM file.
    *
    * @param    diValue reference to CDataItem object of 
    *           next data item stored in NVM file.
    * 
    * @throws   CGEMErr exception.
    */
    void getNextItem(VID& uiID, CDataItem& diValue) throw (CGEMErr);

    /**
    * Gets the count of items, stored in NVM file.
    *
    * @return   an unsigned integer, represents
    *           the count of items, stored in NVM file.
    */
    uint32  getItemsCount();

    /**
    * Checks if an item with given ID exist in NVM file
    *
    * @param    uiID id of item that should be checked in the NVM file.
    *
    * @return   true if item exist, false otherwise
    */
    bool isItemExist(VID uiID);

private:

    void cleanup();
    int  getNVMFileSize();               
    void dumpMapToFile() throw (CGEMErr);           
    void readMapFromFile() throw (CGEMErr);              
    void resetNVMFile() throw (CGEMErr);                 
    void appendItemToFile(VID uiID, 
        const CDataItem* diValue) throw (CGEMErr);

    std::string             m_sFileName;
    MapNVMItems             m_MapNVM;
    MapNVMItems::iterator   m_curIter;
    ListDataItems           m_ListDI;
    Mutex                   m_Prot; 

};

#endif // #ifndef CfgNVM_h_included

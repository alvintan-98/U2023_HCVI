#ifndef CfgItemNVM2_h_included
#define CfgItemNVM2_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemNVM.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM configuration non-volatile memory.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/1/2006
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

class FileCatalog;

class CGEMAPI2_API CfgItemNVM  
{
public:

    /**
    * Constructor. Initializes non-volatile memory.
    *
    * @param    sFileName string represents
    *           the name of file, associated with non-volatile memory.
    * 
    * @throws   CGEMErr exception.
    */
    CfgItemNVM(const std::string& sFileName);

    /**
    * Destructor
    */
    virtual ~CfgItemNVM();
    
    /**
    * Gets the name of file, associated with non-volatile memory.
    *
    * @return   zero terminated string represents
    *           the name of file, associated with non-volatile memory.
    */
    const char* getNVMFileName() const;

    /**
    * Adds data item to the non-volatile memory.
    *
    * @param    ulID id of item that should be stored in NVM file.
    *
    * @param    diValue reference to CDataItem object that should be stored 
    *           in NVM file.
    * 
    * @throws   CGEMErr exception.
    */
    void addItem(unsigned int ulID, const CDataItem& diValue);

    /**
    * Removes data item from the non-volatile memory.
    *
    * @param    ulID id of item that should be removed from the NVM file.
    * 
    * @throws   CGEMErr exception.
    */
    void removeItem(unsigned int ulID);

    /**
    * Removes all data items from the non-volatile memory.
    *
    * @throws   CGEMErr exception.
    */
    void removeAllItems();

    /**
    * Gets data item from the non-volatile memory.
    *
    * @param    ulID id of item that should be retrieved from the NVM file.
    *
    * @param    diValue reference to CDataItem object that should 
    *           be retrieved from NVM file.
    * 
    * @throws   CGEMErr exception.
    */
    void getItem(unsigned int ulID, CDataItem& diValue);

    /**
    * Gets the list of items IDs, stored in NVM file.
    *
    * @param    list of items IDs.
    */
    void getItemsID(std::list<unsigned int>& lstID) const;

    /**
    * Gets the count of items, stored in NVM file.
    *
    * @return   an unsigned int, represents
    *           the count of items, stored in NVM file.
    */
    inline unsigned int  getItemsCount() const
    {
        return m_mapIDStr.size();
    }

    /**
    * Checks if an item with given ID exists in NVM file
    *
    * @param    ulID id of item that should be checked in the NVM file.
    *
    * @return   true if item exists, false otherwise
    */
    inline bool isItemExist(unsigned int ulID)
    {
        return m_mapIDStr.find(ulID) != m_mapIDStr.end();
    }

protected:

    typedef std::map<unsigned int, std::string> MapIDStr;
    typedef std::pair<unsigned int, std::string> PairIDStr;

    //#pragma pack(push, 1)
    
    struct DataItemHeader
    {
        enum {MAX_DI_HEADER_LEN = 7};
        char m_buf[MAX_DI_HEADER_LEN + 1];
        unsigned int m_ulMagic;
        unsigned int m_ulID;
        unsigned int m_ulDataLen;
    };

    //#pragma pack(pop, 1)
    
    CfgItemNVM(const CfgItemNVM& other);
    CfgItemNVM& operator = (const CfgItemNVM& other);

    void checkIntegrity();

    void insertID(unsigned int ulID, std::string& sDIFileName);
   
    void appendItemToFile(const std::string& sFileName, 
        const DataItemHeader& dih, const CDataItem& diValue);

    void getItemFromFile(const std::string& sFileName, 
        DataItemHeader& dih, CDataItem& diValue);

    amcl::mt::Mutex  m_mutProt;
    FileCatalog* m_pFC;
    std::string  m_sPath;
    std::string  m_sFileName;
    MapIDStr     m_mapIDStr;
};

}; //namespace cgem

#endif // #ifndef CfgItemNVM2_h_included

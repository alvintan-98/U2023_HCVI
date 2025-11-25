#ifndef FileCatalog_h_included
#define FileCatalog_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       FileCatalog.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Implements a string catalog file.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/1/2006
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

class CGEMAPI2_API FileCatalog
{
public:

    /**
    * Constructor.
    *
    * @param    sFileName string represents the name of file, 
    *           associated with catalog.
    * 
    * @throws   CGEMErr exception.
    */
    FileCatalog(const std::string& sFileName);
    
    /**
    * Destructor.
    */
    virtual ~FileCatalog();

    /**
    * Gets the name of file, associated with catalog.
    *
    * @return   a string represents the name of file, 
    *           associated with catalog.
    */
    inline const std::string& getFileName() const
    {
        return m_sFileName;
    }

    /**
    * Gets the count of items, stored in catalog file.
    *
    * @return   a size_t, represents the count of items, 
    *           stored in catalog file.
    */
    inline size_t count() const
    {
        return m_mapPos.size();
    }

    /**
    * Checks if a string item exists in catalog file.
    *
    * @param    sItemName string item that should be checked in 
    *           the catalog file.
    *
    * @return   true if item exists, false otherwise.
    */
    inline bool exist(const std::string& sItemName) const
    {
        return (m_mapPos.find(sItemName) != m_mapPos.end());
    }

    /**
    * Adds a string item to the catalog file.
    *
    * @param    sItemName string item that should be stored 
    *           in the catalog file.
    *
    * @throws   CGEMErr exception.
    */
    bool add(const std::string& sItemName);
    
    /**
    * Removes a string item from the catalog file.
    *
    * @param    sItemName string item that should be removed from 
    *           the catalog file.
    *
    * @throws   CGEMErr exception.
    */
    bool remove(const std::string& sItemName);
    
    /**
    * Removes all items from the catalog file.
    *
    * @throws   CGEMErr exception.
    */
    void reset();
    
    /**
    * Removes all previously deleted items from the catalog file.
    *
    * @throws   CGEMErr exception.
    */
    void compact();

    /**
    * Gets the list of all items stored in the catalog file.
    *
    * @param    lstItemNames list of strings representing all items
    *           stored in the catalog file.
    *
    * @throws   CGEMErr exception.
    */
    void getAll(std::list<std::string>& lstItemNames);

protected:

    typedef std::map<std::string, signed int> MapPos;
    typedef std::pair<std::string, signed int> PairPos;

    //#pragma pack(push, 1)
    
    struct CatalogHeader
    {
        enum {MAX_CAT_HEADER_LEN = 7};
        char m_buf[MAX_CAT_HEADER_LEN + 1];
        unsigned int m_ulMagic;
        unsigned int m_ulCount;
    };

    struct CatalogItem
    {
        unsigned char m_ulDeleted;
        unsigned int m_ulSize;
        char m_buf[PATH_MAX + 1];
    };

    //#pragma pack(pop, 1)
    
    FileCatalog(const FileCatalog& other);
    FileCatalog& operator = (const FileCatalog& other);

    void initFromFile();
    void create(File& file);
    signed int append(File& file, const CatalogItem& ci) const;

    amcl::mt::Mutex m_mutProt;
    std::string m_sFileName;
    MapPos      m_mapPos;
};

}; //namespace cgem

#endif // #ifndef FileCatalog_h_included

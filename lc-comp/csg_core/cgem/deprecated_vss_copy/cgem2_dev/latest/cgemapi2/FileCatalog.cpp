//-----------------------------------------------------------------------------
//
//  Workfile:       FileCatalog.cpp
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

#include "FileCatalog.h"

#define DESC_FC_SIGN    "FCAT1.0"
#define DESC_FC_MAGIC   0x7654ABCD

using namespace cgem;
using namespace amcl::mt;


FileCatalog::FileCatalog(const std::string& sFileName) throw (CGEMErr)
    : m_sFileName(sFileName)
{
    if(File::isExist(sFileName.c_str()))
    {
        initFromFile();
    }
    else
    {
        reset();
    }
}

FileCatalog::~FileCatalog()
{
}

bool FileCatalog::add(const std::string& sItemName) 
throw (CGEMErr)
{
    if(sItemName == m_sFileName)
    {
        //it is dangerous to have the file name in the catalog
        //which is equal to the name of catalog file itself, since
        //in general we store the name of file in the catalog to
        //work with this file, so if names are equal, later we may
        //damage the catalog file.
        std::string sErrDesc;
        format(sErrDesc, "Unable to add item %s to file catalog %s:"
            " catalog name and item are equal!", 
            sItemName.c_str(), m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }

    size_t uItemSize = sItemName.size();
    
    //check if ItemName size does not exceeds the m_uiItemMaxSize
    if(uItemSize > PATH_MAX)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to add item %s to file catalog %s:"
            " item size exceeds the %d symbols limit!", 
            sItemName.c_str(), m_sFileName.c_str(), PATH_MAX);

        throw CGEMErr(sErrDesc);
    }

    MutexLock lock(m_mutProt);

    //check if item does not exist in catalog
    MapPos::iterator iter = m_mapPos.find(sItemName);
    if (iter == m_mapPos.end())
    {

        CatalogItem ci = {0};
        ci.m_ulSize = uItemSize;
        strncpy(ci.m_buf, sItemName.c_str(), uItemSize);

        //append the item to the end of file
        File file(m_sFileName.c_str(), "r+b");
        long lPos = append(file, ci);
        m_mapPos.insert(MapPos::value_type(sItemName, lPos));
        
        return true;
    }

    return false;
}

bool FileCatalog::remove(const std::string& sItemName) 
throw (CGEMErr)
{
    bool bRet = false;

    MutexLock lock(m_mutProt);
    
    //check if item already exists in catalog
    MapPos::iterator iter = m_mapPos.find(sItemName);
    if (iter != m_mapPos.end())
    {
        //determine the real position in the file
        long lItemPos = (*iter).second;
        File file(m_sFileName.c_str(), "r+b");
        file.seekTo(lItemPos, SEEK_SET);

        CatalogItem ci = {0};
        file.read(&ci, sizeof(CatalogItem), 1);
        ci.m_ulDeleted = 0xFF;
        file.seekTo(lItemPos, SEEK_SET);
        file.write(&ci, sizeof(CatalogItem), 1);

        m_mapPos.erase(iter);    

        bRet = true;
    }
    
    return bRet;
}

void FileCatalog::reset() 
throw (CGEMErr)
{
    MutexLock lock(m_mutProt);

    File file(m_sFileName.c_str(), "wb");
    create(file);
}

void FileCatalog::compact() 
throw (CGEMErr)
{
    MutexLock lock(m_mutProt);
    
    std::string sTmpFile = m_sFileName + ".tmp";

    {
        //we will append the data to this file
        File fileOut(sTmpFile.c_str(), "w+b");
        create(fileOut);
    
        //we will read the data from this file
        File fileIn(m_sFileName.c_str(), "rb");
    
        CatalogHeader ch;
        memset(&ch, 0, sizeof(CatalogHeader));
        
        fileIn.read(&ch, sizeof(CatalogHeader), 1);

        long lPosIn = 0;
        CatalogItem ci;

        for (unsigned long i = 0; i < ch.m_ulCount; ++i)
        {
            memset(&ci, 0, sizeof(CatalogItem));

            lPosIn = fileIn.getCurPos();
            fileIn.read(&ci, sizeof(CatalogItem), 1);

            if(ci.m_ulDeleted == 0)
            {
                long lPosOut = append(fileOut, ci);
                m_mapPos.insert(MapPos::value_type(ci.m_buf, lPosOut));
            }
        }
    }
    File::remove(m_sFileName.c_str());
    File::rename(sTmpFile.c_str(), m_sFileName.c_str());
}

void FileCatalog::getAll(std::list<std::string>& lstItemNames) 
throw(CGEMErr)
{
    MutexLock lock(m_mutProt);
    MapPos::iterator iter;
    for (iter = m_mapPos.begin(); iter != m_mapPos.end(); ++iter)
    {
        lstItemNames.push_back((*iter).first);
    }
}

void FileCatalog::create(File& file)
throw (CGEMErr)
{
    CatalogHeader ch;
    memset(&ch, 0, sizeof(CatalogHeader));
   
    strncpy(ch.m_buf, DESC_FC_SIGN, CatalogHeader::MAX_CAT_HEADER_LEN); 
    ch.m_ulMagic = DESC_FC_MAGIC;
    ch.m_ulCount = 0;

    file.write(&ch, sizeof(CatalogHeader), 1);
    m_mapPos.clear();
}

void FileCatalog::initFromFile()
throw (CGEMErr)
{
    File file(m_sFileName.c_str(), "rb");

    CatalogHeader ch;
    memset(&ch, 0, sizeof(CatalogHeader));

    file.read(&ch, sizeof(CatalogHeader), 1);

    if(strcmp(ch.m_buf, DESC_FC_SIGN) != 0 ||
       ch.m_ulMagic != DESC_FC_MAGIC)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s wrong catalog file format!",
            m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }

    long lPos = 0;
    CatalogItem ci;

    for (unsigned long i = 0; i < ch.m_ulCount; ++i)
    {
        memset(&ci, 0, sizeof(CatalogItem));

        lPos = file.getCurPos();
        file.read(&ci, sizeof(CatalogItem), 1);

        if(ci.m_ulDeleted == 0)
        {
            /*
            //perform the integrity validation
            try
            {
                
                File tmpFile(ci.m_buf, "rb");
            }
            catch(CGEMErr& GErr)
            {
                std::string sErrDesc;
                format(sErrDesc, "%s integrity error: %s",
                    m_sFileName.c_str(), GErr.what());

                throw CGEMErr(sErrDesc);            
            }
            */

            //if ok, update the positions map
            m_mapPos.insert(MapPos::value_type(ci.m_buf, lPos));
        }
    }
}

long FileCatalog::append(File& file, const CatalogItem& ci) const
throw (CGEMErr)
{
    file.seekTo(0L, SEEK_SET);
    
    CatalogHeader ch;
    memset(&ch, 0, sizeof(CatalogHeader));

    file.read(&ch, sizeof(CatalogHeader), 1);
    
    ++ch.m_ulCount;
    
    file.seekTo(0L, SEEK_SET);
    file.write(&ch, sizeof(CatalogHeader), 1);


    file.seekTo(0L, SEEK_END);
    long ret = file.getCurPos();
    file.write(&ci, sizeof(CatalogItem), 1);
    return ret;
}

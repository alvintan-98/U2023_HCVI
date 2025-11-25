//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemNVM.cpp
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

#include "CfgItemNVM.h"
#include "FileCatalog.h"

#define DESC_DI_SIGN    "DI1.0"
#define DESC_DI_MAGIC   0x168156AA

using namespace cgem;
using namespace amcl::mt;

CfgItemNVM::CfgItemNVM(const std::string& sFileName)
{
// Non thread safe calls.
//    m_sPath = File::getPath(sFileName.c_str());
//    m_sFileName = File::getName(sFileName.c_str());

    size_t dirLoc = sFileName.find_last_of("\\/");
    if (std::string::npos != dirLoc) {
        dirLoc++;
        m_sPath = sFileName.substr(0, dirLoc);
        m_sFileName = sFileName.substr(dirLoc);
    }
    else {
        m_sPath = "./";
        m_sFileName = sFileName;
    }

    
    m_pFC = new FileCatalog(sFileName);

    try
    {
        checkIntegrity();   
    }
    catch(...)
    {
        delete m_pFC;
        m_pFC = NULL;

        throw;
    }
}

CfgItemNVM::~CfgItemNVM()
{
    delete m_pFC;
}

const char* CfgItemNVM::getNVMFileName() const
{
    return m_pFC->getFileName().c_str();
}

void CfgItemNVM::addItem(unsigned int ulID, const CDataItem& diValue)
{
    MutexLock lock(m_mutProt);

    DataItemHeader dih;
    memset(&dih, 0, sizeof(DataItemHeader));
    
    strncpy(dih.m_buf, DESC_DI_SIGN, DataItemHeader::MAX_DI_HEADER_LEN); 
    dih.m_ulMagic = DESC_DI_MAGIC;
    dih.m_ulID = ulID;
    dih.m_ulDataLen = diValue.GetActualLength();


    MapIDStr::iterator iter = m_mapIDStr.find(ulID);
    if(iter == m_mapIDStr.end())
    {
        //create new item and update catalog
        std::string sFileName;

        format(sFileName, "%s%s_item%u.dat", m_sPath.c_str(), 
            m_sFileName.c_str(), ulID);
        
        appendItemToFile(sFileName, dih, diValue);
        insertID(ulID, sFileName);

        m_pFC->add(sFileName);
    }
    else
    {
        //update data item file content
        appendItemToFile((*iter).second, dih, diValue);
    }
}

void CfgItemNVM::removeItem(unsigned int ulID)
{
    MutexLock lock(m_mutProt);

    //Locating the necessary item and remove it from file if exists
    MapIDStr::iterator iter = m_mapIDStr.find(ulID);
    if (iter != m_mapIDStr.end())
    {
        std::string& sFileName = (*iter).second;

        File::remove(sFileName.c_str());

        m_pFC->remove(sFileName.c_str());
        m_mapIDStr.erase(iter);
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to remove item %u from NVM file %s"
            " item does not exist!", ulID, m_pFC->getFileName().c_str());

        throw CGEMErr(sErrDesc);
    }
}

void CfgItemNVM::removeAllItems()
{
    MutexLock lock(m_mutProt);

    std::list<std::string> lstFileNames;
    m_pFC->getAll(lstFileNames);

    std::list<std::string>::iterator iter;
    for(iter = lstFileNames.begin(); iter != lstFileNames.end(); ++iter)
    {
        File::remove((*iter).c_str());
    }

    m_pFC->reset();
    m_mapIDStr.erase(m_mapIDStr.begin(), m_mapIDStr.end());
}

void CfgItemNVM::getItem(unsigned int ulID, CDataItem& diValue)
{
    MutexLock lock(m_mutProt);
    
    //trying to find the item with given id
    MapIDStr::iterator iter = m_mapIDStr.find(ulID);
    if(iter != m_mapIDStr.end())
    {
        DataItemHeader dih;
        getItemFromFile((*iter).second, dih, diValue);
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to get item %u from NVM file %s"
            " item does not exist!", ulID, m_pFC->getFileName().c_str());

        throw CGEMErr(sErrDesc);
    }
}

void CfgItemNVM::appendItemToFile(const std::string& sFileName, 
                                   const DataItemHeader& dih, 
                                   const CDataItem& diValue)
{

    File file(sFileName.c_str(), "wb");
    
    //writing the item id
    file.write(&dih, sizeof(DataItemHeader), 1);
    
    //writing the data item buffer
    file.write(diValue.GetBuffer(), sizeof(SECS_BYTE), dih.m_ulDataLen);
}

void CfgItemNVM::getItemsID(std::list<unsigned int>& lstID) const
{
    MapIDStr::const_iterator iter;
    for (iter = m_mapIDStr.begin(); iter != m_mapIDStr.end(); ++iter)
    {
        lstID.push_back((*iter).first);        
    }
}

void CfgItemNVM::getItemFromFile(const std::string& sFileName,
                                  DataItemHeader& dih,
                                  CDataItem& diValue)
{
    File file(sFileName.c_str(), "rb");

    memset(&dih, 0, sizeof(DataItemHeader));
    file.read(&dih, sizeof(DataItemHeader), 1);

    //the data item field should contain a valid header and
    //data
    if(strcmp(dih.m_buf, DESC_DI_SIGN) != 0 ||
       dih.m_ulMagic != DESC_DI_MAGIC)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s wrong data item file format!",
            sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }

    SECS_B* pBuf = NULL;
    CDataItem* pdiTemp = NULL;

    try
    {
        //reading DataItem buffer
        pBuf = new SECS_B[dih.m_ulDataLen];
        file.read(pBuf, sizeof(SECS_B), dih.m_ulDataLen);

        pdiTemp = new CDataItem(pBuf, dih.m_ulDataLen);
        diValue = *pdiTemp;

        CDataItem::Validate(*pdiTemp);
    }
    catch (...)
    {
        delete[] pBuf;
        delete pdiTemp;
        throw;
    }

    delete[] pBuf;
    delete pdiTemp;
}

void CfgItemNVM::checkIntegrity()
{
    try
    {
        std::list<std::string> lstItemNames;
        m_pFC->getAll(lstItemNames);

        std::list<std::string>::iterator iter;
        for (iter = lstItemNames.begin(); iter != lstItemNames.end(); ++iter)
        {
            CDataItem di;
            DataItemHeader dih;

            getItemFromFile(*iter, dih, di);
            insertID(dih.m_ulID, *iter);
        }
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s integrity error: %s!", 
            m_pFC->getFileName().c_str(),
            GErr.what());

        throw CGEMErr(sErrDesc);
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "%s integrity error: %s!", 
            m_pFC->getFileName().c_str(),
            SErr.ExDescription());

        throw CGEMErr(sErrDesc);
    }
}

void CfgItemNVM::insertID(unsigned int ulID, std::string& sDIFileName)
{
    PairIDStr val(ulID, sDIFileName);
    std::pair<MapIDStr::iterator, bool> p1 = m_mapIDStr.insert(val);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "The data item with ID %u"
            " is already defined in the NVM %s!", 
            ulID, m_pFC->getFileName().c_str());

        throw CGEMErr(sErrDesc);
    }
}

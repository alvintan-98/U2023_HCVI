//-----------------------------------------------------------------------------
//
//  Workfile:       CfgNVM.cpp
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

#include "CfgNVM.h"
#include "strMisc.h"
//#include "Limits.h"

CfgNVM::CfgNVM()
{

}

CfgNVM::~CfgNVM()
{
    cleanup();
}

void CfgNVM::init(const char* pszFileName)
throw (CGEMErr)
{
    cleanup();
    
    m_sFileName = pszFileName;

    if (getNVMFileSize() > 0)
    {
        //NVM file exist
        readMapFromFile();
    }
    else
    {
        //NVM file does not exist
        resetNVMFile();
    }

    m_curIter = m_MapNVM.begin();
}

void CfgNVM::addItem(VID uiID, const CDataItem& diValue)
throw (CGEMErr)
{
    m_Prot.lock();

    CDataItem* pdiValue = new CDataItem;
    pdiValue->CatDataItem(&diValue);

    //store the pointer for later delete
    m_ListDI.push_back(pdiValue);

    PairNVMItems pairNVM (uiID, pdiValue);
    std::pair<MapNVMItems::iterator, bool> p1 = 
        m_MapNVM.insert(pairNVM);
    
    if (!p1.second)
    {
        //Item already exist in NVM, add the item to map and dump the
        //content of map to the file
        MapNVMItems::iterator iter = p1.first;
        (*iter).second = pdiValue;
       
        dumpMapToFile();
    }
    else
    {
        //just append the new item to the NVM file
        appendItemToFile(uiID, pdiValue);
    }
    m_Prot.unlock();

}

void CfgNVM::removeItem(VID uiID)
throw (CGEMErr)
{
    m_Prot.lock();
    
    //Locating the necessary item and remove it from file if exist
    MapNVMItems::iterator iter = m_MapNVM.find(uiID);
    if (iter != m_MapNVM.end())
    {
        m_MapNVM.erase(iter);
    
        //dump the content of map to the file
        dumpMapToFile();
    }
    else
    {
        std::string sErrDesc;

        format(sErrDesc, "Unable to remove item %u from NVM file %s " \
            "no item exist", uiID, m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }
    
    m_Prot.unlock();
}

void CfgNVM::removeAllItems() 
throw (CGEMErr)
{
    m_Prot.lock();

    m_MapNVM.erase(m_MapNVM.begin(), m_MapNVM.end());
    
    //dump the content of map to the file
    dumpMapToFile();

    m_Prot.unlock();
}

void CfgNVM::getItem(VID uiID, CDataItem& diValue)
throw (CGEMErr)
{
    CDataItem* pDataItem = NULL;

    MapNVMItems::iterator iter;
    
    //trying to find the item with given id
    iter = m_MapNVM.find(uiID);
    if(iter != m_MapNVM.end())
    {
        pDataItem = (*iter).second;
        diValue = *pDataItem;
    }
    else
    {
        std::string sErrDesc;

        format(sErrDesc, "Unable to remove item %u from NVM file %s " \
            "no item exist", uiID, m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }
}

void CfgNVM::getFirstItem(VID& uiID, CDataItem& diValue)
throw (CGEMErr)
{
    CDataItem* pDataItem = NULL;

    if (m_MapNVM.size())
    {
        m_Prot.lock();
        
        //set the m_curIter to first element
        m_curIter = m_MapNVM.begin();
        pDataItem = (*m_curIter).second;

        //return the reference to first element
        diValue = *pDataItem;
        
        uiID = (*m_curIter).first;
    
        ++m_curIter;
    
        m_Prot.unlock();
    }
    else
    {
        std::string sErrDesc;

        format(sErrDesc, "Unable to remove item %u from NVM file %s " \
            "no item exist", uiID, m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }
}

void CfgNVM::getNextItem(VID& uiID, CDataItem& diValue)
throw (CGEMErr)
{
    CDataItem* pDataItem = NULL;

    MapNVMItems::iterator iter;
    
    if (m_MapNVM.size() && m_curIter != m_MapNVM.end())
    {
        pDataItem = (*m_curIter).second;
        
        //return the reference to current element
        diValue = *pDataItem;
        uiID = (*m_curIter).first;
        
        //set the m_curIter to next element
        m_Prot.lock();
        ++m_curIter;
        m_Prot.unlock();
    }
    else
    {
        std::string sErrDesc;

        format(sErrDesc, "Unable to remove item %u from NVM file %s " \
            "no item exist", uiID, m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }
}

uint32 CfgNVM::getItemsCount()
{
    return m_MapNVM.size();
}

bool CfgNVM::isItemExist(VID uiID)
{
    bool bIsItemExist = false;

    MapNVMItems::iterator iter;
    
    iter = m_MapNVM.find(uiID);
    if(iter != m_MapNVM.end())
    {
        bIsItemExist = true;
    }

    return bIsItemExist;
}

int CfgNVM::getNVMFileSize()
{
    int iRet = -1;      
    FILE* pFile = NULL; 

    if((pFile = fopen(m_sFileName.c_str(), "rb")) != NULL)
    {
        int iSeekRes = 0;
        
        iSeekRes = fseek(pFile, 0L, SEEK_SET);
        if (iSeekRes == 0)
        {
            iSeekRes = fseek(pFile, 0L, SEEK_END);
            if(iSeekRes == 0)
            {
                long lSize = ftell(pFile);
                if (lSize)
                {
                    iRet = lSize;
                }
            }
        }
        fclose(pFile);
    }
    return iRet;
}

void CfgNVM::dumpMapToFile()
throw (CGEMErr)
{
    //Reset the NVM file
    resetNVMFile();
    
    MapNVMItems::iterator iter;
    for (iter = m_MapNVM.begin(); iter != m_MapNVM.end(); ++iter)
    {
        VID uiID = (*iter).first;
        const CDataItem* pdiValue = (*iter).second;
        
        //Append current item to NVM file
        appendItemToFile(uiID, pdiValue);
    }
}

void CfgNVM::readMapFromFile()
throw (CGEMErr)
{
    std::string sErrDesc;

    int iLength = getNVMFileSize();

    if (iLength < 0)
    {
        //we are unable to get the size of NVM file
        format(sErrDesc, "Unable to get NVM file %s size", 
            m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }

    FILE* pFile = NULL; 
    
    if((pFile = fopen(m_sFileName.c_str(), "rb")) == NULL)
    {
        format(sErrDesc, "Unable to open NVM file %s for reading", 
            m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }

    while (ftell(pFile) < iLength)
    {
        //reading data from NVM file
        VID uiID = 0;
        uint32 uiBufferLen = 0;
        SECS_B* pBuf = NULL;

        //reading Item ID
        int iCount = fread(&uiID, sizeof(uiID), 1, pFile);
        if (!iCount)
        {
            format(sErrDesc, "Unable to read from NVM file %s", 
                m_sFileName.c_str());

            throw CGEMErr(sErrDesc);
        }
        
        //reading DataItem buffer length
        iCount = fread(&uiBufferLen, sizeof(SECS_LENGTH), 1, pFile);
        if (!iCount)
        {
            format(sErrDesc, "Unable to read from NVM file %s", 
                m_sFileName.c_str());

            throw CGEMErr(sErrDesc);
        }
                        
        if (uiBufferLen > 0 && uiBufferLen <= MAX_MSG_SIZE)
        {
            //reading DataItem buffer
            pBuf = new SECS_B[uiBufferLen];
            if(!pBuf)
            {
                format(sErrDesc, "Unable to allocate memory for NVM file %s " \
                    "data item", m_sFileName.c_str());

                throw CGEMErr(sErrDesc);
            }
            iCount = fread(pBuf, sizeof(SECS_B), uiBufferLen, pFile);
            if(!iCount)
            {   
                delete[] pBuf;
                
                format(sErrDesc, "Unable to read from NVM file %s",
                    m_sFileName.c_str());
                throw CGEMErr(sErrDesc);
            }
            
            CDataItem* pdiValue = NULL;
            CDataItem* pdiTemp = NULL;
            try
            {
                CDataItem* pdiTemp = new CDataItem;
                pdiTemp->AttachBuffer(pBuf, uiBufferLen);

                pdiValue = new CDataItem;
                pdiValue->CatDataItem(pdiTemp);

                //store the pointer for later delete
                m_ListDI.push_back(pdiValue);

                delete pdiTemp;
            }
            catch (...)
            {
                if (pdiValue)
                {
                    delete pdiValue;
                }

                if (pdiTemp)
                {
                    delete pdiTemp;
                }

                delete[] pBuf;
                
                format(sErrDesc, "Unable to allocate memory for NVM file %s " \
                    "data item", m_sFileName.c_str());

                throw CGEMErr(sErrDesc);
            }

            delete[] pBuf;
            delete pdiTemp;
            
            m_MapNVM.insert(MapNVMItems::value_type(uiID, pdiValue));
        }
        else
        {
            format(sErrDesc, "Unable to allocate memory for NVM file %s " \
                "data item, buffer length is too big", m_sFileName.c_str());

            throw CGEMErr(sErrDesc);
        }
    }
    
    fclose(pFile);
}

void CfgNVM::appendItemToFile(VID uiID, const CDataItem* pdiValue)
throw (CGEMErr)
{
    std::string sErrDesc;
    FILE* pFile = NULL; 
    if((pFile = fopen(m_sFileName.c_str(), "ab")) != NULL)
    {
        //writing the item id
        int iCount = fwrite(&uiID, sizeof(uiID), 1, pFile);
        
        if(iCount)
        {
            //writing the data item buffer length
            uint32 uiBufferLen = pdiValue->GetActualLength();
            iCount = fwrite(&uiBufferLen, sizeof(uiBufferLen), 1, pFile);

            if(iCount)
            {
                //writing the data item buffer
                iCount = fwrite(pdiValue->GetBuffer(), 
                    sizeof(SECS_BYTE), uiBufferLen, pFile);

                if(iCount)
                {
                    fflush(pFile);
                }
            }
            else
            {
                format(sErrDesc, "Unable to write to NVM file %s",
                    m_sFileName.c_str());
                throw CGEMErr(sErrDesc);
            }
        }
        else
        {
            format(sErrDesc, "Unable to write to NVM file %s",
                    m_sFileName.c_str());
            throw CGEMErr(sErrDesc);
        }
        fclose(pFile);
    }
    else
    {
        format(sErrDesc, "Unable to open NVM file %s for data appending", 
            m_sFileName.c_str());

        throw CGEMErr(sErrDesc);
    }
}


void CfgNVM::resetNVMFile()
throw (CGEMErr)
{
    std::string sErrDesc;

    FILE* pFile = NULL; 
    if((pFile = fopen(m_sFileName.c_str(), "wb")) != NULL)
    {
        fflush(pFile);
        fclose(pFile);
    }
    else
    {
        format(sErrDesc, "Unable to overwrite NVM file %s",
            m_sFileName.c_str());
        throw CGEMErr(sErrDesc);
    }
}

void CfgNVM::cleanup()
{
    ListDataItems::iterator iter;
    for(iter = m_ListDI.begin(); iter != m_ListDI.end(); ++iter)
    {
        CDataItem* pDI = (*iter);
        delete pDI;
    }
}


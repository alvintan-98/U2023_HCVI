//-----------------------------------------------------------------------------
//
//  Workfile:       SECSHelper.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Helpers functions for SECS2 message encoding/decoding.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "CGEMErr.h"
#include "SECSHelper.h"

using namespace cgem;

void readSEMI_A(const CDataItem& di, std::string& sValue)
{
    if (di.GetNextDataType() == SEMI_A) 
    {
        SECS_COUNT nCount = di.GetNextDataCount();
        
        char* pszData = new char[nCount + 1];
        nCount = di.GetNextValue(SEMI_A, pszData);
        pszData[nCount] = '\0';

        sValue = pszData;
        
        delete[] pszData;
    }
    else
    {
        throw SECSError::invalid_message_error();
    }
}

void readSEMI_A(const CDataItem& di, char* pszBuf, int iBufSize)
{
    if (di.GetNextDataType() == SEMI_A) 
    {
        SECS_COUNT nCount = di.GetNextDataCount();
        if(nCount < iBufSize)
        {
            nCount = di.GetNextValue(SEMI_A, pszBuf);
            pszBuf[nCount] = '\0';
        }
        else
        {
            throw SECSError::SECS_size_error();
        }
    }
    else
    {
        throw SECSError::invalid_message_error();
    }
}

const SECS_U4* readDATAID(const CDataItem& di)
{
    //reading DATAID(format 20, 3(), 5())
    eSEMISecsType type = di.GetNextDataType();
    if (type == SEMI_A) 
    {
        //SEMI_A
        SECS_COUNT nCount = di.GetNextDataCount();
        char* pszDATAID = new char[nCount+1];

        nCount = di.GetNextValue(type, pszDATAID);
        pszDATAID[nCount] = '\0';

        delete[] pszDATAID;
    }
    else
    {
        if(CDataItem::IsDataTypeInGroup(type, SEMI_GI))
        {
            SECS_I8 iDATAID = 0;
            di.GetNextValue(type, &iDATAID);
        }
        else if(CDataItem::IsDataTypeInGroup(type, SEMI_GU))
        {
            SECS_U8 uiDATAID = 0;
            di.GetNextValue(type, &uiDATAID);

            static SECS_U4 u4DataId = 0;
            u4DataId = (SECS_U4)uiDATAID;
            return &u4DataId;
        }
        else
        {
            throw SECSError::illegal_data_item_error();
        }
    }

    return NULL; // DataID is not of SEMI_GU group type
}


void processCP(const CDataItem& di, std::string& sCPNAME)
{
    if(di.GetNextValue(SEMI_L) != 2)
    {
        throw SECSError::illegal_data_item_error();
    }

    readSEMI_A(di, sCPNAME);
}

void composeRCWrongParam(const std::string& sCPNAME,
                         SECS_B CPACK, CDataItem& diWrongParam)
{
    //compose the erroneous parameter as a list of
    //2 elements : CPNAME and CPACK
    diWrongParam.SetFirstValue(SEMI_L, NULL, 2);
    diWrongParam.SetNextValue(SEMI_A, sCPNAME.c_str(), 
        (SECS_COUNT)sCPNAME.length());
    diWrongParam.SetNextValue(SEMI_B, &CPACK, 1);
}

void fillRCWrongParamsList(const std::list<CDataItem>& lstWrongParams,
    CDataItem& diRespond)
{
    diRespond.SetFirstValue(SEMI_L, NULL, (SECS_COUNT)lstWrongParams.size());

    std::list<CDataItem>::const_iterator iter;
    for(iter = lstWrongParams.begin(); 
        iter != lstWrongParams.end(); 
        ++iter)
    {
        const CDataItem& diWrongParam = *iter;
        diRespond.SetNextDataItem(diWrongParam);
    }
}

void addToRCWrongParamsList(const std::string& sCPNAME,
    SECS_B CPACK, std::list<CDataItem>& lstWrongParams)
{
    CDataItem diWrongParam;
    composeRCWrongParam(sCPNAME, CPACK, diWrongParam);
    lstWrongParams.push_back(diWrongParam);
}

void composeRCWrongParams(const CDataItem& diCommand, 
    CDataItem& diRespond, SECS_COUNT nParamsCount)
{
    std::list<CDataItem> lstWrongParams;

    for (int i = 0; i < nParamsCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);
        addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);

        //skip the value
        diCommand.skipDataItem();
    }

    fillRCWrongParamsList(lstWrongParams, diRespond);
}

bool isSupportedIDType(eSEMISecsType type)
{
    if (type != SEMI_U8 && type != SEMI_I8 && 
        (CDataItem::IsDataTypeInGroup(type, SEMI_GI) ||
        CDataItem::IsDataTypeInGroup(type, SEMI_GU)))
    {
        //we support only I and U ID's for variables
        //(excluding I8 and U8)
        return true;
    }
    return false;
}

//-----------------------------------------------------------------------------
//
//  Workfile:       VarHelper.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           21/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM variables related data types, definitions and
//                  helper functions
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           21/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------
#include "VarHelper.h"


eGemVarType VarHelper::getVarTypeByName(const std::string& sVarType)
{
    if (sVarType == "EC")
    {
        return cgEC;
    }
    else if (sVarType == "SV")
    {
        return cgSV;
    }
    else if (sVarType == "DV")
    {
        return cgDV;
    }
    else
    {
        return cgUNKNOWN_VAR;
    }
}

const char* VarHelper::getVarTypeDesc(eGemVarType VarType)
{
    if (VarType == cgEC)
    {
        return "EC";
    }
    else if (VarType == cgSV)
    {
        return "SV";
    }
    else if (VarType == cgDV)
    {
        return "DV";
    }
    else
    {
        return "Unknown Var Type";
    }
}

eSEMISecsType VarHelper::getDataTypeByName(const std::string& sDataType)
{
    if (sDataType == "L")
    {
        return SEMI_L;
    }
    else if (sDataType == "A")
    {
        return SEMI_A;
    }
    else if (sDataType == "B")
    {
        return SEMI_B;
    }
    else if (sDataType == "J")
    {
        return SEMI_J;
    }
    else if (sDataType == "I1")
    {
        return SEMI_I1;
    }
    else if (sDataType == "I2")
    {
        return SEMI_I2;
    }
    else if (sDataType == "I4")
    {
        return SEMI_I4;
    }
    else if (sDataType == "I8")
    {
        return SEMI_I8;
    }
    else if (sDataType == "U1")
    {
        return SEMI_U1;
    }
    else if (sDataType == "U2")
    {
        return SEMI_U2;
    }
    else if (sDataType == "U4")
    {
        return SEMI_U4;
    }
    else if (sDataType == "U8")
    {
        return SEMI_U8;
    }
    else if (sDataType == "F4")
    {
        return SEMI_F4;
    }
    else if (sDataType == "F8")
    {
        return SEMI_F8;
    }
    else if (sDataType == "BOOLEAN")
    {
        return SEMI_BOOL;
    }
    else
    {
        return SEMI_UNKNOWN;
    }
}

const char* VarHelper::getDataTypeDesc(eSEMISecsType DataType)
{
    if (DataType == SEMI_L)
    {
        return "L";
    }
    else if (DataType == SEMI_A)
    {
        return "A";
    }
    else if (DataType == SEMI_B)
    {
        return "B";
    }
    else if (DataType == SEMI_J)
    {
        return "J";
    }
    else if (DataType == SEMI_I1)
    {
        return "I1";
    }
    else if (DataType == SEMI_I2)
    {
        return "I2";
    }
    else if (DataType == SEMI_I4)
    {
        return "I4";
    }
    else if (DataType == SEMI_I8)
    {
        return "I8";
    }
    else if (DataType == SEMI_U1)
    {
        return "U1";
    }
    else if (DataType == SEMI_U2)
    {
        return "U2";
    }
    else if (DataType == SEMI_U4)
    {
        return "U4";
    }
    else if (DataType == SEMI_U8)
    {
        return "U8";
    }
    else if (DataType == SEMI_F4)
    {
        return "F4";
    }
    else if (DataType == SEMI_F8)
    {
        return "F8";
    }
    else if (DataType == SEMI_BOOL)
    {
        return "BOOLEAN";
    }
    else
    {
        return "Unknown Data Type";
    }
}

eVarBuilt VarHelper::getBuiltTypeByName(const std::string& sBuiltType)
{
    if (sBuiltType == "built-in")
    {
        return cgBUILTIN;
    }
    else if (sBuiltType == "user-def")
    {
        return cgUSERDEF;
    }
    else 
    {
        return cgUNKNOWN_BUILT; 
    }
}

const char* VarHelper::getBuiltTypeDesc(eVarBuilt BuiltType)
{
    if (BuiltType == cgBUILTIN)
    {
        return "built-in";
    }
    else if (BuiltType == cgUSERDEF)
    {
        return "user-def";
    }
    else
    {
        return "Unknown Built Type";
    }
}

eVarAccess VarHelper::getAccessTypeByName(const std::string& sAccessType)
{
    if (sAccessType == "public")
    {
        return cgPUBLIC;
    }
    else if (sAccessType == "private")
    {
        return cgPRIVATE;
    }
    else 
    {
        return cgUNKNOWN_ACCESS;
    }
}

const char* VarHelper::getAccessTypeDesc(eVarAccess AccessType)
{
    if (AccessType == cgPUBLIC)
    {
        return "public";
    }
    else if (AccessType == cgPRIVATE)
    {
        return "private";
    }
    else
    {
        return "Unknown Access Type";
    }
}

SECS_B VarHelper::strToSECS_B(const char* pszValue)
{
    return (SECS_B) atoi(pszValue);
}

SECS_I1 VarHelper::strToSECS_I1(const char* pszValue)
{
    return (SECS_I1) atoi(pszValue);
}

SECS_I2 VarHelper::strToSECS_I2(const char* pszValue)
{
    return (SECS_I2) atoi(pszValue);
}

SECS_I4 VarHelper::strToSECS_I4(const char* pszValue)
{
    return (SECS_I4) atoi(pszValue);
}

SECS_I8 VarHelper::strToSECS_I8(const char* pszValue)
{
#ifdef WIN32
    return (SECS_I8) _atoi64(pszValue);
#else
    return (SECS_I8) atoll(pszValue);
#endif
}

SECS_U1 VarHelper::strToSECS_U1(const char* pszValue)
{
    return (SECS_U1) atoi(pszValue);
}

SECS_U2 VarHelper::strToSECS_U2(const char* pszValue)
{
    return (SECS_U2) atoi(pszValue);
}

SECS_U4 VarHelper::strToSECS_U4(const char* pszValue)
{
    return (SECS_U4) atoi(pszValue);
}

SECS_U8 VarHelper::strToSECS_U8(const char* pszValue)
{
#ifdef WIN32
    return (SECS_I8) _atoi64(pszValue);
#else
    return (SECS_I8) atoll(pszValue);
#endif
}

SECS_F4 VarHelper::strToSECS_F4(const char* pszValue)
{
    return (SECS_F4) atof(pszValue);
}

SECS_F8 VarHelper::strToSECS_F8(const char* pszValue)
{
    return (SECS_F8) strtod(pszValue, NULL);
}

SECS_BOOL VarHelper::strToSECS_BOOL(const char* pszValue)
{
    return (atoi(pszValue) != 0);
}

SECS_COUNT VarHelper::strToSECSDataItem(const std::string& sValue, 
                                        eSEMISecsType type, 
                                        CDataItem& di)
throw (CGEMErr)
{
    
    SECS_COUNT nCount = 0;
    
    //Parsing the input string to determine the count of elements
    //It is assumed, that the input string contains the elements of same type
    char* pszStr = NULL;
    char  sep[] = " ";
    char* token = NULL; 
    char* first = NULL; 

    if (sValue.size())
    {
        pszStr = new char[sValue.size() * 2];
        if (pszStr)
        {
            strcpy(pszStr, sValue.c_str());

            token = strtok((char*)pszStr, sep);
            first = token;
            while( token != NULL )
            {
                token = strtok(NULL, sep);
                nCount++;
            }
        }
    }

    try
    {
        // depending of SEMI type, we construct an array and convert the 
        // string values to appropriate data type then fill the array 
        // with these values
    
        // Note: the input string is already processed by strtok() function, 
        // so the actual values are delimited by two NULL symbols. 
        // In order to read the next string value and convert to appropriate 
        // data type the "token += strlen(token) + 1" expression is used
        switch(type) 
        {
            case SEMI_L:
            {
                di.SetValue(SEMI_L, NULL, 0);
            }
            break;

            case SEMI_B:
            {
                SECS_B* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_B[nCount];
                    token = first;
                    pArr[0] = strToSECS_B(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_B(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_BOOL:
            {
                SECS_BOOL* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_BOOL[nCount];
                    token = first;
                    pArr[0] = strToSECS_BOOL(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_BOOL(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_A:
            {
                di.SetValue(SEMI_A,(void*)sValue.c_str(),
                    sValue.size());
            }
            break;

            case SEMI_I8:
            {
                SECS_I8* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_I8[nCount];
                    token = first;
                    pArr[0] = strToSECS_I8(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_I8(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_I1:
            {
                SECS_I1* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_I1[nCount];
                    token = first;
                    pArr[0] = strToSECS_I1(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_I1(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_I2:
            {
                SECS_I2* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_I2[nCount];
                    token = first;
                    pArr[0] = strToSECS_I2(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_I2(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_I4:
            {
                SECS_I8* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_I8[nCount];
                    token = first;
                    pArr[0] = strToSECS_I8(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_I8(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_U8:
            {
                SECS_U8* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_U8[nCount];
                    token = first;
                    pArr[0] = strToSECS_U8(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_U8(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_U1:
            {
                SECS_U1* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_U1[nCount];
                    token = first;
                    pArr[0] = strToSECS_U1(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_U1(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_U2:
            {
                SECS_U2* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_U2[nCount];
                    token = first;
                    pArr[0] = strToSECS_U2(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_U2(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_U4:
            {
                SECS_U4* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_U4[nCount];
                    token = first;
                    pArr[0] = strToSECS_U4(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_U4(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_F4:
            {
                SECS_F4* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_F4[nCount];
                    token = first;
                    pArr[0] = strToSECS_F4(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_F4(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_F8:
            {
                SECS_F8* pArr = NULL;
                if (nCount)
                {
                    pArr = new SECS_F8[nCount];
                    token = first;
                    pArr[0] = strToSECS_F8(token);
                    for(int i = 1; i < nCount; i++)
                    {
                        token += strlen(token) + 1;
                        pArr[i] = strToSECS_F8(token);
                    }
                }
                di.SetValue(type, pArr, nCount);
                if (pArr)
                {
                    delete[] pArr;
                }
            }
            break;

            case SEMI_J:
                break;
            case SEMI_UNKNOWN:
                break;
            default:
                break;

        }
    }
    catch(SECSError::SECS_error& E)
    {
        delete[] pszStr;    
        throw CGEMErr(E.ExDescription());
    }

    
    delete[] pszStr;
    
    return nCount;
}

void VarHelper::strToMinMax(const std::string& sValue, 
                            SECS_COUNT& Min, SECS_COUNT& Max)
{
    Min = 0;
    Max = 0;

    if (!sValue.length())
    {
        //if Count is not defined, use Count = 1
        Min = 1;
        Max = 1;
    }
    else
    {
        const char* pBuf = sValue.c_str();
        char sep[]   = "..";
        char *token;

        token = strtok((char*)pBuf, sep);
        Min = atol(token);
        token = strtok(NULL, sep);
        
        if (token)
        {
            //Max is also defined
            Max = atol(token);
        }
        else
        {
            //max count = min count because Max is not defined
            Max = Min;
        }
    }
}

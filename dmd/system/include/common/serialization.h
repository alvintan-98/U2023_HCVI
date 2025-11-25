#ifndef SERIALIZATION_INCLUDED
#define SERIALIZATION_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCRS_serialization.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Serialization functions for different data types including
//                  std::vector and std::map objects
//
//--------------------------------------------------------------

#if defined(WIN32)
#pragma warning(disable:4786)                //    disable STL warnings in map.h
#endif
#include <vector>                            //    STL vector class
#include <map>                               //    STL map class
#include <set>                               //    STL set class
#include "fbigstream.h"
#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"



///////////////////////////////////
//    Stream simple stream I/O operations
//

//    write / read bool
inline void writeStream(std::iostream& stream, const bool bValue)
{
    stream.write((char*)&bValue, sizeof(bool));
}

inline void readStream(std::iostream& stream, bool& bValue)
{
    stream.read((char*)&bValue, sizeof(bool));
}

//    write / read float
inline void writeStream(std::iostream& stream, const float fValue)
{
    stream.write((char*)&fValue, sizeof(float));
}

inline void readStream(std::iostream& stream, float& fValue)
{
    stream.read((char*)&fValue, sizeof(float));
}

//    write / read double
inline void writeStream(std::iostream& stream, const double dValue)
{
  stream.write((char*)&dValue, sizeof(double));
}

inline void readStream(std::iostream& stream, double& dValue)
{
  stream.read((char*)&dValue, sizeof(double));
}

//    write / read integer
inline void writeStream(std::iostream& stream, const int iValue)
{
    stream.write((char*)&iValue, sizeof(int));
}

inline void readStream(std::iostream& stream, int& iValue)
{
    stream.read((char*)&iValue, sizeof(int));
}

// 32_to_64_porting
//    write / read unsigned integer
/*inline void writeStream(std::iostream& stream, const unsigned int iValue)
{
  stream.write((char*)&iValue, sizeof(unsigned int));
}

inline void readStream(std::iostream& stream, unsigned int& iValue)
{
  stream.read((char*)&iValue, sizeof(unsigned int));
}*/

//    write / read long
inline void writeStream(std::iostream& stream, const long lValue)
{
    stream.write((char*)&lValue, sizeof(long));
}

inline void readStream(std::iostream& stream, long& lValue)
{
    stream.read((char*)&lValue, sizeof(long));
}

//    write / read char
inline void writeStream(std::iostream& stream, const char chValue)
{
    stream.write(&chValue, sizeof(char));
}

inline void readStream(std::iostream& stream, char& chValue)
{
    stream.read(&chValue, sizeof(char));
}

//    write / read unsigned char
inline void writeStream(std::iostream& stream, const unsigned char chValue)
{
    stream.write((char*)&chValue, sizeof(char));
}

inline void readStream(std::iostream& stream, unsigned char& chValue)
{
    stream.read((char*)&chValue, sizeof(char));
}

//    write / read csc::UINT32
inline void writeStream(std::iostream& stream, const csc::UINT32 uiValue)
{
    stream.write((char*)&uiValue, sizeof(csc::UINT32));
}

inline void readStream(std::iostream& stream, csc::UINT32& uiValue)
{
    stream.read((char*)&uiValue, sizeof(csc::UINT32));
}

//    write / read csc::UINT64
inline void writeStream(std::iostream& stream, const csc::UINT64 uiValue)
{
    stream.write((char*)&uiValue, sizeof(csc::UINT64));
}

inline void readStream(std::iostream& stream, csc::UINT64& uiValue)
{
    stream.read((char*)&uiValue, sizeof(csc::UINT64));
}

	
	//    write / read std::string
inline void writeStream(std::iostream& stream, const char* szValue)
{
    int iLen = static_cast<int>(strlen(szValue));
    stream.write((char*)&iLen, sizeof(int));
    stream.write(szValue, iLen);
}

inline void writeStream(std::iostream& stream, const std::string& sValue)
{
    int iLen = static_cast<int>(strlen(sValue.c_str()));
    stream.write((char*)&iLen, sizeof(int));
    stream.write(sValue.c_str(), iLen);
}

inline void readStream(std::iostream& stream, std::string& sValue)
{
    static char buf[1024];
    int iLen;
    stream.read((char*)&iLen, sizeof(int));
    if (iLen < 1024)
    {
        stream.read(buf, iLen);
        buf[iLen] = 0;
        sValue = buf;
    }
    else
    {
        char* strBuf = new char[iLen + 1];
        stream.read(strBuf, iLen);
        strBuf[iLen] = 0;
        sValue = strBuf;
        delete[] strBuf;
    }
}

//    write / read memory block
inline void writeStream(std::iostream& stream, const char* buf, const int iSize)
{
    stream.write(buf, iSize);
}

inline void readStream(std::iostream& stream, char* buf, const int iSize)
{
    stream.read(buf, iSize);
}

//    write / read csc::teInstrumentType
inline void writeStream(std::iostream& stream, const csc::teInstrumentType uiValue)
{
    stream.write((char*)&uiValue, sizeof(csc::teInstrumentType));
}

inline void readStream(std::iostream& stream, csc::teInstrumentType& uiValue)
{
    stream.read((char*)&uiValue, sizeof(csc::teInstrumentType));
}

///////////////////////////////////
//    Big file stream simple I/O operations
//

//    write / read bool
inline void writeStream(fbigstream& stream, const bool bValue)
{
    stream.write((char*)&bValue, sizeof(bool));
}

inline void readStream(fbigstream& stream, bool& bValue)
{
    stream.read((char*)&bValue, sizeof(bool));
}

//    write / read float
inline void writeStream(fbigstream& stream, const float fValue)
{
    stream.write((char*)&fValue, sizeof(float));
}

inline void readStream(fbigstream& stream, float& fValue)
{
    stream.read((char*)&fValue, sizeof(float));
}

//    write / read double
inline void writeStream(fbigstream& stream, const double dValue)
{
  stream.write((char*)&dValue, sizeof(double));
}

inline void readStream(fbigstream& stream, double& dValue)
{
  stream.read((char*)&dValue, sizeof(double));
}

//    write / read integer
inline void writeStream(fbigstream& stream, const int iValue)
{
    stream.write((char*)&iValue, sizeof(int));
}

inline void readStream(fbigstream& stream, int& iValue)
{
    stream.read((char*)&iValue, sizeof(int));
}
/*
// 32_to_64_porting
//    write / read unsigned integer
inline void writeStream(fbigstream& stream, const unsigned int iValue)
{
  stream.write((char*)&iValue, sizeof(unsigned int));
}

inline void readStream(fbigstream& stream, unsigned int& iValue)
{
  stream.read((char*)&iValue, sizeof(unsigned int));
}*/

//    write / read long
inline void writeStream(fbigstream& stream, const long lValue)
{
    stream.write((char*)&lValue, sizeof(long));
}

inline void readStream(fbigstream& stream, long& lValue)
{
    stream.read((char*)&lValue, sizeof(long));
}

//    write / read char
inline void writeStream(fbigstream& stream, const char chValue)
{
    stream.write(&chValue, sizeof(char));
}

inline void readStream(fbigstream& stream, char& chValue)
{
    stream.read(&chValue, sizeof(char));
}

//    write / read unsigned char
inline void writeStream(fbigstream& stream, const unsigned char chValue)
{
    stream.write((char*)&chValue, sizeof(char));
}

inline void readStream(fbigstream& stream, unsigned char& chValue)
{
    stream.read((char*)&chValue, sizeof(char));
}

//    write / read csc::UINT08
//inline void writeStream(fbigstream& stream, const csc::UINT08 uiValue)
//{
//  stream.write((char*)&uiValue, sizeof(csc::UINT08));
//}

//inline void readStream(fbigstream& stream, csc::UINT08& uiValue)
//{
//  stream.read((char*)&uiValue, sizeof(csc::UINT08));
//}

//    write / read csc::UINT32
inline void writeStream(fbigstream& stream, const csc::UINT32 uiValue)
{
    stream.write((char*)&uiValue, sizeof(csc::UINT32));
}

inline void readStream(fbigstream& stream, csc::UINT32& uiValue)
{
    stream.read((char*)&uiValue, sizeof(csc::UINT32));
}

//    write / read csc::UINT64
inline void writeStream(fbigstream& stream, const csc::UINT64 uiValue)
{
    stream.write((char*)&uiValue, sizeof(csc::UINT64));
}

inline void readStream(fbigstream& stream, csc::UINT64& uiValue)
{
    stream.read((char*)&uiValue, sizeof(csc::UINT64));
}

	
	//    write / read std::string
inline void writeStream(fbigstream& stream, const char* szValue)
{
    int iLen = static_cast<int>(strlen(szValue));
    stream.write((char*)&iLen, sizeof(int));
    stream.write(szValue, iLen);
}

inline void writeStream(fbigstream& stream, const std::string& sValue)
{
    int iLen = static_cast<int>(strlen(sValue.c_str()));
    stream.write((char*)&iLen, sizeof(int));
    stream.write(sValue.c_str(), iLen);
}

inline void readStream(fbigstream& stream, std::string& sValue)
{
    static char buf[1024];
    int iLen;
    stream.read((char*)&iLen, sizeof(int));
    if (iLen < 1024)
    {
        stream.read(buf, iLen);
        buf[iLen] = 0;
        sValue = buf;
    }
    else
    {
        char* strBuf = new char[iLen + 1];
        stream.read(strBuf, iLen);
        strBuf[iLen] = 0;
        sValue = strBuf;
        delete[] strBuf;
    }
}

//    write / read memory block
inline void writeStream(fbigstream& stream, const char* buf, const int iSize)
{
    stream.write(buf, iSize);
}

inline void readStream(fbigstream& stream, char* buf, const int iSize)
{
    stream.read(buf, iSize);
}

//    write / read csc::teInstrumentType
inline void writeStream(fbigstream& stream, const csc::teInstrumentType uiValue)
{
    stream.write((char*)&uiValue, sizeof(csc::teInstrumentType));
}

inline void readStream(fbigstream& stream, csc::teInstrumentType& uiValue)
{
    stream.read((char*)&uiValue, sizeof(csc::teInstrumentType));
}

///////////////////////////////////
//    STL vector stream I/O operations
//

//    vector IO class
//##ModelId=3ED3C3F2025F
template<class _Ty, class _TyCast = _Ty>
class vectorIO {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
   //##ModelId=3F00723300DC
    typedef typename std::vector<_Ty>::iterator VEC_VAL_ITER;
   //##ModelId=3F00723300FA
    typedef typename std::vector<_Ty*>::iterator VEC_REF_ITER;

public:
    //    write / read vector of values
   //##ModelId=3ED3C3FA008A
    static void writeValue(std::iostream& stream, std::vector<_Ty>& vec)
    {
        writeStream(stream, (int)vec.size());
        VEC_VAL_ITER    iter;
        for (iter = vec.begin(); iter != vec.end(); ++iter)
        {
            writeStream(stream, (_TyCast)*iter);
        }
    }

   //##ModelId=3ED3C3FA0095
    static void readValue(std::iostream& stream, std::vector<_Ty>& vec)
    {
        int iSize;
        _TyCast    value;

        readStream(stream, iSize);
        vec.reserve(iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, value);
            vec.push_back((_Ty)value);
        }
    }

    //    write/read vector of object pointers
   //##ModelId=3ED3C3FA00A1
    static void writeRef(std::iostream& stream, std::vector<_Ty*>& vec, void* pParam)
    {
        writeStream(stream, (int)vec.size());
        VEC_REF_ITER    iter;
        for (iter = vec.begin(); iter != vec.end(); ++iter)
            ((_TyCast*)(*iter))->serialize(stream, true, pParam);
    }

   //##ModelId=3ED3C3FA00B4
    static void readRef(std::iostream& stream, std::vector<_Ty*>& vec, void* pParam)
    {
        int        iSize;
        _TyCast*    pValue;

        readStream(stream, iSize);
        vec.reserve(iSize);
        for (int i = 0; i < iSize; ++i)
        {
            pValue = new _TyCast();
            pValue->serialize(stream, false, pParam);
            vec.push_back((_Ty*)pValue);
        }
    }


    //    write / read vector of values
    //##ModelId=40B7BF200033
   static void writeValue(fbigstream& stream, std::vector<_Ty>& vec)
    {
        writeStream(stream, (int)vec.size());
        VEC_VAL_ITER    iter;
        for (iter = vec.begin(); iter != vec.end(); ++iter)
        {
            writeStream(stream, (_TyCast)*iter);
        }
    }

   //##ModelId=40B7BF200040
    static void readValue(fbigstream& stream, std::vector<_Ty>& vec)
    {
        int iSize;
        _TyCast    value;

        readStream(stream, iSize);
        vec.reserve(iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, value);
            vec.push_back((_Ty)value);
        }
    }

    //    write/read vector of object pointers
    //##ModelId=40B7BF200051
   static void writeRef(fbigstream& stream, std::vector<_Ty*>& vec, void* pParam)
    {
        writeStream(stream, (int)vec.size());
        VEC_REF_ITER    iter;
        for (iter = vec.begin(); iter != vec.end(); ++iter)
            (*iter)->serialize(stream, true, pParam);
    }

   //##ModelId=40B7BF20005E
    static void readRef(fbigstream& stream, std::vector<_Ty*>& vec, void* pParam)
    {
        int        iSize;
        _Ty*    pValue;

        readStream(stream, iSize);
        vec.reserve(iSize);
        for (int i = 0; i < iSize; ++i)
        {
            pValue = new _Ty();
            pValue->serialize(stream, false, pParam);
            vec.push_back(pValue);
        }
    }
};


///////////////////////////////////
//    STL map stream I/O operations
//

//    map IO class
//##ModelId=3ED3C3F20205
template<class _Key, class _Value, class _Pr = std::less<_Key>, class _ValCast = _Value >
class mapIO {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
   //##ModelId=3F00723202C5
    typedef typename std::map<_Key, _Value, _Pr>::iterator MAP_VAL_ITER;
   //##ModelId=3F00723300B4
    typedef typename std::map<_Key, _Value*, _Pr>::iterator MAP_REF_ITER;

public:
    //    write / read map of value to value
   //##ModelId=3ED3C3FA0008
    static void writeValueToValue(std::iostream& stream, std::map<_Key, _Value, _Pr>& theMap)
    {
        writeStream(stream, (int)theMap.size());
        MAP_VAL_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            writeStream(stream, (*iter).second);
        }
    }

   //##ModelId=3ED3C3FA0013
    static void readValueToValue(std::iostream& stream, std::map<_Key, _Value, _Pr>& theMap)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap[key] = value;
        }
    }

    //    write / read map of value to object pointer
   //##ModelId=3ED3C3FA001D
    static void writeValueToRef(std::iostream& stream, std::map<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MAP_REF_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            (*iter).second->serialize(stream, true, pParam);
        }
    }

   //##ModelId=3ED3C3FA0030
    static void readValueToRef(std::iostream& stream, std::map<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            pValue = new _Value();
            pValue->serialize(stream, false, pParam);
            theMap[key] = pValue;
        }
    }

    //    write / read map of object to value
   //##ModelId=3ED3C3FA003C
    static void writeObjToValue(std::iostream& stream, std::map<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MAP_VAL_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pParam);
            writeStream(stream, (*iter).second);
        }
    }

   //##ModelId=3ED3C3FA004E
    static void readObjToValue(std::iostream& stream, std::map<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pParam);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap[key] = value;
        }
    }

    //    write / read map of object to object pointer
   //##ModelId=3ED3C3FA005A
    static void writeObjToRef(std::iostream& stream, std::map<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        writeStream(stream, (int)theMap.size());
        MAP_REF_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pKeyParam);
            (*iter).second->serialize(stream, true, pValParam);
        }
    }

   //##ModelId=3ED3C3FA006E
    static void readObjToRef(std::iostream& stream, std::map<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pKeyParam);
            pValue = new _Value();
            pValue->serialize(stream, false, pValParam);
            theMap[key] = pValue;
        }
    }

    //    write / read map of value to value
    //##ModelId=40B7BF1F032A
   static void writeValueToValue(fbigstream& stream, std::map<_Key, _Value, _Pr>& theMap)
    {
        writeStream(stream, (int)theMap.size());
        MAP_VAL_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            writeStream(stream, (*iter).second);
        }
    }

   //##ModelId=40B7BF1F033F
    static void readValueToValue(fbigstream& stream, std::map<_Key, _Value, _Pr>& theMap)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap[key] = value;
        }
    }

    //    write / read map of value to object pointer
    //##ModelId=40B7BF1F0355
   static void writeValueToRef(fbigstream& stream, std::map<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MAP_REF_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            (*iter).second->serialize(stream, true, pParam);
        }
    }

   //##ModelId=40B7BF1F037A
    static void readValueToRef(fbigstream& stream, std::map<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            pValue = new _Value();
            pValue->serialize(stream, false, pParam);
            theMap[key] = pValue;
        }
    }

    //    write / read map of object to value
    //##ModelId=40B7BF1F0385
   static void writeObjToValue(fbigstream& stream, std::map<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MAP_VAL_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pParam);
            writeStream(stream, (*iter).second);
        }
    }

   //##ModelId=40B7BF1F0399
    static void readObjToValue(fbigstream& stream, std::map<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pParam);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap[key] = value;
        }
    }

    //    write / read map of object to object pointer
    //##ModelId=40B7BF1F03AE
   static void writeObjToRef(fbigstream& stream, std::map<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        writeStream(stream, (int)theMap.size());
        MAP_REF_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pKeyParam);
            (*iter).second->serialize(stream, true, pValParam);
        }
    }

   //##ModelId=40B7BF1F03CD
    static void readObjToRef(fbigstream& stream, std::map<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pKeyParam);
            pValue = new _Value();
            pValue->serialize(stream, false, pValParam);
            theMap[key] = pValue;
        }
    }
};


//    multiMap IO class
//##ModelId=41AF6A04019D
template<class _Key, class _Value, class _Pr = std::less<_Key>, class _ValCast = _Value >
class multiMapIO {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper   
    //##ModelId=41AF6A07011C
   typedef typename std::multimap<_Key, _Value, _Pr>::iterator MULTIMAP_VAL_ITER;
   
   //##ModelId=41AF6A0702E9
    typedef typename std::multimap<_Key, _Value*, _Pr>::iterator MULTIMAP_REF_ITER;

public:
    //    write / read map of value to value   
    //##ModelId=41AF6A120321
   static void writeValueToValue(std::iostream& stream, std::multimap<_Key, _Value, _Pr>& theMap)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_VAL_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            writeStream(stream, (*iter).second);
        }
    }
   
   //##ModelId=41AF6A120335
    static void readValueToValue(std::iostream& stream, std::multimap<_Key, _Value, _Pr>& theMap)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap.insert(std::make_pair(key, value) );

        }
    }

    //    write / read map of value to object pointer
    //##ModelId=41AF6A120340
   static void writeValueToRef(std::iostream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_REF_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            (*iter).second->serialize(stream, true, pParam);
        }
    }

   //##ModelId=41AF6A120355
   static void readValueToRef(std::iostream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            pValue = new _Value();
            pValue->serialize(stream, false, pParam);
            theMap.insert(std::make_pair(key, pValue) );
        }
    }

    //    write / read multi map of object to value   
    //##ModelId=41AF6A120371
   static void writeObjToValue(std::iostream& stream, std::multimap<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_VAL_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pParam);
            writeStream(stream, (*iter).second);
        }
    }
   
   //##ModelId=41AF6A120385
    static void readObjToValue(std::iostream& stream, std::multimap<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pParam);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap.insert(std::make_pair(key, value) );
        }
    }

    //    write / read multi map of object to object pointer
    //##ModelId=41AF6A120399
   static void writeObjToRef(std::iostream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_REF_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pKeyParam);
            (*iter).second->serialize(stream, true, pValParam);
        }
    }
   
   //##ModelId=41AF6A1203AE
    static void readObjToRef(std::iostream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pKeyParam);
            pValue = new _Value();
            pValue->serialize(stream, false, pValParam);
            theMap.insert(std::make_pair(key, pValue) );
        }
    }

    //    write / read multi map of value to value
   //##ModelId=41AF6A1203CB
   static void writeValueToValue(fbigstream& stream, std::multimap<_Key, _Value, _Pr>& theMap)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_VAL_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            writeStream(stream, (*iter).second);
        }
    }
   
   //##ModelId=41AF6A1203D7
    static void readValueToValue(fbigstream& stream, std::multimap<_Key, _Value, _Pr>& theMap)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap.insert(std::make_pair(key, value) );
        }
    }

    //    write / read multi map of value to object pointer
   //##ModelId=41AF6A130001
   static void writeValueToRef(fbigstream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_REF_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            (*iter).second->serialize(stream, true, pParam);
        }
    }
   
   //##ModelId=41AF6A130016
    static void readValueToRef(fbigstream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            pValue = new _Value();
            pValue->serialize(stream, false, pParam);
            theMap.insert(std::make_pair(key, pValue) );
        }
    }

    //    write / read multi map of object to value   
   //##ModelId=41AF6A13002A
   static void writeObjToValue(fbigstream& stream, std::multimap<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_VAL_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pParam);
            writeStream(stream, (*iter).second);
        }
    }

   
   //##ModelId=41AF6A13003E
    static void readObjToValue(fbigstream& stream, std::multimap<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pParam);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap.insert(std::make_pair(key, value) );
        }
    }

    //    write / read multi map of object to object pointer   
   //##ModelId=41AF6A130052
   static void writeObjToRef(fbigstream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_REF_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pKeyParam);
            (*iter).second->serialize(stream, true, pValParam);
        }
    }

   
   //##ModelId=41AF6A13006F
    static void readObjToRef(fbigstream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pKeyParam);
            pValue = new _Value();
            pValue->serialize(stream, false, pValParam);
            theMap.insert(std::make_pair(key, pValue) );
        }
    }
};


///////////////////////////////////
//    STL set stream I/O operations
//

//    set IO class
//##ModelId=4060B1B000B3
template<class _Ty>
class setIO {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
    //##ModelId=4060B1B10113
   typedef typename std::set<_Ty>::iterator SET_VAL_ITER;
   //##ModelId=4060B1B101B4
    typedef typename std::set<_Ty*>::iterator SET_REF_ITER;

public:
    //    write / read set of values
    //##ModelId=4060B1B600A3
   static void writeValue(std::iostream& stream, std::set<_Ty>& theSet)
    {
        writeStream(stream, (int)theSet.size());
        SET_VAL_ITER    iter;
        for (iter = theSet.begin(); iter != theSet.end(); ++iter)
        {
            writeStream(stream, *iter);
        }
    }

   //##ModelId=4060B1B600AF
    static void readValue(std::iostream& stream, std::set<_Ty>& theSet)
    {
        int iSize;
        _Ty    value;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, value);
            theSet.insert(value);
        }
    }

    //    write / read set of values
   //##ModelId=40B7BF200001
   static void writeValue(fbigstream& stream, std::set<_Ty>& theSet)
    {
        writeStream(stream, (int)theSet.size());
        SET_VAL_ITER    iter;
        for (iter = theSet.begin(); iter != theSet.end(); ++iter)
        {
            writeStream(stream, *iter);
        }
    }

   //##ModelId=40B7BF20000E
    static void readValue(fbigstream& stream, std::set<_Ty>& theSet)
    {
        int iSize;
        _Ty    value;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, value);
            theSet.insert(value);
        }
    }
};


#endif    /*    SERIALIZATION_INCLUDED    */



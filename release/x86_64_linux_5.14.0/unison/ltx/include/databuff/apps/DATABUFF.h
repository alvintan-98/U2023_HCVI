#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DATABUFF.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonDriversCommon.h"
#include "GlobalEnums.h"
#include "UnisonVars.h"





//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

namespace UTL
{

///////////////////////////////////////////////////////////////////////////////
//
// UTL_DATABUFF
//
// This class serves as the user apps API to generically access the
// underlying DATABUFF management system
//
/////////////////////////////////////////////////////////////////////////////



   enum DATABUFF_DATATYPE { 
       DATABUFF_NON_DATA,         /* Undefined Data Type */
       DATABUFF_DOUBLE_DATA,      /* Data of type signed double */
       DATABUFF_INT_64_DATA,      /* Data of type (64 bits) signed long long */
       DATABUFF_INT_32_DATA,      /* Data of type (32 bits) signed int */
       DATABUFF_INT_16_DATA,      /* Data of type (16 bits) signed short */
       DATABUFF_INT_8_DATA,       /* Data of type ( 8 bits) signed char */
       DATABUFF_UNSIGNED_64_DATA, /* Data of type (64 bits) unsigned long long */
       DATABUFF_UNSIGNED_32_DATA, /* Data of type (32 bits) unsigned int */
       DATABUFF_UNSIGNED_16_DATA, /* Data of type (16 bits) unsigned short */
       DATABUFF_UNSIGNED_8_DATA,  /* Data of type ( 8 bits) unsigned char */
   };
   typedef EnumS<DATABUFF_DATATYPE> DatabuffDataTypeS;
   typedef EnumM<DATABUFF_DATATYPE> DatabuffDataTypeM;
   typedef EnumM1D<DATABUFF_DATATYPE> DatabuffDataTypeM1D;
   enum DATABUFF_EXECMODE { 
       DATABUFF_GLOBAL,            /* Global NamedBuffer */
       DATABUFF_PER_PIN,           /* Per Pin NamedBuffer */
       DATABUFF_PER_SLICE,         /* Per Slice NamedBuffer (not supported yet)*/
       DATABUFF_PER_PIN_AND_SLICE, /* Per Pin and Slice (not supported yet)*/
   };
   typedef EnumS<DATABUFF_EXECMODE> DatabuffExecModeS;
  class UTL_DATABUFF {
  public:
    UTL_DATABUFF(void);
    ~UTL_DATABUFF();



    static void Create(const StringS &BufName, const DatabuffDataTypeS &DataType=DATABUFF_NON_DATA);

    static void Delete(const StringS &BufName);

    static void ReleaseStorage(const StringS &BufName);

    static void ReenableExecution(const StringS &BufName);

    static BoolS IsInContext(const StringS &BufName);

    static StringS1D GetNames(const BoolS &All=false);

    static void SetAttribute(const StringS &BufName, const StringS &AttributeName, const StringS &AttributeValue);

    static StringS GetAttribute(const StringS &BufName, const StringS &AttributeName);

    static void AssignExecObject(const StringS &BufName, const StringS &ExecObjName, const DatabuffExecModeS &ExecMode);

    static StringS GetAssignedExecObject(const StringS &BufName); //TODO not implemented yet at DataBuffer API level

    //Global control

    static BoolS IsDataComplete(const StringS &BufName);
    
    static BoolM IsDataComplete(const StringS &BufName, const PinM &Pin);
    static BoolM1D IsDataComplete(const StringS &BufName, const PinML &Pins);


    static UnsignedS WaitForData(const StringS &BufName, const FloatS &Timeout, const UnsignedS &Size = UTL_VOID);
    static UnsignedM WaitForData(const StringS &BufName, const PinM &Pin, const FloatS &Timeout, const UnsignedS &Size = UTL_VOID);
    static UnsignedM1D WaitForData(const StringS &BufName, const PinML &Pins, const FloatS &Timeout, const UnsignedS1D &Size = UTL_VOID);


    static DatabuffDataTypeS GetDataType(const StringS &BufName);
    static DatabuffDataTypeM GetDataType(const StringS &BufName, const PinM &Pin); //should not be needed, but data type can change for each allocation on a per pin basis with current implementation. TODO
    static DatabuffDataTypeM1D GetDataType(const StringS &BufName, const PinML &Pins); //should not be needed, but data type can change for each allocation on a per pin basis with current implementation. TODO


    static UnsignedS GetDataSize(const StringS &BufName);
    static UnsignedM GetDataSize(const StringS &BufName, const PinM &Pin);
    static UnsignedM1D GetDataSize(const StringS &BufName, const PinML &Pins);


    static BoolM ContainsPin(const StringS &BufName, const PinM &Pin);
    static BoolM1D ContainsPin(const StringS &BufName, const PinML &Pins);


    static StringS1D GetPins(const StringS &BufName = UTL_VOID);


    //Write/Read Data

    static void Write(const StringS &BufName, const FloatS1D &Data);

    static void Write(const StringS &BufName, const PinM &Pin, const FloatM1D &Data);

    static void Write(const StringS &BufName, const PinML &Pins, const FloatM2D &Data);

    static void Write(const StringS &BufName, const IntS1D &Data);
    static void Write(const StringS &BufName, const PinM &Pin, const IntM1D &Data);
    static void Write(const StringS &BufName, const PinML &Pins, const IntM2D &Data);

    static void Write(const StringS &BufName, const UnsignedS1D &Data);
    static void Write(const StringS &BufName, const PinM &Pin, const UnsignedM1D &Data);
    static void Write(const StringS &BufName, const PinML &Pins, const UnsignedM2D &Data);


    static void Read(const StringS &BufName, FloatS1D &Data);

    static void Read(const StringS &BufName, const PinM &Pin, FloatM1D &Data);

    static void Read(const StringS &BufName, const PinML &Pins, FloatM2D &Data);

    static void Read(const StringS &BufName, IntS1D &Data);
    static void Read(const StringS &BufName, const PinM &Pin, IntM1D &Data);
    static void Read(const StringS &BufName, const PinML &Pins, IntM2D &Data);

    static void Read(const StringS &BufName, UnsignedS1D &Data);
    static void Read(const StringS &BufName, const PinM &Pin, UnsignedM1D &Data);
    static void Read(const StringS &BufName, const PinML &Pins, UnsignedM2D &Data);
  };

extern	UTL_DATABUFF DATABUFF;  /* Instantiated class for "DATABUFF.*" driver API calls */
  
} //namespace UTL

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

/** @file
@brief Defines @ref DATABUFFAPIs "DATABUFF.*" driver API calls */
/** @defgroup DATABUFFAPIs DATABUFF

@ingroup Drivers
These commands are used for calling DATABUFF APIs.

@anchor DATABUFFsupport        
@par Supported Platforms

There are DATABUFF APIs defined to support high-throughput multi-thread data handling within Unison.
The buffer handling mechanism is based on Naming buffers. 
Memory management is handled by the mechanism to remove this from the user / application space.
This also provides the ability to optimize throughput by maintaining buffers for reuse across continual re-execution of the TestProgram flow in a production environment.
It also provides the capability for tool visibility to the buffer data after a test has executed.
The APIs documented here are at the generic Instrument Driver level, providing the Unison side interface for the existing TestMethods and Unison tools to access using Unison user-variables.
This interface can create and reference named buffers.

TODO:
Need picture here and more explanation for user on how to create Exec objects.

TODO: Split up the Modules as follows.
DATABUFF API Support Enums (done)
DATABUFF Global Control - show where execute method comes in, pinless test control
DATABUFF Global Data Access - This is for global Read/Write APIs
DATABUFF Pin Data Access - This is for pin Read/Write APIs

DATABUFF may be used in the future to improve TTY (test time to yield) by creating new
Apps Libraries which make it easier for them to make good programs. These new test templates
would use DATABUFF internally and would be more capable for usage.

*/
/** @defgroup DATABUFF_ENUMS DATABUFF API Support Enums
    @ingroup DATABUFFAPIs
    @defgroup DATABUFF_GLOBAL_CONTROL DATABUFF Global Control
    @ingroup DATABUFFAPIs
    @defgroup DATABUFF_READ_WRITE DATABUFF Read and Write
    @ingroup DATABUFFAPIs
*/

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

/** @addtogroup DATABUFF_ENUMS
    @{
    */

   enum DATABUFF_DATATYPE { 
       DATABUFF_NON_DATA,         /**< Undefined Data Type */
       DATABUFF_DOUBLE_DATA,      /**< Data of type signed double */
       DATABUFF_INT_64_DATA,      /**< Data of type (64 bits) signed long long */
       DATABUFF_INT_32_DATA,      /**< Data of type (32 bits) signed int */
       DATABUFF_INT_16_DATA,      /**< Data of type (16 bits) signed short */
       DATABUFF_INT_8_DATA,       /**< Data of type ( 8 bits) signed char */
       DATABUFF_UNSIGNED_64_DATA, /**< Data of type (64 bits) unsigned long long */
       DATABUFF_UNSIGNED_32_DATA, /**< Data of type (32 bits) unsigned int */
       DATABUFF_UNSIGNED_16_DATA, /**< Data of type (16 bits) unsigned short */
       DATABUFF_UNSIGNED_8_DATA,  /**< Data of type ( 8 bits) unsigned char */
   };
   typedef EnumS<DATABUFF_DATATYPE> DatabuffDataTypeS;
   typedef EnumM<DATABUFF_DATATYPE> DatabuffDataTypeM;
   typedef EnumM1D<DATABUFF_DATATYPE> DatabuffDataTypeM1D;
   enum DATABUFF_EXECMODE { 
       DATABUFF_GLOBAL,            /**< Global NamedBuffer */
       DATABUFF_PER_PIN,           /**< Per Pin NamedBuffer */
       DATABUFF_PER_SLICE,         /**< Per Slice NamedBuffer (not supported yet)*/
       DATABUFF_PER_PIN_AND_SLICE, /**< Per Pin and Slice (not supported yet)*/
   };
   typedef EnumS<DATABUFF_EXECMODE> DatabuffExecModeS;
  /** @} */   
  /** @brief Class for @ref DATABUFFAPIs "DATABUFF.*" driver API calls */
  class UTL_DATABUFF {
  public:
    UTL_DATABUFF(void);
    ~UTL_DATABUFF();

/** @addtogroup DATABUFF_GLOBAL_CONTROL
    @{
    */
    /**
    @par Synopsis

    - DATABUFF.Create(BufName, DataType);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A non-empty, non UTL_VOID string }
      @endrow
      @startrow
        @cell{ @ref DatabuffDataTypeS DataType }
        @cell{ I }
        @stackcell10{ #DATABUFF_NON_DATA, #DATABUFF_DOUBLE_DATA,     
                       #DATABUFF_INT_64_DATA, #DATABUFF_INT_32_DATA,     
                       #DATABUFF_INT_16_DATA, #DATABUFF_INT_8_DATA,      
                       #DATABUFF_UNSIGNED_64_DATA, #DATABUFF_UNSIGNED_32_DATA,
                       #DATABUFF_UNSIGNED_16_DATA, #DATABUFF_UNSIGNED_8_DATA }
      @endrow
    @endtable
    
    @par Description
    
    Defines a NamedBuffer with the specified BufName. The NamedBuffer will remain
    known for the life of the TestProgram or until it is deleted. If no data type
    is specified, the type will be DATABUFF_NON_DATA until data is read or written
    to the buffer using DATABUFF.Read() or DATABUFF.Write(). Once the data type of
    the buffer is set, it is fixed for the life of the buffer.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to create }
      @endrow
      @startrow
        @cell{ DataType }
        @startcell
        Type of data to store in buffer.
        - #DATABUFF_NON_DATA is the undefined data type. Used when a NamedBuffer is created without specifying a type
        - #DATABUFF_DOUBLE_DATA is data of type signed double
        - #DATABUFF_INT_64_DATA is data of type (64 bits) signed long long. This type must be specified when calling Create to be used. Data written must be packed into 32-bit ints where two 32 bit ints form one 64 bit int
        - #DATABUFF_INT_32_DATA is data of type (32 bits) signed int.
        - #DATABUFF_INT_16_DATA is data of type (16 bits) signed short. This type must be specified when calling Create to be used. Data written must be packed into 32-bit ints where two 16-bit shorts are packed in each 32-bit int
        - #DATABUFF_INT_8_DATA is data of type (8 bits) signed char. This type must be specified when calling Create to be used. Data written must be packed into 32-bit ints where four 8-bit chars are packed in each 32-bit int
        - #DATABUFF_UNSIGNED_64_DATA is data of type (64 bits) unsigned long long. This type must be specified when calling Create to be used. Data written must be packed into 32-bit unsigned ints where two 32 bit unsigned ints form one 64 bit unsigned int
        - #DATABUFF_UNSIGNED_32_DATA is data of type (32 bits) unsigned int.
        - #DATABUFF_UNSIGNED_16_DATA is data of type (16 bits) unsigned short. This type must be specified when calling Create to be used. Data written must be packed into 32-bit unsigned ints where two 16-bit shorts are packed in each 32-bit int
        - #DATABUFF_UNSIGNED_8_DATA is data of type (8 bits) unsigned char. This type must be specified when calling Create to be used. Data written must be packed into 32-bit unsigned ints where four 8-bit chars are packed in each 32-bit int
        @endcell
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors
    
    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    
    @par Examples
    
    @code
//Create an empty buffer named Int32Buff to contain data of type DATABUFF_INT_32_DATA.
DATABUFF.Create("Int32Buff", DATABUFF_INT_32_DATA);

//Create an empty buffer named Buff without specifying a type.
DATABUFF.Create("Buff");

//Create an empty buffer named DoubleBuff without specifying type. Then write data of type double.
DATABUFF.Create("DoubleBuff"); //DoubleBuff is created with type DATABUFF_NON_DATA
DATABUFF.Write("DoubleBuff", FloatS1D(10, 1.4)); //DoubleBuff has type DATABUFF_DOUBLE_DATA with contents of FloatS1D
    @endcode

    @par See Also
    - Write() - Writes data into NamedBuffer.

    @note It is recommended but not required to call DATABUFF.Create() before calling DATABUFF.Write() or DATABUFF.Read().
    This is because DATABUFF.Create() allows the user to specify the data type which is fixed after being set.
    If DATABUFF.Write() or DATABUFF.Read() is called without a prior call to create, the buffer will be created if it does
    not already exist.

    */
    static void Create(const StringS &BufName, const DatabuffDataTypeS &DataType=DATABUFF_NON_DATA);
    /**
    @par Synopsis

    - DATABUFF.Delete(BufName);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A string }
      @endrow
    @endtable
    
    @par Description
    
    Deletes a NamedBuffer with the specified BufName. If the BufName is invalid or the buffer does not exist, nothing is done and there is no error.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to delete }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors
    
    None.
    
    @par Examples
    
    @code
//Delete a previously created buffer which contains data.
DATABUFF.Create("DoubleBuff");
DATABUFF.Write("DoubleBuff", FloatS1D(1.0, 1.0));
DATABUFF.Delete("DoubleBuff");

//Delete invalid buffers. Nothing happens and there is no error.
DATABUFF.Delete("");
DATABUFF.Delete(UTL_VOID);
DATABUFF.Delete("NonexistentBuffer"); //NonexistentBuffer is a buffer that has not been created or used
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    */
    static void Delete(const StringS &BufName);
    /**
    @par Synopsis

    - DATABUFF.ReleaseStorage(BufName);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A string }
      @endrow
    @endtable
    
    @par Description
    
    Releases memory used for storing data associated with the NamedBuffer with the specified BufName. If the BufName is invalid or the buffer does not exist, nothing is done and there is no error.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to release storage }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors
    
    None.
    
    @par Examples
    
    @code
//Release storage for a previously created buffer which contains data.
DATABUFF.Create("DoubleBuff");
DATABUFF.Write("DoubleBuff", FloatS1D(1.0, 1.0));
DATABUFF.ReleaseStorage("DoubleBuff");

//Release storage for invalid buffers. Nothing happens and there is no error.
DATABUFF.ReleaseStorage("");
DATABUFF.ReleaseStorage(UTL_VOID);
DATABUFF.ReleaseStorage("NonexistentBuffer"); //NonexistentBuffer is a buffer that has not been created or used
    @endcode

    @note Calling DATABUFF.ReleaseStorage() will release the memory associated with the NamedBuffer, but its name remains known. This contrasts with DATABUFF.Delete() which will remove the NamedBuffer from the known buffers.
    */
    static void ReleaseStorage(const StringS &BufName);
    /**
    @par Synopsis

    - DATABUFF.ReenableExecution(BufName);

    @starttable 
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS BufName }
         @cell{ I }
         @cell{ A string }
      @endrow
    @endtable
    
    @par Description
    
    Marks NamedBuffer so it can be reused for further execution. If DATABUFF.IsDataComplete() previously returned true, it will return false after calling DATABUFF.ReenableExecution. The available bytes in the buffer will be reset to 0.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BufName }
         @cell{ Name of buffer to reenable for execution }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors
    
    None.
    
    @par Examples
    
    @code
//Reenable execution after writing and reading from a NamedBuffer.
DATABUFF.Create("BufInt");
int intWArray[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
IntS1D intWData(intWArray);
DATABUFF.Write("BufInt", intWData); //after Write completes, IsDataComplete returns true
DATABUFF.ReenableExecution("BufInt"); //now IsDataComplete returns false

//Reenable execution for invalid buffers. Nothing happens and there is no error.
DATABUFF.ReenableExecution("");
DATABUFF.ReenableExecution(UTL_VOID);
DATABUFF.ReenableExecution("NonexistentBuffer"); //NonexistentBuffer is a buffer that has not been created or used
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    */
    static void ReenableExecution(const StringS &BufName);
    /**
    @par Synopsis

    - DATABUFF.IsInContext(BufName);

    @starttable 
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS BufName }
         @cell{ I }
         @cell{ A string }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ True if NamedBuffer is in context, false otherwise }
      @endrow
    @endtable
    
    @par Description
    
    Returns true if the NamedBuffer is in an active state for the current test setup. Returns false if the NamedBuffer is not in an active state or the BufName is invalid.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BufName }
         @cell{ Name of buffer to check active state }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ True if NamedBuffer is in an active state, false otherwise }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors
    
    None.
    
    @par Examples
    
    @code
//Determine whether a NamedBuffer has active data after creating, writing, and deleting it.
DATABUFF.Create("Buff1");
BoolS isInContext(DATABUFF.IsInContext("Buff1")); //false because it has no active data
DATABUFF.Write("Buff1", IntS1D(2, 2));
isInContext = DATABUFF.IsInContext("Buff1"); //now true
DATABUFF.Delete("Buff1");
isInContext = DATABUFF.IsInContext("Buff1"); //now false

//Returns false for invalid buffers.
DATABUFF.IsInContext("");
DATABUFF.IsInContext(UTL_VOID);
DATABUFF.IsInContext("NonexistentBuffer");
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    - Delete() - Deletes a NamedBuffer.

    @note Calling DATABUFF.IsInContext() on a non-existent buffer will return false, but the buffer name will be known as an empty buffer until it is deleted.

    */
    static BoolS IsInContext(const StringS &BufName);
    /**
    @par Synopsis

    - DATABUFF.GetNames(All);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
      @endrow
      @startrow
        @cell{ BoolS All }
        @cell{ I }
        @cell{ Bool value defaulted to false where false means only buffers in context are returned }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS1D }
        @cell{ O }
        @cell{ List of buffer names }
      @endrow
    @endtable
    
    @par Description
    
    Returns a StringS1D containing a list of NamedBuffers. If All=false, only buffers in context (with active data) are returned. If All=true, all known names of NamedBuffers (both in context and not) will be returned.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ All }
        @cell{ If false, only the names of NamedBuffers in context (with active data) will be returned. If true all known names of NamedBuffers will be returned. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ List of names of NamedBuffers returned, either with active data only (All=false), or all known buffers (All=true) }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors
    
    None.
    
    @par Examples
    
    @code
//Different examples for All=false and All=true.
DATABUFF.Create("Buff1");
StringS1D bufNames;
bufNames = DATABUFF.GetNames(false); //bufNames will be empty because Buff1 is not in context
bufNames = DATABUFF.GetNames(true); //bufNames contains "Buff1" because All=true

DATABUFF.Create("Buff2");
UnsignedS1D dataUnsignedW(2, 5);
DATABUFF.Write("Buff2", dataUnsignedW);
bufNames = DATABUFF.GetNames(false); //bufNames will only contain Buff2 because Buff1 is not in context
bufNames = DATABUFF.GetNames(true); //bufNames will contain both Buff1 and Buff2
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    */
    static StringS1D GetNames(const BoolS &All=false);
    /**
    @par Synopsis

    - DATABUFF.SetAttribute(BufName, AttributeName, AttributeValue);

    @starttable 
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS BufName }
         @cell{ I }
         @cell{ A non-empty, non UTL_VOID string }
      @endrow
      @startrow
         @cell{ StringS AttributeName }
         @cell{ I }
         @cell{ A string representing attribute name (key)}
      @endrow
      @startrow
         @cell{ StringS AttributeValue }
         @cell{ I }
         @cell{ A string representing attribute value }
      @endrow
    @endtable
    
    @par Description
    
    Creates an attribute for NamedBuffer with BufName with AttributeName as the name (key) and AttributeValue as the value. The AttributeName can be the empty string or UTL_VOID, but the empty string and UTL_VOID will refer to the same attribute. The AttributeValue may be any string including the empty string or UTL_VOID.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BufName }
         @cell{ The name of the NamedBuffer for which to set the attribute }
      @endrow
      @startrow
         @cell{ AttributeName }
         @cell{ The name of the attribute to set }
      @endrow
      @startrow
         @cell{ AttributeValue }
         @cell{ The value corresponding to the AttributeName }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    
    @par Examples
    
    @code
//Set attribute with name MyAt with value MyVal for MyBuf which did not exist before.
DATABUFF.SetAttribute("MyBuf", "MyAt", "MyVal");
StringS atVal(DATABUFF.GetAttribute("MyBuf", "MyAt")); //atVal contains MyVal

DATABUFF.SetAttribute("MyBuf", UTL_VOID, "MyVal1"); //UTL_VOID is a valid AttributeName
atVal = DATABUFF.GetAttribute("MyBuf", UTL_VOID); //atVal contains MyVal1
DATABUFF.SetAttribute("MyBuf", "", "MyVal2"); //UTL_VOID is a valid AttributeName
atVal = DATABUFF.GetAttribute("MyBuf", UTL_VOID); //atVal contains MyVal2 because UTL_VOID and "" are treated the same

//Set multiple attributes for existing buffer.
DATABUFF.Create("Buff");
DATABUFF.SetAttribute("Buff", "AtName", "AtVal");
atVal = DATABUFF.GetAttribute("Buff", "AtName")); //atVal contains AtVal
DATABUFF.SetAttribute("Buff", "AtName2", "AtVal2"); //set a second attribute for same buff name
atVal = DATABUFF.GetAttribute("Buff", "AtName2"); //atVal conntains AtVal2
DATABUFF.SetAttribute("Buff", "AtName2", "AtValOverwrite"); //overwrite attribute value for existing attr name
atVal = DATABUFF.GetAttribute("Buff", "AtName2")); //atVal contains "AtValOverwrite"
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.

    @note If BufName does not exist before calling DATABUFF.SetAttribute(), it will be automatically created.
    */
    static void SetAttribute(const StringS &BufName, const StringS &AttributeName, const StringS &AttributeValue);
    /**
    @par Synopsis

    - DATABUFF.GetAttribute(BufName, AttributeName);

    @starttable 
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS BufName }
         @cell{ I }
         @cell{ A non-empty, non UTL_VOID string }
      @endrow
      @startrow
         @cell{ StringS AttributeName }
         @cell{ I }
         @cell{ A string representing attribute name (key)}
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ String with AttributeValue associated with AttributeName }
      @endrow
    @endtable
    
    @par Description
    
    Returns the attribute value corresponding to AttributeName for NamedBuffer with BufName if the attribute exists. If the attribute does not exist, the empty string is returned.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BufName }
         @cell{ The name of the NamedBuffer for which to get the attribute }
      @endrow
      @startrow
         @cell{ AttributeName }
         @cell{ The name of the attribute to retrieve value }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Attribute value associated with AttributeName for NamedBuffer BufName }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    
    @par Examples
    
    @code
//Set attribute with name MyAt with value MyVal for MyBuf which did not exist before.
DATABUFF.SetAttribute("MyBuf", "MyAt", "MyVal");
StringS atVal(DATABUFF.GetAttribute("MyBuf", "MyAt")); //atVal contains MyVal

DATABUFF.SetAttribute("MyBuf", UTL_VOID, "MyVal1"); //UTL_VOID is a valid AttributeName
atVal = DATABUFF.GetAttribute("MyBuf", UTL_VOID); //atVal contains MyVal1
DATABUFF.SetAttribute("MyBuf", "", "MyVal2"); //UTL_VOID is a valid AttributeName
atVal = DATABUFF.GetAttribute("MyBuf", UTL_VOID); //atVal contains MyVal2 because UTL_VOID and "" are treated the same

//Set multiple attributes for existing buffer.
DATABUFF.Create("Buff");
DATABUFF.SetAttribute("Buff", "AtName", "AtVal");
atVal = DATABUFF.GetAttribute("Buff", "AtName")); //atVal contains AtVal
DATABUFF.SetAttribute("Buff", "AtName2", "AtVal2"); //set a second attribute for same buff name
atVal = DATABUFF.GetAttribute("Buff", "AtName2"); //atVal conntains AtVal2
DATABUFF.SetAttribute("Buff", "AtName2", "AtValOverwrite"); //overwrite attribute value for existing attr name
atVal = DATABUFF.GetAttribute("Buff", "AtName2")); //atVal contains "AtValOverwrite"

DATABUFF.GetAttribute("BuffName", "NonExistentAttr"); //returns empty string
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - SetAttribute() - Sets attribute for a NamedBuffer.
    */
    static StringS GetAttribute(const StringS &BufName, const StringS &AttributeName);
    /**
    @par Synopsis

    - DATABUFF.AssignExecObject(BufName, ExecObjName, ExecMode);

    @starttable 
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS BufName }
         @cell{ I }
         @cell{ A non-empty, non UTL_VOID string }
      @endrow
      @startrow
         @cell{ StringS ExecObjName }
         @cell{ I }
         @cell{ A string representing attribute name (key)}
      @endrow
      @startrow
         @cell{ DatabuffExecModeS ExecMode }
         @cell{ I }
         @stackcell4{ #DATABUFF_GLOBAL, #DATABUFF_PER_PIN,     
                      #DATABUFF_PER_SLICE, #DATABUFF_PER_PIN_AND_SLICE }     
      @endrow
    @endtable
    
    @par Description
    
    Assigns exec object with ExecObjName and mode ExecMode to NamedBuffer BufName. If the ExecMode is DATABUFF_GLOBAL, there is one exec object per buffer. For DATABUFF_PER_PIN, there is one exec object per pin.
    The exec modes DATABUFF_PER_SLICE and DATABUFF_PER_PIN_AND_SLICE are not supported at this time.

    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BufName }
         @cell{ The name of the NamedBuffer to assign exec object }
      @endrow
      @startrow
         @cell{ ExecObjName }
         @cell{ The name of the exec object to create }
      @endrow
      @startrow
         @cell{ ExecMode }
         @cell{ The mode for the exec object }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must exist as a known buffer before assigning an exec object.
    
    @par Errors

    - An attempt is made to pass a StringS for BufName that does not correspond to a known NamedBuffer.
    
    @par Examples
    
    @code
//Assign exec object with global mode
DATABUFF.Create("I32Buff", DATABUFF_INT_32_DATA);
DATABUFF.Write("I32Buff", IntS1D(5,3));
DATABUFF.AssignExecObject("I32Buff", "IExec", DATABUFF_GLOBAL);

//Assign exec object with per pin mode
PinM capturePin;
FloatM1D markerSpectrum;
DATABUFF.Create("MarkerBuff", DATABUFF_DOUBLE_DATA);
DATABUFF.Write("MarkerBuff", capturePin, markerSpectrum);
DATABUFF.AssignExecObject("MarkerBuff", "SpectrumName", DATABUFF_PER_PIN);
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    - GetAssignedExecObject() - Gets name of assigned exec object (not implemented yet)
    */
    static void AssignExecObject(const StringS &BufName, const StringS &ExecObjName, const DatabuffExecModeS &ExecMode);
    /**
    @par Synopsis

    - DATABUFF.GetAssignedExecObject(BufName);

    @starttable 
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS BufName }
         @cell{ I }
         @cell{ A string }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ String with name of assigned exec object }
      @endrow
    @endtable
    
    @par Description
    
    Returns string corresponding to the assigned exec object for BufName. This is not implemented at this time.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BufName }
         @cell{ Name of buffer from which to get assigned exec object }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Name of assigned exec object }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors
    
    None.
    
    @par Examples
    Not implemented at this time.

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    - AssignExecObject() - Assigns exec object to NamedBuffer
    */
    static StringS GetAssignedExecObject(const StringS &BufName); //TODO not implemented yet at DataBuffer API level

    //Global control
    /**
    @par Synopsis

    - DATABUFF.IsDataComplete(BufName);
    - DATABUFF.IsDataComplete(BufName, Pin);
    - DATABUFF.IsDataComplete(BufName, Pins);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A string}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ A list of pins}
        @cell{ X }        
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ True if data is complete and available, false otherwise }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Returns true if data in the NamedBuffer is complete and available. If pins are provided, all pins are checked for data. Returns false if data is not complete or available or BufName is invalid.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BufName }
         @cell{ Name of buffer to check if data is complete }
      @endrow
      @startrow
         @cell{ Pin }
         @cell{ A pin for which to check if data is complete }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ A list of pins for which to check if data is complete }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BoolS, BoolM, or BoolM1D indicating whether data is complete }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors
    
    None.
    
    @par Examples
      @code
//Global buffer
DATABUFF.Create("BuffWithData");
IntS1D intData(3, 2);
DATABUFF.Write("BuffWithData", intData);
bool isDataComplete(DATABUFF.IsDataComplete("BuffWithData")); //true. after write, data is complete

DATABUFF.Create("EmptyBuff");
isDataComplete = DATABUFF.IsDataComplete("EmptyBuff"); //false. empty buff does not have data complete

//Write to each pin one at a time
//allDigPins contains {Dig_EvenA, Dig_EvenB, Dig_OddA, Dig_OddB}
const UTL::PinML allDigPins("Dig");
BoolM isDataComplete;
for (int pdx(0), pLen(allDigPins.GetNumPins()); pdx < pLen; ++pdx) {
    DATABUFF.Write("BufPinMInt", allDigPins[pdx], IntM1D(3, pdx+1)); //write to pin
    isDataComplete = DATABUFF.IsDataComplete("BufPinMInt", allDigPins[pdx])); //IsDataComplete returns true for written pin
    for (int odx(pdx+1), oLen(allDigPins.GetNumPins()); odx < oLen; ++odx) {
        isDataComplete = DATABUFF.IsDataComplete("BufPinMInt", allDigPins[odx])); //other pins return IsDataComplete = false
    }
}

//Write to all pins at the same time
IntM2D dataM2D;
DATABUFF.Write("BufPinMLInt", allDigPins, dataM2D);
DATABUFF.IsDataComplete("BufPinMLInt", allDigPins); //returns true for all pins
      @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.

    @note DATABUFF.IsDataComplete returns false for any pin(s) provided with an invalid BufName.
    */
    static BoolS IsDataComplete(const StringS &BufName);
    
    /** See @ref IsDataComplete() */
    static BoolM IsDataComplete(const StringS &BufName, const PinM &Pin);
    /** See @ref IsDataComplete() */
    static BoolM1D IsDataComplete(const StringS &BufName, const PinML &Pins);

    /**
    @par Synopsis

    - DATABUFF.WaitForData(BufName, Timeout, Size);
    - DATABUFF.WaitForData(BufName, Pin, Timeout, Size);
    - DATABUFF.WaitForData(BufName, Pins, Timeout, Size);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A string}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ A list of pins}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ FloatS Timeout }
        @cell{ I }
        @cell{ A float value }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ UnsignedS Size }
        @cell{ I }
        @cell{ An unsigned value for number of samples to wait for }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ UnsignedS1D Size }
        @cell{ I }
        @cell{ An unsigned array with number of samples to wait for }
        @cell{ X }        
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedS }
        @cell{ O }
        @cell{ An unsigned value with actual number of samples }
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM }
        @cell{ O }
        @cell{ Actual number of samples }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ UnsignedM1D }
        @cell{ O }
        @cell{ Actual number of samples }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Waits for Size number of samples to be available or Timeout is encountered. If Size is UTL_VOID, this waits for the whole buffer to be available.
    The actual number of samples is returned, whether the Timeout is encountered or not. If Pin or Pins are provided, WaitForData waits for all specified pins to get data.
    WaitForData returns 0 if the BufName is invalid.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to wait for data }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Pin to wait for data }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ All pins to wait for data }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ UnsignedS, UnsignedM, or UnsignedM1D containing number of samples }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors

    None.
    
    @par Examples
      @code
//Global buffer
DATABUFF.Create("BuffWithData");
IntS1D intData(3, 2);
DATABUFF.Write("BuffWithData", intData);
UnsignedS samples(DATABUFF.WaitForData("BuffWithData")); //returns 3

//Single pin
UnsignedM resultSize(DATABUFF.WaitForData(buffName, capturePin, dataTimeout));

//Multiple pins
UnsignedM1D countM1D(DATABUFF.WaitForData(buffName, pinML, 1.0));
      @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    */
    static UnsignedS WaitForData(const StringS &BufName, const FloatS &Timeout, const UnsignedS &Size = UTL_VOID);
    /** See @ref WaitForData() */
    static UnsignedM WaitForData(const StringS &BufName, const PinM &Pin, const FloatS &Timeout, const UnsignedS &Size = UTL_VOID);
    /** See @ref WaitForData() */
    static UnsignedM1D WaitForData(const StringS &BufName, const PinML &Pins, const FloatS &Timeout, const UnsignedS1D &Size = UTL_VOID);

    /**
    @par Synopsis

    - DATABUFF.GetDataType(BufName);
    - DATABUFF.GetDataType(BufName, Pin);
    - DATABUFF.GetDataType(BufName, Pins);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A string}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ A list of pins}
        @cell{ X }        
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DatabuffDataTypeS }
        @cell{ O }
        @stackcell10{ #DATABUFF_NON_DATA, #DATABUFF_DOUBLE_DATA,     
                      #DATABUFF_INT_64_DATA, #DATABUFF_INT_32_DATA,     
                      #DATABUFF_INT_16_DATA, #DATABUFF_INT_8_DATA,      
                      #DATABUFF_UNSIGNED_64_DATA, #DATABUFF_UNSIGNED_32_DATA,
                      #DATABUFF_UNSIGNED_16_DATA, #DATABUFF_UNSIGNED_8_DATA }
        @emptycell
      @endrow
      @startrow
        @cell{ DatabuffDataTypeM }
        @cell{ O }
        @cell{ Data type for buffer corresponding to PinM }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ DatabuffDataTypeM1D }
        @cell{ O }
        @cell{ Data type for buffers corresponding to PinML }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Returns data type for NamedBuffer BufName. Returns DATABUFF_NON_DATA if the NamedBuffer BufName has no data or is invalid.
    If PinM or PinML are provided, the data type is provided as DatabuffDataTypeM and DatabuffDataTypeM1D respectively.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer get data type for }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Pin to get data type for }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ All pins to get data type for }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ DatabuffDataTypeS, DatabuffDataTypeM, or DatabuffDataTypeM1D containing data type of buffer BufName }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors

    None.
    
    @par Examples
      @code
//Write to buffer and data type is filled in automatically
DatabuffDataTypeS dataType;
DATABUFF.Write("BuffDataI", IntS1D(5,1));
dataType = DATABUFF.GetDataType("BuffDataI"); //returns DATABUFF_INT32_DATA
DATABUFF.Write("BuffDataF", FloatS1D(3,1.5));
dataType = DATABUFF.GetDataType("BuffDataF"); //returns DATABUFF_DOUBLE_DATA
DATABUFF.Write("BuffDataU", UnsignedS1D(4,2));
dataType = DATABUFF.GetDataType("BuffDataU"); //returns DATABUFF_UNSIGNED_32_DATA

//Create buffer of a specific type
DATABUFF.Create("BuffDataI16", DATABUFF_INT_16_DATA);
dataType = DATABUFF.GetDataType("BuffDataI16"); //returns DATABUFF_INT_16_DATA
      @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    */
    static DatabuffDataTypeS GetDataType(const StringS &BufName);
    /** See @ref GetDataType() */
    static DatabuffDataTypeM GetDataType(const StringS &BufName, const PinM &Pin); //should not be needed, but data type can change for each allocation on a per pin basis with current implementation. TODO
    /** See @ref GetDataType() */
    static DatabuffDataTypeM1D GetDataType(const StringS &BufName, const PinML &Pins); //should not be needed, but data type can change for each allocation on a per pin basis with current implementation. TODO

    /**
    @par Synopsis

    - DATABUFF.GetDataSize(BufName);
    - DATABUFF.GetDataSize(BufName, Pin);
    - DATABUFF.GetDataSize(BufName, Pins);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A string}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ A list of pins}
        @cell{ X }        
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedS }
        @cell{ O }
        @cell{ Number of elements in buffer }
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM }
        @cell{ O }
        @cell{ Number of elements in buffer for PinM }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ UnsignedM1D }
        @cell{ O }
        @cell{ Number of elements in buffer for PinML }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Returns number of elements in NamedBuffer BufName. Returns 0 if the NamedBuffer BufName has no data or is invalid.
    If PinM or PinML are provided, the data size is provided as UnsignedM and UnsignedM1D respectively.
    If the NamedBuffer is created with type DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_INT_64_DATA, the data must be packed into 32-bit chunks so it can be passed to Write in an IntS1D which contains 32-bit integers.
    If the NamedBuffer is created with type DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA, DATABUFF_UNSIGNED_64_DATA, the data must be packed into 32-bit chunks so it can be passed to Write in an UnsignedS1D which contains 32-bit unsigned integers.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer get data size for }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Pin to get data size for }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ All pins to get data size for }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ UnsignedS, UnsignedM, or UnsignedM1D containing data size }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors

    None.
    
    @par Examples
      @code
//Global version
UnsignedS dataSize;
DATABUFF.Create("MyBuf");
DATABUFF.Write("MyBuf", IntS1D(5,1));
dataSize = DATABUFF.GetDataSize("MyBuf"); //returns 5
DATABUFF.Write("BuffDataI", IntS1D(5,1));

DATABUFF.Create("Int16Buff", DATABUFF_INT_16_DATA);
int int16W[] = {0x43214567, 0x28760923}; //pack data so there are two 16-bit ints in each 32-bit int
IntS1D int16WData(int16W); //store in IntS1D
DATABUFF.Write("Int16Buff", int16WData);
UnsignedS dataSize(DATABUFF.GetDataSize("Int16Buff")); //returns 4

DATABUFF.Create("Unsigned64Buff", DATABUFF_UNSIGNED_64_DATA);
unsigned int unsigned64W[] = {0x87654321, 0x45678901, 0x98765432, 0x09234567}; //Two 64-bit unsigned packed as four 32-bit unsigned
UnsignedS1D unsigned64WData(unsigned64W); //store in UnsignedS1D
DATABUFF.Write("Unsigned64Buff", unsigned64WData);
UnsignedS dataSize(DATABUFF.GetDataSize("Unsigned64Buff")); //returns 2

//PinM version
UnsignedM dataSizeM;
FloatM1D floatM1DOrig(2, 3.3);
FloatM1D floatM1DNew(4, 5.5);
dataSizeM = DATABUFF.Write("BufFloat", Dig_OddA, floatM1DOrig);
DATABUFF.GetDataSize("BufFloat", Dig_OddA); //returns floatM1DOrig.GetSize()
DATABUFF.Write("BufFloat", Dig_OddA, floatM1DNew);
dataSizeM = DATABUFF.GetDataSize("BufFloat", Dig_OddA); //returns floadM1DNew.GetSize()

//PinML version
UnsignedM1D dataSizeM1D;
IntM2D intM2DOrig(numDigPins, 2, -3);
DATABUFF.Write("BufInt", allDigPins, intM2DOrig);
dataSizeM1D = DATABUFF.GetDataSize("BufInt", allDigPins)); //returns UnsignedM1D(allDigPins.GetNumPins(),2)


DATABUFF.Create("MyBufInt8PinML");
int int8W[] = {0x43459809, 0x12345678}; //four 8-bit ints packed into one 32-bit int
IntM2D int8WData(numAllDigPins, 8);

for (int pdx(0), len(int8WData.GetSize(2)); pdx < len; ++pdx)
    for (int idx(0), len(int8WData.GetSize(1)); idx < len; ++idx)
        int8WData.SetValue(pdx, idx, int8W[idx]); //set int8WData to write

DATABUFF.Write("MyBufInt8PinML", allDigPins, int8WData);
dataSizeM1D = DATABUFF.GetDataSize("MyBufInt8PinML", allDigPins); //returns UnsignedM1D(allDigPins.GetNumPins(), 8)
      @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    */
    static UnsignedS GetDataSize(const StringS &BufName);
    /** See @ref GetDataSize() */
    static UnsignedM GetDataSize(const StringS &BufName, const PinM &Pin);
    /** See @ref GetDataSize() */
    static UnsignedM1D GetDataSize(const StringS &BufName, const PinML &Pins);

    /**
    @par Synopsis

    - DATABUFF.ContainsPin(BufName, Pin);
    - DATABUFF.ContainsPin(BufName, Pins);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A string}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin}
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ A list of pins}
        @cell{ X }        
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM }
        @cell{ O }
        @cell{ True if BufName contains Pin, false otherwise }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if BufName contains PinML, false otherwise }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Determines whether a given Pin or Pins is part of NamedBuffer BufName. If the BufName is the empty string or UTL_VOID, false is returned.
    If the BufName is a non-empty, non UTL_VOID string that does not correspond to an existing buffer, an error is thrown.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to check }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Pin to check if contained in BufName }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ All pins to check if contained in BufName }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ BoolM or BoolM1D containing whether Pin or Pins is part of NamedBuffer BufName }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.

    @par Examples
      @code
//Write to odd pins and call ContainsPin (Dig_Odd contains Dig_OddA and Dig_OddB)
IntM2D intM2DDigOdd;
BoolM containsPinM;
BoolM1D containsPinML
DATABUFF.Create("BufDigOddInt");
DATABUFF.Write("BufDigOddInt", Dig_Odd, intM2DDigOdd); //write to all odd pins

//PinM version
containsPinM = DATABUFF.ContainsPin("BufDigOddInt", Dig_OddA)); //returns true
containsPinM = DATABUFF.ContainsPin("BufDigOddInt", Dig_EvenA)); //returns false

//PinML version
containsPinML = DATABUFF.ContainsPin("BufDigOddInt", Dig_Odd)); //returns true
containsPinML = DATABUFF.ContainsPin("BufDigOddInt", Dig_Even)); //returns false
      @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    */
    static BoolM ContainsPin(const StringS &BufName, const PinM &Pin);
    /** See @ref ContainsPin() */
    static BoolM1D ContainsPin(const StringS &BufName, const PinML &Pins);

    /**
    @par Synopsis

    - DATABUFF.GetPins(BufName);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A string}
        @cell{ X }        
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS1D }
        @cell{ O }
        @cell{ List of strings with pin names }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Returns a list of strings containing the pin names associated with NamedBuffer BufName.
    The empty string is included in the list of pins to represent global buffers.
    If UTL_VOID is passed for the BufName (default), the returned list will contain the names of all available pins.
    If a non UTL_VOID BufName is provided which does not correspond to an existing buffer, an error is thrown.
    Note that RedDragon includes WDSP as its capture hardware, so WDSP pins are also supported.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to check }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ List of pin names associated with NamedBuffer BufName. If BufName is UTL_VOID, a list of all available pins is returned. }
      @endrow
    @endtable
    
    @par Restrictions
    
    None.
    
    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.

    @par Examples
      @code
//Write to Dig_Odd which contains Dig_OddA and Dig_OddB. No global buffer
IntM2D data(Dig_Odd.GetNumPins(), 3, 4);
DATABUFF.Create("BufDigOddInt");
DATABUFF.Write("BufDigOddInt", Dig_Odd, data); //write to all odd pins
StringS1D pinNames(DATABUFF.GetPins("BufDigOddInt")); returns {"Dig_OddA", "Dig_OddB"}

//Get pin names with BufName=UTL_VOID default. Note empty string for global buff
StringS1D pinNames(DATABUFF.GetPins()); //for WDSP returns {"", "Dig_EvenA", "Dig_EvenB", "Dig_OddA", "Dig_OddB"}
      @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    */
    static StringS1D GetPins(const StringS &BufName = UTL_VOID);
  /** @} */   

/** @addtogroup DATABUFF_READ_WRITE
    @{
    */
    //Write/Read Data
    /**
    @par Synopsis

    - DATABUFF.Write(BufName, Data);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A non-empty, non UTL_VOID string }
      @endrow
      @startrow
        @cell{ FloatS1D Data }
        @cell{ I }
        @cell{ Array of float to write }
      @endrow
      @startrow
        @cell{ IntS1D Data }
        @cell{ I }
        @cell{ Array of int to write }
      @endrow
      @startrow
        @cell{ UnsignedS1D Data }
        @cell{ I }
        @cell{ Array of unsigned to write }
      @endrow
    @endtable
    
    @par Description
    
    Writes data into NamedBuffer BufName. The buffer is (re)sized to the written data size.
    Throws an error if BufName is the empty string or UTL_VOID.

    For a global buffer, data can be of type FloatS1D, IntS1D, or UnsignedS1D.
    - If the NamedBuffer is created with type DATABUFF_DOUBLE_DATA, DATABUFF_INT_32_DATA, or DATABUFF_UNSIGNED_32_DATA, each element in the array FloatS1D, IntS1D, or UnsignedS1D will correspond to one element of the NamedBuffer.
    - If the NamedBuffer is created with type DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_INT_64_DATA, the data must be packed into 32-bit chunks so it can be passed to Write in an IntS1D which contains 32-bit integers.
    - If the NamedBuffer is created with type DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA, DATABUFF_UNSIGNED_64_DATA, the data must be packed into 32-bit chunks so it can be passed to Write in an UnsignedS1D which contains 32-bit unsigned integers.

    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to write }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Data to write to the buffer }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors
    
    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    
    @par Examples
    
    @code
//Global buffers
DATABUFF.Create("DoubleBuff", DATABUFF_DOUBLE_DATA);
DATABUFF.Write("DoubleBuff", FloatS1D(10, 1.2));

DATABUFF.Create("Int16Buff", DATABUFF_INT_16_DATA);
int int16W[] = {0x43214567, 0x28760923}; //pack data so there are two 16-bit ints in each 32-bit int
IntS1D int16WData(int16W); //store in IntS1D
DATABUFF.Write("Int16Buff", int16WData);
UnsignedS dataSize(DATABUFF.GetDataSize("Int16Buff")); //returns 4

DATABUFF.Create("Unsigned64Buff", DATABUFF_UNSIGNED_64_DATA);
unsigned int unsigned64W[] = {0x87654321, 0x45678901, 0x98765432, 0x09234567}; //Two 64-bit unsigned packed as four 32-bit unsigned
UnsignedS1D unsigned64WData(unsigned64W); //store in UnsignedS1D
DATABUFF.Write("Unsigned64Buff", unsigned64WData);
UnsignedS dataSize(DATABUFF.GetDataSize("Unsigned64Buff")); //returns 2
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    - Read() - Reads data from NamedBuffer.

    @note It is recommended but not required to call DATABUFF.Create() before calling DATABUFF.Write() or DATABUFF.Read().
    DATABUFF.Create() allows the user to specify the data type which is fixed after being set.
    If DATABUFF.Write() or DATABUFF.Read() is called without a prior call to create, the buffer will be created if it does
    not already exist.

    */
    static void Write(const StringS &BufName, const FloatS1D &Data);
    /**
    @par Synopsis

    - DATABUFF.Write(BufName, Pin, Data);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A non-empty, non UTL_VOID string }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Any pin }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ FloatM1D Data }
        @cell{ I }
        @cell{ Array of float to write }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ IntM1D Data }
        @cell{ I }
        @cell{ Array of int to write }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ UnsignedM1D Data }
        @cell{ I }
        @cell{ Array of unsigned to write }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Writes data into NamedBuffer BufName. The buffer is (re)sized to the written data size.
    Throws an error if BufName is the empty string or UTL_VOID.

    If a single Pin is provided, the data can be of type FloatM1D, IntM1D, or UnsignedM1D.
    - If the NamedBuffer is created with type DATABUFF_DOUBLE_DATA, DATABUFF_INT_32_DATA, or DATABUFF_UNSIGNED_32_DATA, each element in the array FloatM1D, IntM1D, or UnsignedM1D will correspond to one element of the NamedBuffer.
    - If the NamedBuffer is created with type DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_INT_64_DATA, the data must be packed into 32-bit chunks so it can be passed to Write in an IntM1D which contains 32-bit integers.
    - If the NamedBuffer is created with type DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA, DATABUFF_UNSIGNED_64_DATA, the data must be packed into 32-bit chunks so it can be passed to Write in an UnsignedM1D which contains 32-bit unsigned integers.
    
    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to write }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Data to write to the buffer }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Pin associated with NamedBuffer BufName }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors
    
    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    
    @par Examples
    
    @code
//Buffers with Pin
DATABUFF.Write("MyBufIntPinM", Dig_OddA, IntM1D(3, -4));
IntM1D rDataIntM1D;
DATABUFF.Read("MyBufIntPinM", Dig_OddA, rDataIntM1D); //rDataIntM1D contains IntM1D(3, -4)
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    - Read() - Reads data from NamedBuffer.

    @note It is recommended but not required to call DATABUFF.Create() before calling DATABUFF.Write() or DATABUFF.Read().
    DATABUFF.Create() allows the user to specify the data type which is fixed after being set.
    If DATABUFF.Write() or DATABUFF.Read() is called without a prior call to create, the buffer will be created if it does
    not already exist.

    */
    static void Write(const StringS &BufName, const PinM &Pin, const FloatM1D &Data);
    /**
    @par Synopsis

    - DATABUFF.Write(BufName, Pins, Data);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A non-empty, non UTL_VOID string }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ List of pins }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ FloatM2D Data }
        @cell{ I }
        @cell{ Array of float to write }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ IntM2D Data }
        @cell{ I }
        @cell{ Array of int to write }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ UnsignedS2D Data }
        @cell{ I }
        @cell{ Array of unsigned to write }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Writes data into NamedBuffer BufName. The buffer is (re)sized to the written data size.
    Throws an error if BufName is the empty string or UTL_VOID.

    If multiple Pins are provided, the data can be of type FloatM2D, IntM2D, or UnsignedM2D.
    - If the NamedBuffer is created with type DATABUFF_DOUBLE_DATA, DATABUFF_INT_32_DATA, or DATABUFF_UNSIGNED_32_DATA, each element in the array FloatM2D, IntM2D, or UnsignedM2D will correspond to one element of the NamedBuffer.
    - If the NamedBuffer is created with type DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_INT_64_DATA, the data must be packed into 32-bit chunks so it can be passed to Write in an IntM2D which contains 32-bit integers.
    - If the NamedBuffer is created with type DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA, DATABUFF_UNSIGNED_64_DATA, the data must be packed into 32-bit chunks so it can be passed to Write in an UnsignedM2D which contains 32-bit unsigned integers.

    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to write }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Data to write to the buffer }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Pins associated with NamedBuffer BufName }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors
    
    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass Data with second dimension not equal to the number of Pins for the PinML version.
    
    @par Examples
    
    @code
//Buffers with Pins
DATABUFF.Create("MyBufInt8PinML");
int int8W[] = {0x43459809}; //four 8-bit ints packed into one 32-bit int
IntM2D int8WData(numAllDigPins, 4);

for (int pdx(0), len(int8WData.GetSize(2)); pdx < len; ++pdx)
    for (int idx(0), len(int8WData.GetSize(1)); idx < len; ++idx)
        int8WData.SetValue(pdx, idx, int8W[idx]); //set int8WData to write

DATABUFF.Write("MyBufInt8PinML", allDigPins, int8WData);
IntM2D int8RData(numAllDigPins, 4);
DATABUFF.Read("MyBufInt8PinML", allDigPins, int8RData);
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.
    - Read() - Reads data from NamedBuffer.

    @note It is recommended but not required to call DATABUFF.Create() before calling DATABUFF.Write() or DATABUFF.Read().
    DATABUFF.Create() allows the user to specify the data type which is fixed after being set.
    If DATABUFF.Write() or DATABUFF.Read() is called without a prior call to create, the buffer will be created if it does
    not already exist.

    */
    static void Write(const StringS &BufName, const PinML &Pins, const FloatM2D &Data);

    /** See @ref Write() */
    static void Write(const StringS &BufName, const IntS1D &Data);
    /** See @ref Write() */
    static void Write(const StringS &BufName, const PinM &Pin, const IntM1D &Data);
    /** See @ref Write() */
    static void Write(const StringS &BufName, const PinML &Pins, const IntM2D &Data);

    /** See @ref Write() */
    static void Write(const StringS &BufName, const UnsignedS1D &Data);
    /** See @ref Write() */
    static void Write(const StringS &BufName, const PinM &Pin, const UnsignedM1D &Data);
    /** See @ref Write() */
    static void Write(const StringS &BufName, const PinML &Pins, const UnsignedM2D &Data);

    /**
    @par Synopsis

    - DATABUFF.Read(BufName, Data);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A non-empty, non UTL_VOID string }
      @endrow
      @startrow
        @cell{ FloatS1D Data }
        @cell{ O }
        @cell{ Array of float destination for read }
      @endrow
      @startrow
        @cell{ IntS1D Data }
        @cell{ O }
        @cell{ Array of int destination for read }
      @endrow
      @startrow
        @cell{ UnsignedS1D Data }
        @cell{ O }
        @cell{ Array of unsigned destination for read }
      @endrow
    @endtable
    
    @par Description
    
    Reads data from NamedBuffer BufName. The type of the destination array Data must be the same as the type of the NamedBuffer BufName.
    Throws an error if BufName is the empty string or UTL_VOID.
    If the destination array is smaller than the data in the buffer, the destination will be resized to the size of the data being copied.
    If the destination array is larger than the data in the buffer, the extra spaces will be filled with UTL_FAIL_VALUE for DATABUFF_DOUBLE_DATA, -1 for signed ints, and 4294967295 for unsigned ints (largest possible 32-bit unsigned int).
    If the destination array is the same size as the data in the buffer, the data will simply be copied as is.

    For a global buffer, data can be of type FloatS1D, IntS1D, or UnsignedS1D.
    - If the NamedBuffer is created with type DATABUFF_DOUBLE_DATA, DATABUFF_INT_32_DATA, or DATABUFF_UNSIGNED_32_DATA, each element in the buffer will be copied to the array FloatS1D, IntS1D, or UnsignedS1D.
    - If the NamedBuffer is created with type DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_INT_64_DATA, the data is processed assuming it is packed into 32-bit chunks.
    - If the NamedBuffer is created with type DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA, DATABUFF_UNSIGNED_64_DATA, the data is processed assuming it is packed into 32-bit chunks.

    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to write }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Data to write to the buffer }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors
    
    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    
    @par Examples
    
    @code
//Global buffers
//Result initially empty
DATABUFF.Create("DoubleBuff", DATABUFF_DOUBLE_DATA);
DATABUFF.Write("DoubleBuff", FloatS1D(10, 1.2));
FloatS1D floatRData; //initially empty, will be resized to size of data written
DATABUFF.Read("DoubleBuff", floatRData); //floatRData will contain FloatS1D(10, 1.2)

//Result too small
DATABUFF.Create("Int16Buff", DATABUFF_INT_16_DATA);
int int16W[] = {0x43214567, 0x28760923}; //pack data so there are two 16-bit ints in each 32-bit int
IntS1D int16WData(int16W); //store in IntS1D
DATABUFF.Write("Int16Buff", int16WData);
IntS1D int16RData(1); //This array is too small because we need to store 4 16-bit ints
DATABUFF.Read("Int16Buff", int16RData); //int16RData will be resized to fit 4 16-bit ints

//Result too large for read
DATABUFF.Create("Unsigned64Buff", DATABUFF_UNSIGNED_64_DATA);
unsigned int unsigned64W[] = {0x87654321, 0x45678901, 0x98765432, 0x09234567}; //Two 64-bit unsigned packed as four 32-bit unsigned
UnsignedS1D unsigned64WData(unsigned64W); //store in UnsignedS1D
DATABUFF.Write("Unsigned64Buff", unsigned64WData);
UnsignedS1D unsigned64RData(6); //This array is larger than the data written to the buffer
DATABUFF.Read("Unsigned64Buff", unsigned64RData); //unsigned64RData will not be resized. The extra 2 unsigned values will be filled with 4294967295
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.

    @note It is recommended but not required to call DATABUFF.Create() before calling DATABUFF.Write() or DATABUFF.Read().
    This is because DATABUFF.Create() allows the user to specify the data type which is fixed after being set.
    If DATABUFF.Write() or DATABUFF.Read() is called without a prior call to create, the buffer will be created if it does
    not already exist.

    */
    static void Read(const StringS &BufName, FloatS1D &Data);
    /**
    @par Synopsis

    - DATABUFF.Read(BufName, Pin, Data);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A non-empty, non UTL_VOID string }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Any pin }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ FloatM1D Data }
        @cell{ O }
        @cell{ Array of float destination for read }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ IntM1D Data }
        @cell{ O }
        @cell{ Array of int destination for read }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ UnsignedM1D Data }
        @cell{ O }
        @cell{ Array of unsigned destination for read }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Reads data from NamedBuffer BufName. The type of the destination array Data must be the same as the type of the NamedBuffer BufName.
    Throws an error if BufName is the empty string or UTL_VOID.
    If the destination array is smaller than the data in the buffer, the destination will be resized to the size of the data being copied.
    If the destination array is larger than the data in the buffer, the extra spaces will be filled with UTL_FAIL_VALUE for DATABUFF_DOUBLE_DATA, -1 for signed ints, and 4294967295 for unsigned ints (largest possible 32-bit unsigned int).
    If the destination array is the same size as the data in the buffer, the data will simply be copied as is.

    If a single Pin is provided, the data can be of type FloatM1D, IntM1D, or UnsignedM1D.
    - If the NamedBuffer is created with type DATABUFF_DOUBLE_DATA, DATABUFF_INT_32_DATA, or DATABUFF_UNSIGNED_32_DATA, each element in the buffer will be copied into the array FloatM1D, IntM1D, or UnsignedM1D.
    - If the NamedBuffer is created with type DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_INT_64_DATA, the data is processed assuming it is packed into 32-bit chunks.
    - If the NamedBuffer is created with type DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA, DATABUFF_UNSIGNED_64_DATA, the data is processed assuming it is packed into 32-bit chunks.

    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to write }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Data to write to the buffer }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Pin associated with NamedBuffer BufName }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors
    
    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    
    @par Examples
    
    @code
//Buffers with Pin
//Result initially empty (same as too small)
DATABUFF.Write("MyBufIntPinM", Dig_OddA, IntM1D(3, -4));
IntM1D rDataIntM1D; //array initially empty. will be resized when Read is called
DATABUFF.Read("MyBufIntPinM", Dig_OddA, rDataIntM1D); //rDataIntM1D contains IntM1D(3, -4)

//Result too large for read
DATABUFF.Write("MyBufFloatPinM", Dig_OddB, FloatM1D(3, -4));
FloatM1D rDataFloatM1D(1); //array too large by 1 element
DATABUFF.Read("MyBufFloatPinM", Dig_OddB, rDataFloatM1D); //rDataIntM1D contains {-4, -4, -4, UTL_FAIL_VALUE}
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.

    @note It is recommended but not required to call DATABUFF.Create() before calling DATABUFF.Write() or DATABUFF.Read().
    This is because DATABUFF.Create() allows the user to specify the data type which is fixed after being set.
    If DATABUFF.Write() or DATABUFF.Read() is called without a prior call to create, the buffer will be created if it does
    not already exist.

    */
    static void Read(const StringS &BufName, const PinM &Pin, FloatM1D &Data);
    /**
    @par Synopsis

    - DATABUFF.Read(BufName, Pins, Data);

    @starttable 
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRedDragon        
      @endrow
      @startrow
        @cell{ StringS BufName }
        @cell{ I }
        @cell{ A non-empty, non UTL_VOID string }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ List of pins }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ FloatM2D Data }
        @cell{ O }
        @cell{ Array of float destination for read }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ IntM2D Data }
        @cell{ O }
        @cell{ Array of int destination for read }
        @cell{ X }        
      @endrow
      @startrow
        @cell{ UnsignedS2D Data }
        @cell{ O }
        @cell{ Array of unsigned destination for read }
        @cell{ X }        
      @endrow
    @endtable
    
    @par Description
    
    Reads data from NamedBuffer BufName. The type of the destination array Data must be the same as the type of the NamedBuffer BufName.
    Throws an error if BufName is the empty string or UTL_VOID.
    If the destination array is smaller than the data in the buffer, the destination will be resized to the size of the data being copied.
    If the destination array is larger than the data in the buffer, the extra spaces will be filled with UTL_FAIL_VALUE for DATABUFF_DOUBLE_DATA, -1 for signed ints, and 4294967295 for unsigned ints (largest possible 32-bit unsigned int).
    If the destination array is the same size as the data in the buffer, the data will simply be copied as is.
    
    If multiple Pins are provided, the data can be of type FloatM2D, IntM2D, or UnsignedM2D.
    - If the NamedBuffer is created with type DATABUFF_DOUBLE_DATA, DATABUFF_INT_32_DATA, or DATABUFF_UNSIGNED_32_DATA, each element in the buffer will be copied into the array FloatM2D, IntM2D, or UnsignedM2D.
    - If the NamedBuffer is created with type DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_INT_64_DATA, the data is processed assuming it is packed into 32-bit chunks so it can be passed to Write in an IntM2D which contains 32-bit integers.
    - If the NamedBuffer is created with type DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA, DATABUFF_UNSIGNED_64_DATA, the data is processed assuming it is packed into 32-bit chunks.

    @starttable 
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ BufName }
        @cell{ Name of buffer to write }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Data to write to the buffer }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Pins associated with NamedBuffer BufName }
      @endrow
    @endtable
    
    @par Restrictions
    
    The BufName must not be the empty string or UTL_VOID.
    
    @par Errors
    
    - #ERR_INVALID_PARAMETER - An attempt is made to pass the empty string or UTL_VOID for BufName.
    
    @par Examples
    
    @code
//Buffers with Pins
//Result same size for read
DATABUFF.Create("MyBufIntPinML");
IntM2D intWData(numAllDigPins, 5, 6);
DATABUFF.Write("MyBufIntPinML", allDigPins, intWData);
IntM2D intRData(numDigPins, 5); //same size as written data, so it is copied without resizing
DATABUFF.Read("MyBufIntPinML", allDigPins, intRData); //intRData will have IntM2D(numAllDigPins, 5, 6)

//Result too large for read
DATABUFF.Create("MyBufInt8PinML");
int int8W[] = {0x43459809, 0x12345678}; //four 8-bit ints packed into one 32-bit int
IntM2D int8WData(numAllDigPins, 8);

for (int pdx(0), len(int8WData.GetSize(2)); pdx < len; ++pdx)
    for (int idx(0), len(int8WData.GetSize(1)); idx < len; ++idx)
        int8WData.SetValue(pdx, idx, int8W[idx]); //set int8WData to write

DATABUFF.Write("MyBufInt8PinML", allDigPins, int8WData);
IntM2D int8RData(numAllDigPins, 10); //too large
DATABUFF.Read("MyBufInt8PinML", allDigPins, int8RData);
//int8RData will have {0x43459809, 0x12345678, -1, -1}
    @endcode

    @par See Also
    - Create() - Creates a NamedBuffer.
    - Write() - Writes data into NamedBuffer.

    @note It is recommended but not required to call DATABUFF.Create() before calling DATABUFF.Write() or DATABUFF.Read().
    This is because DATABUFF.Create() allows the user to specify the data type which is fixed after being set.
    If DATABUFF.Write() or DATABUFF.Read() is called without a prior call to create, the buffer will be created if it does
    not already exist.

    */
    static void Read(const StringS &BufName, const PinML &Pins, FloatM2D &Data);

    /** See @ref Read() */
    static void Read(const StringS &BufName, IntS1D &Data);
    /** See @ref Read() */
    static void Read(const StringS &BufName, const PinM &Pin, IntM1D &Data);
    /** See @ref Read() */
    static void Read(const StringS &BufName, const PinML &Pins, IntM2D &Data);

    /** See @ref Read() */
    static void Read(const StringS &BufName, UnsignedS1D &Data);
    /** See @ref Read() */
    static void Read(const StringS &BufName, const PinM &Pin, UnsignedM1D &Data);
    /** See @ref Read() */
    static void Read(const StringS &BufName, const PinML &Pins, UnsignedM2D &Data);
  /** @} */   
  };

extern	UTL_DATABUFF DATABUFF;  /**< Instantiated class for @ref DATABUFFAPIs "DATABUFF.*" driver API calls */
  
} //namespace UTL

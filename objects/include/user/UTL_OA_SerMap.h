////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  SerMap.h
// Created: Monday. June 07, 2010
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2010/06/07       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "BasicVars.h"
#include "ObjectBase.h"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
namespace UTL
{
    /** @file
    @brief Defines @ref SERMAP "SerMap" Adapterboard Serialization Map object */
    /** @defgroup SERMAP Adapterboard Serialization Maps
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Adapterboard Serialization Map SerMap object is a reference to a 
    serialization map as programmed in the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_PackageTool">
    Package Tool</a>. In the PackageTool the
    user programs each serialization map cell to be a number, one of a continuous sequence from 1 to
    the end of the loop. In the user code, iteration through the map causes
    pins and sites to be enabled and disabled as set from the tables in the PackageTool.
    This feature allows iteration through sets of shared resources which
    can be different per adapterboard. For more information, see the help on 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_SerMap">
    Serialization Maps</a>.
     
    The SerMap
    object provides read-only access to the parameters of the SerMap object.
            
    @par Instantiation
    
    The SerMap object is a reference object. It is not possible to 
    create or delete SerMap objects. Please use the PackageTool
    to perform these operations.
    */
    /** @brief SerMap types */
    enum SERIALMAP_TYPE 
    {
        SER_MAP_UNDEFINED = -1,
        SER_MAP_SITES_ONLY = 0,     ///< only sites are enabled/disabled in iterated loop
        SER_MAP_PINS_AND_SITES,     ///< sites and pins are enabled/disabled in iterated loop
        SER_MAP_REFERENCE           ///< reference to a map via a PackageTool defined expression
    };

    typedef EnumS<SERIALMAP_TYPE>            SerMapTypeS;

    // STRUCT DECLARATIONS *******************************************************

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    /** @brief %Object used for Site and Pin Serialization, with SerMapIter iteration*/
    class SerMap : public Object
    {
        public:
            /**
            Constructor
            @par Synopsis
            
            - SerMap mySerMap();
            
            @par Description
                    
            The constructor allows creation of an uninitialized SerMap object.
                    
            @par Context
                    
            Not context dependent.
                    
            @par Restrictions
                    
            No restrictions apply.
            
            @par Errors
            
            No errors apply.
            
            @par Examples
            
            @code
SerMap myMap;
            @endcode
            @par See also
                    
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            SerMap();
                      /**
            @par Synopsis
            
            - SerMap mySerMap(Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS or char* Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The string initialization constructor is a convenient way to look up a Unison object by name.
            This service is functionally the same as the global GetObject function. If
            the Unison object is not found it will fault, forcing the developer to fix
            the situation.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison object to look up in the form of a StringS structured variable. }
              @endrow
            @endtable
            @par Context
                      
            Not context dependent.
            @par Restrictions
                      
            No restrictions apply.
            @par Errors
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            
            @par Examples
            
            @code
SerMap MyMap = "DualSiteBGA";
            @endcode
            @par See also
                    
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            - Find() - Find existing object by name.
            */
            SerMap(const StringS & name);
            /** See @ref SerMap(const StringS & name) */
            SerMap(const char * name);
            /** See @ref SerMap(const StringS & name) */
            SerMap(const SerMap &);
            /** See @ref SerMap() */
            explicit SerMap(const MagicVar &);
            /** See @ref SerMap(const StringS & name) */
            SerMap(const Object &);
            ~SerMap();
            /**
            @anchor SerMapOperEqualObj "Operator = (Object)"
            @par Synopsis
            
            - SerMap mySerMap = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ SerMap or Object reference }
                 @cell{ I }
                 @cell{ Structured variable of type SerMap& or Object&. }
              @endrow
            @endtable
            @par Description
                      
            The equal operator is a convenient way to look up a Unison object by object reference.
            This service is functionally the same as the global GetObject function. If
            the Unison object is not found it will fault, forcing the developer to fix
            the situation.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Unison object to look up. }
              @endrow
            @endtable
            @par Context
                      
            Not context dependent.
            @par Restrictions
                      
            No restrictions apply.
            @par Errors
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            
            @par Examples
            
            @code
serMap1 = FourSiteBGA;
            @endcode
            @par See also
                    
            - GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            SerMap &operator=(const Object &);
            /** See @ref SerMapOperEqualObj */
            SerMap &operator=(const SerMap &);
            /**
            @anchor SerMapOperEqualName "Operator = (Name)"
            @par Synopsis
            
            - SerMap mySerMap = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS or char* Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The equal operator is a convenient way to look up a Unison object by name.
            This service is functionally the same as the global GetObject function. If
            the Unison object is not found it will fault, forcing the developer to fix
            the situation.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison object to look up in the form of a StringS structured variable\,
                         or char*. }
              @endrow
            @endtable
            @par Context
                      
            Not context dependent.
            @par Restrictions
                      
            No restrictions apply.
            @par Errors
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            
            @par Examples
            
            @code
serMap1 = "FourSiteBGA";
            @endcode
            @par See also
                    
            - GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            SerMap &operator=(const char *);
            /** See @ref SerMapOperEqualName */
            SerMap &operator=(const StringS &);
    		/** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
    		/** @endcond */

            /**
            @par Synopsis
            
            - SerMapTypeS myMapType = mySerMap.GetType();
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ SerMapTypeS Type of SerMap\, one of #SERIALMAP_TYPE:
                         - #SER_MAP_SITES_ONLY - only sites are enabled and disabled in loop
                         - #SER_MAP_PINS_AND_SITES - sites and pins are enabled and disabled in loop
                         - #SER_MAP_REFERENCE - reference to a map via a PackageTool defined expression }
              @endrow
            @endtable
            @par Description
            
            Returns the type of the SerMap.
                      
            @par Context
                      
            Not context dependent.
            @par Restrictions
                      
            No restrictions apply.
            @par Errors
            
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            
            @par Examples
            
            @code
SerMapTypeS serMapType = mySerMap.GetType();
            @endcode
            @par See also
                    
            - GetPinGroups() - get the pin groups used in the map.
            - GetObject() function - Find object with faults enabled.
            */
            SerMapTypeS  GetType() const;
 
            /**
            @par Synopsis
            
            - SerMap myMap = mySerMap.GetReference();
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ The SerMap being referenced.}
              @endrow
            @endtable
            @par Description
            
            Returns the SerMap being referenced, if the type
            is #SER_MAP_REFERENCE. This applies to the case where a
            Serialization Map Reference has been created in the Package 
            Tool, and the SerMap was instantiated using the Serialization 
            Map Reference name. This resolves to the serialization map
            pointed to by the Serialization Map Reference expression.
                      
            @par Context
                      
            Only valid for type #SER_MAP_REFERENCE, but other types do not error.
            
            @par Restrictions
            
            None.
            @par Errors
            
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            
            @par Examples
            
            @code
SerMap thisSerMap = inSerMap;
SerMapTypeS mapType = thisSerMap.GetType();
if (mapType == SER_MAP_REFERENCE) {
    thisSerMap = inSerMap.GetReference();
    }
            @endcode
            @par See also
                    
            - GetType() - get the type of map.
            - GetObject() function - Find object with faults enabled.
            */
            SerMap GetReference() const;

            /**
            @par Synopsis
            
            - ArrayOfPinML myPins = mySerMap.GetPinGroups();
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ List of pin groups used in the map.}
              @endrow
            @endtable
            @par Description
            
            Returns the pin lists that are used in the serialization map definition.
            These pins will be enabled and disabled during the map iteration.
                      
            @par Context
                      
            Not context dependent.
            @par Restrictions
            
            Only valid for #SER_MAP_PINS_AND_SITES type SerMap.
            @par Errors
            
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            
            @par Examples
            
            @code
ArrayOfPinML serMapPinGroups = mySerMap.GetPinGroups();
            @endcode
                    
            @par See also
                    
            - GetPinGroups() - get the pin groups used in the map.
            - GetObject() function - Find object with faults enabled.
            */
            ArrayOfPinML GetPinGroups() const; // Get the pins or groups

            /**
            @par Synopsis
            
            - StringSL myExpr = mySerMap.GetExpressionNames();
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ List of expression names defined in the map.}
              @endrow
            @endtable
            @par Description
            
            Returns the expression names that are defined in the SerMap,
            for access during the map iteration.
                      
            @par Context
                      
            Not context dependent.
            @par Restrictions
            
            No restrictions.
            @par Errors
            
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            
            @par Examples
            
            @code
StringSL serMapExpr = mySerMap.GetExpressionNames();
            @endcode
            @par See also
                    
            - GetPinGroups() - get the pin groups used in the map.
            - GetObject() function - Find object with faults enabled.
            */
            StringSL GetExpressionNames() const; // Get the expression Names

            /**
            @par Synopsis
            
            - SerMap mySerMap = SerMap::Find(Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The Find static method is used to look up a Unison SerMap based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison SerMap to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Variable of type SerMap which will be either invalid or a valid reference to the requested SerMap.
                    If the Name parameter matches a Unison object of a different type than SerMap, an invalid object
                    reference will be returned.
                 @endcell
              @endrow
            @endtable
            @par Context
                         
            Not context dependent.
            @par Restrictions
            
            No restrictions apply.
            @par Errors
            
            No errors apply.
            @par Examples
            
            @code
SerMap MyMap = SerMap::Find("mySerMap");
if (MyMap.Valid()) {
    }
            @endcode
            @par See Also
                    
            - FindObject() function - Look up of an existing object by name.
            */
            static SerMap Find(const StringS &);  // finds an object by name
            /**  See @ref Find(const StringS &) */
            static SerMap Find(const char *);     // finds an object by name
            friend class SerMapIter;
        private:
    };

    /** @brief Iterator used for traversing SerMap Serialization Map %Objects */
    class SerMapIter 
    {
        public:
            /**
            @par Synopsis
            
            - SerMapIter mySerMapIter(mapName);
            - SerMapIter mySerMapIter(SerMap);
            
            @par Iterator Constructors

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow

              @startrow
                 @cell{ SerMapIter(char *mapName); }
                 @cell{ Instantiates a SerMap iterator from the map name}
              @endrow
              @startrow
                 @cell{ SerMapIter(SerMap); }
                 @cell{ Instantiates a SerMap iterator from the SerMap object.}
              @endrow
              @startrow
                 @cell{ ~SerMapIter }
                 @cell{ Iterator destructor. }
              @endrow
            @endtable
             @par Description
                      
            These constructors create a SerMapIter and leave it uninitialized.
            The initialization must be performed by the Begin() operation. 
              
            */
            SerMapIter(const char *mapName);         // default constructor
              /** See @ref SerMapIter(const char *mapName) */
            SerMapIter(const SerMap &);              // create from the object
              /** See @ref SerMapIter(const char *mapName) */
            ~SerMapIter();
                                                // Traversal operators
              /**
            @anchor SerMapIterUnary 
            - SerMapIter Unary Operators

            @starttable
              @startrow
                 @header{ Operator }
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ++ }
                 @cell{ SerMapIter SerMapIter::%operator++ ();}
                 @cell{ Pre-increment. }
              @endrow
              @startrow
                 @cell{ ++ }
                 @cell{ SerMapIter SerMapIter::%operator++ (int); }
                 @cell{ Post-increment. }
              @endrow
              @startrow
                 @cell{ -- }
                 @cell{ SerMapIter SerMapIter::%operator-- (); }
                 @cell{ Pre-decrement. }
              @endrow
              @startrow
                 @cell{ -- }
                 @cell{ SerMapIter SerMapIter::%operator-- (int);}
                 @cell{ Post-decrement. }
              @endrow
              @startrow
                 @cell{ * }
                 @cell{ SerMapIter SerMapIter::%operator * () const;}
                 @cell{ Get current loop number }
              @endrow
            @endtable
                  
            @par Description
                  
            These iteration operators allow traversal of the SerMap.
            @par Context
                         
            Not context dependent.
            @par Restrictions
            
            No restrictions apply.
            @par Errors
            
            No errors apply.
            @par Examples
            
            @code
SerMapIter MapIter("MySerMap");
for (MapIter.Begin(); !MapIter.End(); ++MapIter) {
    // accommodate shared hardware
    IntM ExpVal = MapIter.GetExpressionIntMValue("VDD_CBIT");
    if (ExpVal > 1 ) {
        CBIT.Close(TX_CBIT_Pin);}
    else {
        CBIT.Open(TX_CBIT_Pin);}
    VI.MeasureVAverage(TX_Pins, Result, SimResult);
}
// all previously active sites and all pins are now active again
            @endcode
        
            @sa
                    
            - Begin() - begin serialization map loop
            - End() - end of serialization map loop has been reached
            */
            SerMapIter &operator ++ ();
            /** See @ref SerMapIterUnary "SerMapIter unary operators" */
            SerMapIter &operator ++ (int);
            /** See @ref SerMapIterUnary "SerMapIter unary operators" */
            SerMapIter &operator -- ();
            /** See @ref SerMapIterUnary "SerMapIter unary operators" */
            SerMapIter &operator -- (int);

            /** See @ref SerMapIterUnary "SerMapIter unary operators" */
            int operator * () const;                // get current loop number

            // Traversal
            /** 
            @par SerMap Iterator Traversal

            - mySerMapIter.Begin()
            - mySerMapIter.RBegin()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ %Begin() }
                 @cell{ Sets the iterator ready to iterate through all SerMap cells. }
              @endrow
              @startrow
                 @cell{ %RBegin() }
                 @cell{ Sets the iterator ready to iterate through all SerMap cells\,
                          in reverse order. }
              @endrow
            @endtable
            @par Description
            
            The %Begin() and %RBegin() methods have a special purpose in
            the iteration through a serialization map. Not only is the
            iterator set to the beginning (or end, for RBegin), these
            methods also store the current active sites and for SerMap type
            #SER_MAP_PINS_AND_SITES, turn on the disabling of pins.
                      
            When the End() == true is reached, the sites are reverted
            to the original active sites, and all pins are enabled.
            
            @note
            If exiting the loop prior to End() == true, use
            RestoreContext() to revert the sites to the original active
            sites and set all pins to enabled.
            
            @par Context
                         
            Not context dependent.
            @par Restrictions
            
            No restrictions apply.
            @par Errors
            
            No errors apply.
            @par Examples
            
            @code
SerMapIter MapIter("MySerMap");
for (MapIter.Begin(); !MapIter.End(); ++MapIter) {
    // accommodate shared hardware
    IntM ExpVal = MapIter.GetExpressionIntMValue("VDD_CBIT");
    if (ExpVal > 1 ) {
        CBIT.Close(TX_CBIT_Pin);}
    else {
        CBIT.Open(TX_CBIT_Pin);}
    VI.MeasureVAverage(TX_Pins, Result, SimResult);
}
// all previously active sites and all pins are now active again

// iterate the map in reverse:
for (MapIter.RBegin(); !MapIter.End(); --MapIter) {
    // accommodate shared hardware
    IntM ExpVal = MapIter.GetExpressionIntMValue("VDD_CBIT");
    if (ExpVal > 1 ) {
        CBIT.Close(TX_CBIT_Pin);}
    else {
        CBIT.Open(TX_CBIT_Pin);}
    VI.MeasureVAverage(TX_Pins, Result, SimResult);
}
// all previously active sites and all pins are now active again
            @endcode
        
            @sa
                    
            - @ref SerMapIterUnary "SerMapIter unary operators"
            - End() - end of serialization map loop has been reached
            - RestoreContext() - reverts the active sites and enables all pins
            */
            void Begin();                           // start at beginning
            /** See @ref Begin() */
            void RBegin();                          // start at end
            /**
            @par Synopsis
            
            - mySerMapIter.End()

            @par Description
              
            Returns <i>true</i> if the iterator has reached the end
                      
            When the End() == true is reached, the sites are reverted
            to the original active sites, and all pins are enabled.
            
            @note
            If exiting the loop prior to End() == true, use
            RestoreContext() to revert the sites to the original active
            sites and set all pins to enabled.

            @par Context
                         
            Not context dependent.
            @par Restrictions
            
            No restrictions apply.
            @par Errors
            
            No errors apply.
            @par Examples
            
            @code
SerMapIter MapIter("MySerMap");
for (MapIter.Begin(); !MapIter.End(); ++MapIter) {
    // accommodate shared hardware
    IntM ExpVal = MapIter.GetExpressionIntMValue("VDD_CBIT");
    if (ExpVal > 1 ) {
        CBIT.Close(TX_CBIT_Pin);}
    else {
        CBIT.Open(TX_CBIT_Pin);}
    VI.MeasureVAverage(TX_Pins, Result, SimResult);
}
// all previously active sites and all pins are now active again
            @endcode
        
            @sa
                    
            - @ref SerMapIterUnary "SerMapIter unary operators"
            - Begin() - begin a serialization map loop
            - RestoreContext() - reverts the active sites and enables all pins
            */
            bool End() const;                       // have we reached the end?

            /**
            @par Synopsis
            
            - FloatM myValue = mySerMapIter.GetExpressionFloatMValue (exprName);
            - UnsignedM myValue = mySerMapIter.GetExpressionUnsignedMValue (exprName);
            - IntM myValue = mySerMapIter.GetExpressionIntMValue (exprName);
            
            These APIs (one each for FloatM, UnsignedM, and IntM values)
            return the value for the serialization map expression
            specified by exprName. 
                    
            The value can differ for each pass of the SerMapIter loop
            if the expression includes '#', which resolves  to the loop
            number. '#' produces -1 when outside the context of the
            SerMapIter Begin() to End() loop.
            @par Context
                         
            Not context dependent.
            @par Restrictions
            
            No restrictions apply.
            @par Errors
            
            No errors apply.
            @par Examples
            
            @code
SerMapIter MapIter("MySerMap");
for (MapIter.Begin(); !MapIter.End(); ++MapIter) {
    // accommodate shared hardware
    IntM ExpVal = MapIter.GetExpressionIntMValue("VDD_CBIT");
    if (ExpVal > 1 ) {
        CBIT.Close(TX_CBIT_Pin);}
    else {
        CBIT.Open(TX_CBIT_Pin);}
    VI.MeasureVAverage(TX_Pins, Result, SimResult);
}
// all previously active sites and all pins are now active again
            @endcode
        
            @sa
                    
            - @ref SerMapIterUnary "SerMapIter unary operators"
            - Begin() - begin a serialization map loop
            - End() - see if the loop is done
            */
            FloatM GetExpressionFloatMValue (const char *exprName); // get expression
            /** See @ref GetExpressionFloatMValue */
            UnsignedM GetExpressionUnsignedMValue (const char *exprName);
            /** See @ref GetExpressionFloatMValue */
            IntM GetExpressionIntMValue (const char *exprName);
            /**
            @par Synopsis
            
            - mySerMapIter.RestoreContext();
            
            @par Description
                    
            RestoreContext reverts the active sites to the sites active
            when the SerMapIter was created, and enables all pins.

            Normally the serialization map iteration loop reaches
            End() == true, which causes the sites to be 
            reverted to the original active sites, and all pins are enabled.
            However, if the serialization map iteration loop exits
            without completing, such that End() == true is not reached,
            RestoreContext is used to restore the original sites and pins.

            Not context dependent.
            @par Restrictions
            
            No restrictions apply.
            @par Errors
            
            No errors apply.
            @par Examples
            
            @code
SerMapIter MapIter("MySerMap");
for (MapIter.Begin(); !MapIter.End(); ++MapIter) {
    // accommodate shared hardware
    VI.MeasureVAverage(TX_Pins, Result, SimResult);
    ...
    if (fail) {
        MapIter.RestoreContext();
        break;
    }
}
// all previously active sites and all pins are now active again
            @endcode
        
            @sa
                    
            - Begin() - begin a serialization map loop
            - End() - see if the loop is done
             */
            void RestoreContext();

            friend class SerMap;
        private:
            hdr_handle HD;
            static bool iterStart;  // avoid looping iterator
            SerMapIter() : HD(UTL_HDVOID) {}
    };
    /** @} */
};


//------------------------------------------------------------------------------


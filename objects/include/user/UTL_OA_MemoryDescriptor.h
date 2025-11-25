////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  MemoryDescriptor.h
// Created: Friday June 29, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/06/29       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <UnisonEnums.h>


// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
namespace UTL
{
    /** @file
    @brief Defines @ref MemoryDescriptorAPIs "MemoryDescriptor" object APIs */
    // STRUCT DECLARATIONS *****************************************************
    /** @brief Struct used for MemoryDescriptor */
    struct MemoryBusInfo
    {
         int       NumberOfPins;   // number of pins in the bus
         PinML     Pins;           // PinML identifying the pins
         char      BusName;        // character name of bus
         unsigned  NumberOfValues; // number of possible values of bus
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    /** @brief %Object used for memory test */
    class MemoryDescriptor : public Object
    {
        public:
        /** @defgroup MemoryDescriptorAPIs MemoryDescriptor object APIs
        @{
        @ingroup ObjectAccess
        @par Synopsis
        - MemoryDescriptor myMemoryDescriptor(Name);
        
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
                  
        The string initialization constructor and operator equal string method are supplied
		as a convenient way to look up and Unison object by name. These services are
		functionally the same as the global GetObject function. If the Unison object is not fount they will fault, forcing the developer to fix the situation.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Name of the Unison object to look up in the form of a StringS structured variable. }
          @endrow
        @endtable
        
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0013 - Object not found.
        - ERR0014 - Object does not match type.
        @par Examples
        @code
        MemoryDescriptor mem1 = MemoryDescriptor::Find("L2Cache");
        @endcode
        @par See also
        - GetType() - Use of object type enumeration.
        - GetObject() - Find object with faults enabled.
        */
        
                    MemoryDescriptor();
        
                    /** See @ref MemoryDescriptor() */
                    MemoryDescriptor( const Object & );
        
                    /** See @ref MemoryDescriptor() */
                    MemoryDescriptor( const MemoryDescriptor & );
        
                    /** See @ref MemoryDescriptor() */
                    explicit MemoryDescriptor( const MagicVar & );
        
                    /** See @ref MemoryDescriptor() */
                    MemoryDescriptor( const StringS & );
        
                    /** See @ref MemoryDescriptor() */
                    MemoryDescriptor( const char * );
        
                    /** See @ref MemoryDescriptor() */
                    ~MemoryDescriptor();
        
                    /** See @ref MemoryDescriptor() */
                    MemoryDescriptor & operator= ( const Object & );
        
                    /** See @ref MemoryDescriptor() */
                    MemoryDescriptor & operator= ( const MemoryDescriptor & );
                    /** @cond OMIT */
                    OA_INHERIT_ASSIGN(Object);
                    /** @endcond */
            
        /**
        @par Synopsis
        - MemoryDescriptor myMemoryDescriptor = MemoryDescriptor::Find(Name);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Name }
             @cell{ I }
             @cell{ Structured variable of type StringS which the compiler will create from a string as needed. }
          @endrow
          @startrow
             @cell{ OBJECT_TYPE Type }
             @cell{ I }
             @cell{ OBJECT_TYPE enumerated value. }
          @endrow
        @endtable
        @par Description
                  
        The Find method will do a safe search for a Unison object
        with the specified name. If the Unison object is found a valid Object will be
        returned. If the Unison object is not found UTL_VOID will be returned. If the
        optional type parameter is used, the lookup of the name will be restricted to
        Unison objects that match the specified type. This method is implemented as a
        static method so it can be called without the context of a valid Object. This
        method has the same functionality as the global FindObject function and is provided
        for convenience.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Name of Unison object to look up in the form of a StringS structured variable. }
          @endrow
          @startrow
             @cell{ Type }
             @cell{ Optional object type parameter to reduce the look up to objects of a specific type. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Valid Object variable if the Unison object is found or UTL_VOID if the Unison object is not found. }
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
        Object obj = Object::Find("MyLevels");
        obj = obj.Find("MySpec");
        @endcode
        @par See also
        - FindObject() - Look up of an existing object by name.
        - CreateObject() function - Creating a support object variation.
        */
        
            
                    static MemoryDescriptor Find( const StringS & Name); // finds an object by name
                    /** See @ref Find() */         
                    static MemoryDescriptor Find( const char * Name);    // finds an object by name
            
        /**
        @par Synopsis
        - int myID = myMemoryDescriptor.GetIdentifier();
        @par Description
                
        The GetIdentifier method returns a unique integer that the
        system software assigns to each Spec object. This number provides the user with
        a way to associate a unique number to a Spec object.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer number greater than or equal to zero. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        @par Examples
        @code
        int id = mask1.GetIdentifier();
        @endcode
        @par See also
        - GetIdentifier() 
        */
        
        
                    int GetIdentifier() const;
        
        /**
        @par Synopsis
        - int myBusCount = myMemoryDescriptor.GetNumberOfBusses();
        @par Description
                
        The GetNumberOfbuses method returns the number of unique bus
        definitions on the MemoryDescriptor. 
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer representing the number of buses. If the MemoryDescriptor is empty the method will return zero. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        @par Examples
        @code
        int num_bus = mem1.GetNumberOfBusses();
        @endcode
        @par See also
        - GetBusInfo() - bus specific information.
        */
        
        
                    int GetNumberOfBusses() const;
            
        /**
        @par Synopsis
        - MemoryBusInfo myBusInfo = myMemoryDescriptor.GetBusInfo(BusIndex);
        - MemoryBusInfo myBusInfo = myMemoryDescriptor.GetBusInfo (BusName);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ int BusIndex }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned from the GetNumberOfbuses method. }
          @endrow
          @startrow
             @cell{ BusName }
             @cell{ I }
             @cell{ Character value\, one of:          
			 - 'X' - X address bus.          
			 - 'Y' - Y address bus.          
			 - 'Z' - Z address bus.          
			 - 'D' - APG data bus.
			 - 'Q' - Output data bus. }
          @endrow
        @endtable
        @par Description
                  
        The GetBusInfo method is used to query the information assigned
        to a specified bus character or bus index. The bus index interface is intended
        to be used with the GetNumberOfbuses method to provide the user with the
        mechanism to read all the buses of a MemoryDescriptor. 
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ BusIndex }
             @cell{ Integer bus index value. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ BusChar }
             @cell{ Character bus name. If the value is not one of the valid bus characters the method will error. If the bus character is valid but the bus is empty the method will return a record with attributes indicating that it is empty. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Single site structure:          
			 - int NumberOfPins - number of pins in the bus.          
			 - PinML Pins - PinML object identifying the pins and order from LSB to MSB.
			 - char BusName - character name of bus.          
			 - unsigned NumberOfValues - number of possible values of bus. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        int num_bus = mem1.GetNumberOfbuses();
        for (int bus = 0; bus < num_bus; bus++) { MemoryBusInfo info = mem1.GetBusInfo(bus); }
        @endcode
        @par See also
        - GetNumberOfbuses() - get the number of buses available on object.
        */
        
        
                    MemoryBusInfo GetBusInfo( int BusIndex ) const;
                    /** See @ref GetBusInfo() */         
                    MemoryBusInfo GetBusInfo( char BusName ) const;
            
        /**
        @par Synopsis
        - int myRowSize = myMemoryDescriptor.GetRowSize();
        @par Description
                
        The GetRowSize method returns the number of values for the row
        address of the physical view. The row attributes are programmed in the
        MemoryTool in the address transform panel.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer value representing the number of values configured for the row address. The value will be equal to two to the power of the number of row bits. If the row has not been configured this method will return zero. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        @par Examples
        @code
        int num_rows = mem1.GetRowSize();
        @endcode
        @par See also
        - GetColumnSize() - get the number column values.
        - SetScrambleTable() - program logical to physical lookup.
        */
        
                    
                    int GetRowSize() const;
        
        /**
        @par Synopsis
        - int myColumnSize = myMemoryDescriptor.GetColumnSize();
        @par Description
                
        The GetColumnSize method returns the number of values for the
        column address of the physical view. The column attributes are programmed in
        the MemoryTool in the address transform panel.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer value representing the number of values configured for the row address. The value will be equal to two to the power of the number of column bits. If the column has not been configured this method will return zero. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        @par Examples
        @code
        int num_cols = mem1.GetColumnSize();
        @endcode
        @par See also
        - GetRowSize() - get the number of row values.
        SetScrambleTable() - program logical to physical lookup.
        */
        
                    
                    int GetColumnSize() const;
            
        /**
        @par Synopsis
        - int myMaxFail = myMemoryDescriptor.GetMaxFailSetting();
        @par Description
                
        The GetMaxFailSetting method returns the value assigned as the
        early termination setting of the MemoryDescriptor. This value represents a
        number of unique failures at which a memory test driver should abort collecting
        failures. The system software automatically assigns this value to be equal to
        all possible failures.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer value representing the maximum number of failures before a driver should abort collection of failures. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        @par Examples
        @code
        int early_term = mem1.GetMaxFailSetting();
        @endcode
        @par See also
        - SetMaxFailSetting() - setting the early termination setting.
        */
        
                    
                    int GetMaxFailSetting() const;
        
        /**
        @par Synopsis
        - myMemoryDescriptor.SetMaxFailSetting(NumFails);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ int NumFails }
             @cell{ I }
             @cell{ Integer value greater than zero or negative one (-1) to reset the setting. }
          @endrow
        @endtable
        @par Description
                  
        The SetMaxFailSetting method provides the user with the ability
        to change the early termination failure setting of a MemoryDescriptor. This is
        a global change that affects all memory tests using this MemoryDescriptor. As a
        feature, the user can pass a negative one (-1) as a parameter to indicate to
        the object to reset the field to it's original programmed value.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumFails }
             @cell{ Integer value representing the number of unique failures before early termination. If the field is out of range the method will error. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        mem1.SetMaxFailSetting(1024);
        @endcode
        @par See also
        - GetMaxFailSetting() - read the present early termination setting.
        */
        
                    
                    void SetMaxFailSetting( int NumFails );
            
        /**
        @par Synopsis
        - int myLatency = myMemoryDescriptor.GetLatency();
        @par Description
                
        The GetLatency method returns the present setting of the Latency
        field in the MemoryDescriptor. The Latency field represents the latency
        pipeline between the write of addresses and the read of failure from the DUT.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer value greater than or equal to zero. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        @par Examples
        @code
        int latency = mem1.GetLatency();
        @endcode
        @par See also
        - GetMaxFailSetting() - read the present early termination setting.
        */
        
                    int GetLatency() const;
        
        /**
        @par Synopsis
        - int myRowValue = myMemoryDescriptor.GetRowValue(XValue, YValue, ZValue, QValue);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ int XValue }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the X bus name. }
          @endrow
          @startrow
             @cell{ int YValue }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Y bus name. }
          @endrow
          @startrow
             @cell{ int ZValue }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Z bus name. }
          @endrow
          @startrow
             @cell{ int QValue }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Q bus name. }
          @endrow
        @endtable
        @par Description
                  
        The GetRowValue method returns a physical row number using a
        specified X, Y, Z, and output data value. This method is an interface through
        the logical to physical scramble table setup on the MemoryDescriptor.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ XValue }
             @cell{ Integer X address bus value. If the bus is not used the value of zero should be entered. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ YValue }
             @cell{ Integer Y address bus value. If the bus is not used the value of zero should be entered. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ ZValue }
             @cell{ Integer Z address bus value. If the bus is not used the value of zero should be entered. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ QValue }
             @cell{ Integer output data bus number. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer value representing the row value given the specified X\, Y\, Z\, and Q values. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        Row[ii] = mem1.GetRowValue(XVal[ii], YVal[ii], ZVal[ii], QVal[ii]);
        @endcode
        @par See also
        - GetColumnValue() - get physical column value.
        - SetScrambleTable() - setup logical to physical lookup.
        */
        
                    
                    int GetRowValue( int XV, int YV, int ZV, int QV ) const;
        
        
        /**
        @par Synopsis
        - int myColumnValue = myMemoryDescriptor.GetColumnValue(XValue, YValue, ZValue, QValue);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ int XValue }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the X bus name. }
          @endrow
          @startrow
             @cell{ int YValue }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Y bus name. }
          @endrow
          @startrow
             @cell{ int ZValue }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Z bus name. }
          @endrow
          @startrow
             @cell{ int QValue }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Q bus name. }
          @endrow
        @endtable
        @par Description
                  
        The GetColumnValue method returns a physical column number using
        a specified X, Y, Z, and output data value. This method is an interface through
        the logical to physical scramble table setup on the MemoryDescriptor.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ XValue }
             @cell{ Integer X address bus value. If the bus is not used the value of zero should be entered. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ YValue }
             @cell{ Integer Y address bus value. If the bus is not used the value of zero should be entered. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ ZValue }
             @cell{ Integer Z address bus value. If the bus is not used the value of zero should be entered. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ QValue }
             @cell{ Integer output data bus number. If the value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer value representing the column value given the specified X\, Y\, Z\, and Q values. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        Col[ii] = mem1.GetColumnValue(XVal[ii], YVal[ii], ZVal[ii], QVal[ii]);
        @endcode
        @par See also
        - GetRowValue() - get physical row value.
        - SetScrambleTable() - setup logical to physical lookup.
        */
        
                    
                    int GetColumnValue( int XV, int YV, int ZV, int QV ) const;
            
        /**
        @par Synopsis
        - myMemoryDescriptor.SetScrambleTable(NumRows, NumCols, XValue, YValue, ZValue,
        QValue, Row, Col);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ int NumRows  }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than 32. }
          @endrow
          @startrow
             @cell{ int NumCols  }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than 32. }
          @endrow
          @startrow
             @cell{ IntS1D XValue }
             @cell{ I }
             @cell{ Integer values greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the X bus name. }
          @endrow
          @startrow
             @cell{ IntS1D YValue }
             @cell{ I }
             @cell{ Integer values greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Y bus name. }
          @endrow
          @startrow
             @cell{ IntS1D ZValue }
             @cell{ I }
             @cell{ Integer values greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Z bus name. }
          @endrow
          @startrow
             @cell{ IntS1D QValue }
             @cell{ I }
             @cell{ Integer values greater than or equal to zero and less than the value returned in the NumberOfValues field of the GetBusInfo method for the Q bus name. }
          @endrow
          @startrow
             @cell{ IntS1D Row }
             @cell{ I }
             @cell{ Integer values greater than or equal to zero and less than two to the power of the NumRows parameter. }
          @endrow
          @startrow
             @cell{ IntS1D Col }
             @cell{ I }
             @cell{ Integer values greater than or equal to zero and less than two to the power of the NumCols parameter. }
          @endrow
        @endtable
        @par Description
                  
        The SetScrambleTable method is an optional method for
        programming the logical to physical lookup of a MemoryDescriptor. Typically the
        transform is defined on the address transform panel of the MemoryTool. This
        method is provided so a user can dynamically create the logical to physical
        lookup and configure the MemoryDescriptor. All configuration set by this manner
        will not be saved with the program.@newline
        The user supplies six arrays, each with the same amount of
        indexes or a single index. The MemoryDescriptor will use the NumRows and
        NumCols parameters to establish the row and column sizes and will build the
        logical to physical lookup to be equal to the specified transform. If one of
        the arrays has a single element, the value of that element will be applied to
        all indexes.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumRows }
             @cell{ Integer value representing the number of row bits to configure the physical perspective of the MemoryDescriptor to. }
          @endrow
          @startrow
             @cell{ NumCols }
             @cell{ Integer value representing the number of column bits to configure the physical perspective of the MemoryDescriptor to. }
          @endrow
          @startrow
             @cell{ XValue }
             @cell{ Array of integers representing X address bus values. If any value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ YValue }
             @cell{ Array of integers representing Y address bus values. If any value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ ZValue }
             @cell{ Array of integers representing Z address bus values. If any value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ QValue }
             @cell{ Array of integers representing output data bus values. If any value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ Row }
             @cell{ Array of integers representing row address values. If any value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ Col }
             @cell{ Array of integers representing column address values. If any value is out of range the method will error. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object.
        - ERR0002 - Invalid parameter.
        @par Examples
        @code
        mem1.SetScrambleTable(6, 8, XVals, YVals, 0, QVals, RVals, CVals);
        @endcode
        @par See also
        - GetRowValue() - get physical row value.
        - GetColumnValuei() - get physical column value.
        */ 
            void SetScrambleTable( int NumRows, int NumCols,
                                   IntS1D XV, IntS1D YV,
                                   IntS1D ZV, IntS1D QV,
                                   IntS1D Row, IntS1D Col );
    
	    /** @} */
        private:
    };
}
//------------------------------------------------------------------------------


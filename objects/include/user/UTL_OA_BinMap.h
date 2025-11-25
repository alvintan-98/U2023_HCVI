////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  BinMap.h
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
#include "UnisonVars.h"

// UTL namespace
namespace UTL
{
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    /** @file
    @brief Defines @ref BinMapAPIs "BinMap" object APIs */
    /** @brief %Object for access to bin setup in %Bin Tool */
    class BinMap : public Object
    {
        /** @defgroup BinMapAPIs BinMap
        @{
        @ingroup ObjectAccess
        @par Description
                
        The BinMap object is a reference to an instance of the Unison BinMap
        object as programmed by the 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_BinTool">Bin Tool</a>.
        The BinMap object provides access to
        the parameters of the BinMap object for read and situational modification. The
        BinMap object provides the user with a mechanism to configure the hardware bin
        numbers to an arbitrary array of Bin objects by selecting a BinMap object as
        active in the TestProgram object. A BinMap is typically associated with a specific
        handler setup.
                
        @par Instantiation
                
        The BinMap object is a reference object. It is not possible to
        create or delete BinMap objects. Please use the BinTool to 
        perform these operations.
        */
        public:
            BinMap();
            /**
            Initialization constructor
            @par Synopsis
            - BinMap myBinMap(Name);
            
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
                      
            The string initialization constructor 
            method is supplied as a convenient way to lookup a Unison object by name.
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
            - ERR0013 - Object not found.
            - ERR0014 - Object does not match type.
            @par Examples
            @code
            BinMap bmap1 = "BinMap1";
            bmap1 = "BinMap2";
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            BinMap( const Object & );
    	    /** See @ref BinMap( const Object & ) */
            BinMap( const BinMap & );
	    /** See @ref BinMap( const Object & ) */
            explicit BinMap( const MagicVar & );
	    /** See @ref BinMap( const Object & ) */
            BinMap( const StringS & );
    	    /** See @ref BinMap( const Object & ) */
            BinMap( const char * );
            ~BinMap();

            /**
            @anchor BinMapOperEqual "Operator ="
            Operator equal
            @par Synopsis
            - BinMap myBinMap = Name;
            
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
                      
            The operator equal method is supplied as a convenient way to lookup a Unison object by name.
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
            - ERR0013 - Object not found.
            - ERR0014 - Object does not match type.
            @par Examples
            @code
            BinMap bmap1 = "BinMap1";
            bmap1 = "BinMap2";
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            BinMap & operator= ( const Object & );
	    /** See @ref BinMapOperEqual */
            BinMap & operator= ( const BinMap & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            GetBinNumber 
            @par Synopsis
            - int myBinNumber = myBinMap.GetBinNumber (BinObj);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const Bin BinObj }
                 @cell{ I }
                 @cell{ Object reference to a valid Bin object. }
              @endrow
            @endtable
            @par Description
                      
            The GetBinNumber method will return the hardware bin number
            assignment for the specified Bin object. The number is the hardware bin number
            assigned to this BinMap object that will be transferred to the Bin object when
            this object is made the active BinMap object in the TestProgram object.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ BinObj }
                 @cell{ Bin object to read assigned hardware bin number from. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer hardware bin number or negative one (-1) if the Bin object is not configured in the BinMap object.  }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
            int hw_bin = bmap1.GetBinNumber(bin1);
            @endcode
            @par See also
            - SetBinNumber() - modify the hardware bin assignment for a specific Bin object.
            - RemoveBinNumber() - remove a Bin's hardware bin assignment.
            - TestProgram::SetActiveBinMap() - assign active BinMap object of program.
            */
            int  GetBinNumber( const Bin& BinObj ) const;
            /**
            @par Synopsis
            - myBinMap.SetBinNumber (BinObj, Number);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const Bin BinObj }
                 @cell{ I }
                 @cell{ Object reference to a valid Bin object. }
              @endrow
              @startrow
                 @cell{ int Number }
                 @cell{ I }
                 @cell{ Positive integer value. }
              @endrow
            @endtable
            @par Description
                      
            The SetBinNumber method is used to assign a hardware bin number
            for the specified Bin object to a specified hardware bin number. The number is
            the hardware bin number assigned to this BinMap object that will be transferred
            to the Bin object when this object is made the active BinMap object in the
            TestProgram object. If the Bin object is not configured in the BinMap object yet, it
            will be added to the list of Bin objects configured with this object. If the
            BinMap object is already configured in the BinMap object, its hardware bin
            assignment will be modified with the specified hardware bin number. If the
            BinMap is presently the active BinMap, this action will cause an immediate
            update to the Bin object.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ BinObj }
                 @cell{ Intended Bin object to be modified when BinMap is set active. }
              @endrow
              @startrow
                 @cell{ Number }
                 @cell{ Intended hardware bin number to be assigned to Bin object when BinMap is set active. }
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
            bmap1.SetBinNumber(bin1, 23);
            @endcode
            @par See also
            - GetBinNumber() - read assigned hardware bin number.
            - RemoveBinNumber() - remove a Bin's hardware bin assignment.
            - TestProgram::SetActiveBinMap() - assign active BinMap object of program.
            */
            void SetBinNumber( const Bin& BinObj, int Number );
            /**
            RemoveBinNumber 
            @par Synopsis
            - myBinMap.RemoveBinNumber (BinObj);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const Bin BinObj }
                 @cell{ I }
                 @cell{ Object reference to a valid Bin object. }
              @endrow
            @endtable
            @par Description
                      
            The RemoveBinNumber method will remove any hardware bin
            assignment for the specified Bin object in the BinMap object. If the BinMap is
            presently the active BinMap object the hardware bin assignment will remain in
            the Bin object but the next time the BinMap is activated, the previous setting
            in the Bin object will remain.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ BinObj }
                 @cell{ Intended Bin object that would have been modified when BinMap is set active. }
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
            bmap1.RemoveBinNumber(bin1);
            @endcode
            @par See also
            - GetBinNumber() - read assigned hardware bin number.
            - SetBinNumber() - modify the hardware bin assignment for a specific Bin object.
            - TestProgram::SetActiveBinMap() - assign active BinMap object of program.
            */
            void RemoveBinNumber( const Bin& BinObj );

            /**
            @par Synopsis
            - int myBinCount = myBinMap.GetNumberOfBins ()
            @par Description
            
            The GetNumberOfBins method returns the number of Bin objects
            that are assigned to be modified by this BinMap object. Use the GetBin method
            to read each bin object in the array.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the number of Bin objects with hardware bin assignments in BinMap object. }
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
            int num_bins = bmap1.GetNumberOfBins();
            @endcode
            @par See also
            - GetBin() - read Bin object from specified index.
            */
            int GetNumberOfBins() const;
            /**
            @par Synopsis
            - Bin myBin = myBinMap.GetBin (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from the GetNumberOfBins method. }
              @endrow
            @endtable
            @par Description
                      
            The GetBin method returns a Bin object that is assigned to be
            modified by the BinMap object based on a specified index.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Index into the array of Bin object assignments of the BinMap object. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Reference to the Bin object at the assigned index or UTL_VOID on any error. }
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
            int num_bins = bmap1.GetNumberOfBins();
            for (int ii = 0; ii < num_bins; ii++) {
               Bin bin1 = bmap1.GetBin(ii);
            }
            @endcode
            @par See also
            - GetNumberOfBins() - number of Bin object assignments in BinMap.
            */
            Bin GetBin( int Index ) const;

            /**
            @par Synopsis
            - BinMap myBinMap = BinMap::Find(Name);
            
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
                      
            The Find static method is used to look up a Unison BinMap
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison BinMap to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type BinMap which will be either invalid or a valid reference to the requested BinMap. If the Name parameter matches a Unison object of a different type than BinMap\, an invalid object reference will be returned. }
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
            BinMap bmap1 = BinMap::Find("BinMap1");
            @endcode
            @par See also
            - FindObject() - Look up of an existing object by name.
            */
            static BinMap Find( const StringS & ); // finds an object by name
	    /** See @ref Find( const StringS & ) */
            static BinMap Find( const char * );    // finds an object by name
	    /** @} */

        private:
    };

} // namespace UTL
//------------------------------------------------------------------------------


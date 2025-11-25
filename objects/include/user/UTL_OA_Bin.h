////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Bin.h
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
#include <UnisonEnums.h>


// UTL namespace
namespace UTL
{
    /** @file
    @brief Defines @ref BinAPIs "Bin" object APIs */
    /** @defgroup BinAPIs Bin
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Bin object is a reference to an instance of the Unison Bin
    object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_BinTool">Bin Tool</a>.
    The Bin object provides access to the
    parameters of the Bin object for read and situational modification.
            
    @par Instantiation
            
    The Bin object is a reference object. It is not possible to
    create or delete Bin objects. Please use the BinTool 
    to perform these operations.
    */
    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************
    /** Bin status */
    enum BIN_STATUS
    {
	PASS_BIN,      /**< Passing bin status */
	FAIL_BIN       /**< Failing bin status */
    };
    typedef EnumS<BIN_STATUS>   BinStatusS;

    // CLASS DECLARATION *******************************************************
    /** @brief %Object for access to bin setup in %Bin Tool */
    class Bin : public Object
    {
        public:
            /**
            Constructor
            @par Synopsis
            - Bin myBin();
            @par Description
                    
            The constructor allows creation of an uninitialized Bin object.
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            No errors apply.
            @par Examples
            @code
            Bin bin;
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Bin();
            /**
            Initialization constructor
            @par Synopsis
            - Bin myBin (Name);
            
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
                      
            The string initialization constructor is supplied as a convenient way to lookup a Unison 
            object by name. These services are functionally the same as the global GetObject function. If
            the Unison object is not found they will fault, forcing the developer to fix the situation.
                      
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
            Bin bin1 = "AllPass";
            bin1 = "AllFail";
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Bin( const Object & );
 	    /** See @ref Bin( const Object & ) */
            Bin( const Bin & );
 	    /** See @ref Bin( const Object & ) */
            explicit Bin( const MagicVar & );
 	    /** See @ref Bin( const Object & ) */
            Bin( const StringS & );
 	    /** See @ref Bin( const Object & ) */
            Bin( const char * );
            ~Bin();

            /**
            @anchor BinOperEqual "Operator ="
            Operator equal
            @par Synopsis
            - Bin myBin = Name;
            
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
                      
            The operator equal string method is supplied as a convenient way to lookup a Unison 
            object by name. This services are functionally the same as the global GetObject function. 
            If the Unison object is not found it will fault, forcing the developer to fix the situation.
                      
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
            Bin bin1 = "AllPass";
            bin1 = "AllFail";
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Bin & operator= ( const Object & );
	    /** See @ref BinOperEqual */
            Bin & operator= ( const Bin & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            
            - int myBinNumber = myBin.GetBinNumber ();
            @par Description
                    
            The GetBinNumber method will return the hardware bin number assigned to the Bin object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ A positive integer number or negative one (-1) if the Bin object reference is not valid. }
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
            int hwbin = bin1.GetBinNumber();
            @endcode
            @par See also
            - SetBinNumber() - Modify the hardware bin number.
            */
            int  GetBinNumber() const;
            /**
            @par Synopsis
            - myBin.SetBinNumber (Number);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Number }
                 @cell{ I }
                 @cell{ Positive integer or zero. }
              @endrow
            @endtable
            @par Description
                      
            The SetBinNumber method is used to change the hardware bin
            number of the Bin object with a specified bin number.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Number }
                 @cell{ Hardware bin number to assign to the Bin object. }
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
            bin.SetBinNumber(3);
            @endcode
            @par See also
            - GetBinNumber() - read the hardware bin number.
            */
            void SetBinNumber( int Number );

            /**
            @par Synopsis
            - BinStatusS myBinPF = myBin.GetBinStatus ();
            @par Description
                    
            The GetBinStatus method returns the status of the Bin object.
            The status indicates pass / fail perspective of the Bin object which is shown
            in the Summary.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    BIN_STATUS enumeration:
                    - PASS_BIN
                    - FAIL_BIN
                 @endcell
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
            if (bin1.GetBinStatus() == FAIL_BIN) {
            }
            @endcode
            @par See also
            - SetBinStatus() - modify the pass / fail status of the Bin object.
            */
            BinStatusS GetBinStatus() const;
            /**
            @par Synopsis
            - myBin.SetBinStatus (Stat);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ BIN_STATUS Stat }
                 @cell{ I }
                 @startcell
                    Valid BIN_STATUS enumerated, one of:
                    - PASS_BIN
                    - FAIL_BIN 
                 @endcell
              @endrow
            @endtable
            @par Description
                         
            The SetBinStatus method is used to modify the pass / fail status
            of the Bin object. The status indicates pass / fail perspective of the Bin
            object which is shown in the Summary.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Stat }
                 @cell{ The specified status to program the Bin object's status to. }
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
            bin1.SetBinStatus(FAIL_BIN);
            @endcode
            @par See also
            - GetBinStatus() - read the pass / fail status.
            */
            void       SetBinStatus( const BinStatusS& Stat );

            /**
            @par Synopsis
            - int myBinMax = myBin.GetMaxCount ()
            @par Description
            
            The GetMaxCount method returns the maximum possible count of the Bin object. The maximum bin 
            count is usually used to specify the number of DUTs that can be binned before the Bin overflows. 
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    A positive integer value representing the maximum bin count assigned to the Bin object 
                    or negative one (-1) if the Bin object is not valid. 
                 @endcell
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
            int max_count = bin1.GetMaxCount();
            @endcode
            @par See also
            - SetMaxCount() - set the maximum Bin count.
            */
            int  GetMaxCount() const;
            /**
            @par Synopsis
            - myBin.SetMaxCount (Count);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Count }
                 @cell{ I }
                 @cell{ Positive integer value. }
              @endrow
            @endtable
            @par Description
                      
            The GetMaxCount method is used to modify the maximum possible
            count of the Bin object. The maximum bin count is usually used to specify the
            number of DUTs that can be binned before the Bin overflows.
                       
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Count }
                 @cell{ The maximum count setting for the Bin object. }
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
            bin1.SetMaxCount(1200);
            @endcode
            @par See also
            - GetMaxCount() - read the maximum count value.
            */
            void SetMaxCount( int Count );

            /**
            GetSoftBinNumber 
            @par Synopsis
            - int mySoftBin = myBin.GetSoftBinNumber ();
            @par Description
                    
            The GetSoftBinNumber method returns the software bin number
            assigned to the Bin object. The software bin number is used to give the user
            more granularities of bin decisions with datalog and summary without affecting
            the hardware binning decisions.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the software bin assignment on the Bin object. }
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
            int soft_bin = bin1.GetSoftBinNumber();
            @endcode
            @par See also
            - SetSoftBinNumber() - modify the software bin number of the Bin object.
            */
            int  GetSoftBinNumber() const;
            /**
            @par Synopsis
            - myBin.SetSoftBinNumber (Number);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Number }
                 @cell{ I }
                 @cell{ Integer value. }
              @endrow
            @endtable
            @par Description
                      
            The SetSoftBinNumber method is used to modify the software bin
            number assigned to the Bin object. The software bin number is used to give the
            user more granularities of bin decisions with datalog and summary without
            affecting the hardware binning decisions.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Number }
                 @cell{ Software bin number assigned to Bin object. Any integer value. }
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
            bin1.SetSoftBinNumber(2463);
            @endcode
            @par See also
            - GetSoftBinNumber() - read software bin number.
            */
            void SetSoftBinNumber( int Number );
            
            /**
            @par Synopsis
            - int myTotal = myBin.GetTotalCount ();
            @par Description
                    
            The GetTotalCount method returns the total number of bin counts
            presently recorded in the Bin object. The total count is the sum of all site
            specific bin counts for the loaded sites of the test program.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the sum of the bin counts on all loaded sites. }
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
            int total = bin1.GetTotalCount();
            @endcode
            @par See also
            - GetBinCount() - get site specific Bin counts.
            */
            int  GetTotalCount() const;
            /**
            @par Synopsis
            - IntM myCount = myBin.GetBinCount ();
            @par Description
                    
            The GetBinCount method returns the bin counts for all loaded
            sites. The ActiveSites may not be the same as the LoadedSites so care should be
            taken if attempting to sum the values. See the GetTotalCount method to get the
            sum of all loaded sites.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ IntM variable containing the present bin counts of the Bin for each loaded site. }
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
            IntM counts = bin1.GetBinCount();
            BoolM BinEmpty = false;
            for (SiteIter si1 = ActiveSites;
            !si1.End(); si1++)
             if (counts[*si1] == 0)
             BinEmpty[*si1] = true;
            @endcode
            @par See also
            - GetTotalCount() - get sum of bin counts for all loaded sites.
            */
            IntM GetBinCount() const;


            /**
            @par Synopsis
            myBin.Execute (Sites);
            @par Description
                    
            The Execute method will execute the Bin object for the provided sites.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Sites }
                 @cell{ Sites to execute. }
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
            bin.Execute(ActiveSites);
            @endcode
            @par See also
            - @ref DLOGAPIs "Datalog APIs" can also execute Bins
            */
            void Execute(const Sites &);



            /**
            Find
            @par Synopsis
            - Bin myBin = Bin::Find(Name);
            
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
                      
            The Find static method is used to look up a Unison Bin based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Bin to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell 
                    Variable of type Bin which will be either invalid or a valid reference to the 
                    requested Bin. If the Name parameter matches a Unison object of a different type 
                    than Bin, an invalid object reference will be returned. 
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
            Bin bin1 = Bin::Find("AllPass");
            @endcode
            @par See also
            - FindObject() - Look up of an existing object by name.
            */
            static Bin Find( const StringS & ); // finds an object by name
	    /** See @ref Find( const StringS & ) */
            static Bin Find( const char * );    // finds an object by name

        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------


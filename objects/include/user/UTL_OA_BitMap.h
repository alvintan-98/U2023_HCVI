////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  BitMap.h
// Created: Wednesday August 01, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/01       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "UTL_OA_MemoryDescriptor.h"

// CONSTANT DECLARATION ********************************************************

namespace UTL
{
    // CLASS FORWARD REFERENCES ************************************************
    class  MemoryDescriptor;

    /** @file
    @brief Defines @ref BitMapAPIs "BitMap" object APIs */
    /** @defgroup BitMapAPIs BitMap
    @{
    @ingroup ObjectAccess
    */
    // ENUM DECLARATIONS *******************************************************
    enum BITMAP_VIEW
    {
        BITMAP_LOGICAL,           /**< Logical (X,Y,Z,Q) perspective. */
        BITMAP_PHYSICAL           /**< Physical (row,column) perspective. */
    };

    typedef EnumS<BITMAP_VIEW>           BitMapViewS;
    typedef EnumM<BITMAP_VIEW>           BitMapViewM;

    // STRUCT DECLARATIONS *********************************************************
    /** @brief BitMap struct for memory address configuration */
    struct BitMapConfiguration
    {
        MemoryDescriptor Mem;               /**< MemoryDescriptor if applicable. */
        int              NumXValues;        /**< Number of X address values. */
        int              NumYValues;        /**< Number of Y address values. */
        int              NumZValues;        /**< Number of Z address values. */
        int              NumQValues;        /**< Number of Q address values. */
        int              NumRowValues;      /**< Number of row address values. */
        int              NumColValues;      /**< Number of column address values. */
    };
    
    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    /** @brief BitMap struct for sparse fails */
    struct BitMapSparseFailS
    {
        IntS   NumRecords;        /**< Integer indicating size of arrays. */
        IntS1D XVals;             /**< Array of X or row addresses. */
        IntS1D YVals;             /**< Array of Y or column addresses. */
        IntS1D ZVals;             /**< Array of Z addresses or empty. */
        IntS1D QVals;             /**< Array of output data bits or empty. */
    };
    /** @brief BitMap struct for sparse fails */
    struct BitMapSparseFailM
    {
        IntM   NumRecords;        /**< Integer indicating size of arrays. */
        IntM1D XVals;             /**< Array of X or row addresses. */
        IntM1D YVals;             /**< Array of Y or column addresses. */
        IntM1D ZVals;             /**< Array of Z addresses or empty. */
        IntM1D QVals;             /**< Array of output data bits or empty. */
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    /** @brief BitMap struct for stuck fails */
    struct BitMapStuckFailS
    {
        IntS    NumRecords;       /**< Integer indicating size of arrays. */
        BoolS1D YOriented;        /**< Array of flags indicating orientation. */
        IntS1D  Ref;              /**< Array of references, X or Y . */
        IntS1D  From;             /**< Array of from, Y or X. */
        IntS1D  To;               /**< Array of to, Y or X. */
        IntS1D  ZVals;            /**< Array of Z addresses . */
        IntS1D  QVals;            /**< Array of output data bits. */
    };
    /** @brief BitMap struct for stuck fails */
    struct BitMapStuckFailM
    {
        IntM    NumRecords;       /**< Integer indicating size of arrays. */
        BoolM1D YOriented;        /**< Array of flags indicating orientation. */
        IntM1D  Ref;              /**< Array of references, X or Y . */
        IntM1D  From;             /**< Array of from, Y or X. */
        IntM1D  To;               /**< Array of to, Y or X. */
        IntM1D  ZVals;            /**< Array of Z addresses . */
        IntM1D  QVals;            /**< Array of output data bits. */
    };
    /** @} */

    // CLASS DECLARATION *******************************************************
    /** @brief %Object for access to bit map setup in %BitMap Tool */
    class BitMap : public Object
    {
       /** @addtogroup BitMapAPIs
        @{
        @ingroup ObjectAccess
        @par Description
        The BitMap object is a reference to an instance of the Unison BitMap
        object as programmed by the BitmapTool. The BitMap object provides a procedural
        API to report and process failures representative of an embedded memory in the
        DUT.
        @newline
        The BitMap object has two interfaces for configuration, two
        interfaces for fail reporting, and two perspectives. The BitMap can be
        associated to a MemoryDescriptor which will configure the BitMap to match the
        attributes of the MemoryDescriptor or the BitMap can be directly configured for
        custom application. The BitMap will report failures in the "raw" which reports
        one for one the number of unique fails the were added or the user can ask for a
        compressed version which is composed of "stuck" fails and the remaining
        "sparse" fails. The BitMap has up to two perspective views, logical (X, Y, Z,
        and Q) and physical (row and column).
        @par Instantiation
        The BitMap object is both an access and a support object, and
        can be created and deleted by the user.
        */
      public:
        BitMap();
        /**
        Initialization constructor
        @par Synopsis
        - BitMap myBitMap(Name);
        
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
                  
        The string initialization constructor is supplied as a convenient way to lookup a Unison object by name.
        This service is functionally the same as the global GetObject() function. If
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
        BitMap bm1 = "L2CacheBM";
        bm1 = "GlobalBM";
        @endcode
        @par See also
        - Object: GetType() - Use of object type enumeration.
        - GetObject() function - Find object with faults enabled.
        */
        BitMap( const Object & );
        /** See @ref BitMap( const Object & ) */
        BitMap( const BitMap & );
        /** See @ref BitMap( const Object & ) */
        explicit BitMap( const MagicVar & );
        /** See @ref BitMap( const Object & ) */
        BitMap( const StringS & );
        /** See @ref BitMap( const Object & ) */
        BitMap( const char * );
        ~BitMap();

        /**
        @anchor BitMapOperEqual "Operator ="
        Operator equal
        @par Synopsis
        - BitMap myBitMap = Name;
        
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
                  
        The operator equal is supplied as a convenient way to lookup a Unison object by name.
        This service is functionally the same as the global GetObject() function. If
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
        BitMap bm1 = "L2CacheBM";
        bm1 = "GlobalBM";
        @endcode
        @par See also
        - Object: GetType() - Use of object type enumeration.
        - GetObject() function - Find object with faults enabled.
        */
        BitMap & operator= ( const Object & );
        /** See @ref BitMapOperEqual */
        BitMap & operator= ( const BitMap & );
        /** @cond OMIT */
        OA_INHERIT_ASSIGN(Object);
        /** @endcond */

        /**
        @par Synopsis
        - int myBitMapID = myBitMap.GetIdentifier ();
        @par Description
                
        The GetIdentifier returns a unique integer that the system
        software assigns to each BitMap. This number provides the user with a way to
        associate a unique number to a BitMap.
                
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
        - ERR0010 - Invalid object.
        @par Examples
        @code
        int bm_id = bm1.GetIdentifier();
        @endcode
        @par See also
        - MemoryDescriptor: GetIdentifier() method - same feature on MemoryDescriptor object.
        */
        int GetIdentifier() const;

        /**
        @par Synopsis
        - MemoryDescriptor myDesc = myBitMap.GetMemoryDescriptor ();
        @par Description
                
        The GetMemoryDescriptor method returns the MemoryDescriptor
        assigned to configure the BitMap or returns an invalid object reference
        indicating that the BitMap is not configured in this manner.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ MemoryDescriptor object reference or a invalid object reference. }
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
        MemoryDescriptor mem1 = bm1.GetMemoryDescriptor();
        @endcode
        @par See also
        - MemoryDescriptor object - various services.
        - SetMemoryDescriptor() method - configuring BitMap using MemoryDescriptor.
        */
        MemoryDescriptor GetMemoryDescriptor() const;
        /**
        @par Synopsis
        - myBitMap.SetMemoryDescriptor (Mem);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ MemoryDescriptor Mem }
             @cell{ I }
             @cell{ Valid MemoryDescriptor object reference. }
          @endrow
        @endtable
        @par Description
                  
        The SetMemoryDescriptor method is used to associate a
        MemoryDescriptor to the BitMap. This action will cause the BitMap to update its
        configuration if needed. The MemoryDescriptor optionally provides the logical
        to physical lookup to the BitMap. If the MemoryDescriptor is configured with a
        logical to physical lookup, the BitMap will automatically create and maintain a
        physical perspective to accompany the logical perspective.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Mem }
             @cell{ valid MemoryDescriptor object reference to associate to the BitMap. An invalid object will cause the method to error. }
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
        bm1.SetMemoryDescriptor(mem1);
        @endcode
        @par See also
        - MemoryDescriptor object - various services.
        - GetMemoryDescriptor() method - get configured MemoryDescriptor.
        */
        void             SetMemoryDescriptor( const MemoryDescriptor& );

        /**
        @par Synopsis
        - BitMapConfiguration myConfig = myBitMap.GetConfiguration ();
        @par Description
                
        The GetConfiguration method returns a BitMapConfiguration
        structure which shows the present configuration of the BitMap object.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                Single site structure:
                - MemoryDescriptor Mem - MemoryDescriptor if applicable.
                - int NumXValues - number of X address values.
                - int NumYValues - number of Y address values.
                - int NumZValues - number of Z address values.
                - int NumQValues - number of Q address values.
                - int NumRowValues - number of row address values.
                - int NumColValues - number of column address values. 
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
        BitMapConfiguration config = bm1.GetConfiguration();
        @endcode
        @par See also
        - SetConfiguration() method - setting explicit configuration.
        - SetMemoryDescriptor() method - setting configuration from MemoryDescriptor.
        */
        BitMapConfiguration GetConfiguration() const;
        /**
        @par Synopsis
        - myBitMap.SetConfiguration (NumXBits, NumYBits, NumZBits, NumQPins);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ int NumXBits }
             @cell{ I }
             @cell{ Integer greater than or equal to zero and less than 32 if NumZBits is zero and NumQBits is one or 16 if not. }
          @endrow
          @startrow
             @cell{ int NumYBits }
             @cell{ I }
             @cell{ Integer greater than or equal to zero and less than 32 if NumZBits is zero and NumQBits is one or 16 if not. }
          @endrow
          @startrow
             @cell{ int NumZBits }
             @cell{ I }
             @cell{ Integer greater than or equal to zero and less than 8. }
          @endrow
          @startrow
             @cell{ int NumQPins }
             @cell{ I }
             @cell{ Integer greater than zero and less than or equal to 256. }
          @endrow
        @endtable
        @par Description
                  
        The SetConfiguration method is used to explicitly set the
        configuration of the BitMap. This method is used in place of the
        SetMemoryDescriptor and will disassociate any MemoryDescriptor that is
        presently associated with the BitMap. The interface to the physical perspective
        is only supported through the MemoryDescriptor. The user can use this interface
        to create a physical BitMap using X and Y representative of row and column as
        long as there are no Z address definitions and the number of output data bits
        is set to one.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumXBits }
             @cell{ Integer value representing the number of X addresses. Two to the power of this value will define the number of possible values for the bus. If this value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ NumYBits }
             @cell{ Integer value representing the number of Y addresses. Two to the power of this value will define the number of possible values for the bus. If this value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ NumZBits }
             @cell{ Integer value representing the number of Z addresses. Two to the power of this value will define the number of possible values for the bus. If this value is out of range the method will error. }
          @endrow
          @startrow
             @cell{ NumQPins }
             @cell{ Integer value representing the number of output data pins. If this value is out of range the method will error. }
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
        mem1.SetConfiguration(4, 6, 2, 32);
        @endcode
        @par See also
        - SetMemoryDescriptor() method - setting configuration from MemoryDescriptor.
        - GetConfiguration() method - read present configuration.
        */
        void SetConfiguration( int NumXBits, int NumYBits, int NumZBits, int NumQPins );

        /**
        @par Synopsis
        - myBitMap.Reset ();
        @par Description
                
        The Reset method will reset the BitMap to zero failures, making
        it ready to start collection of failures. All active sites and both
        perspectives will be reset.
                
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        @par Examples
        @code
        bm1.Reset();
        @endcode
        @par See also
        - AddFail() method - adding explicit failures.
        */
        void Reset();
        /**
        @par Synopsis
        - int myFailCount = myBitMap.AddFail (Site, XVal, YVal, ZVal, QVal);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ SITE Site }
             @cell{ I }
             @cell{ A value between SITE_1 and the value returned from the GetLargestSite method of the LoadedSites or the present program. }
          @endrow
          @startrow
             @cell{ int XVal }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumXValues field from the GetConfiguration method. }
          @endrow
          @startrow
             @cell{ int YVal }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumYValues field from the GetConfiguration method. }
          @endrow
          @startrow
             @cell{ int ZVal }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumZValues field from the GetConfiguration method. }
          @endrow
          @startrow
             @cell{ int QVal }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned in the NumQValues field from the GetConfiguration method. }
          @endrow
        @endtable
        @par Description
                  
        The AddFail method is used to add a logical failure to the
        BitMap on a specified site using the specified X, Y, and Z addresses and an
        output data bit. If the BitMap is configured for a physical perspective this
        method will automatically transform the X, Y, Z, and Q values into row and
        column addresses and add the failure to the physical perspective. The method
        returns the number of unique raw failures after the addition of this failure.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Site  }
             @cell{ SITE enumerated indicating the site to add the failure to. }
          @endrow
          @startrow
             @cell{ XVal }
             @cell{ Integer representing the value of the X address of the failure. }
          @endrow
          @startrow
             @cell{ YVal }
             @cell{ Integer representing the value of the Y address of the failure. }
          @endrow
          @startrow
             @cell{ ZVal }
             @cell{ Integer representing the value of the Z address of the failure. }
          @endrow
          @startrow
             @cell{ QVal }
             @cell{ Integer representing the value of the output data pin of the failure. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer representing the number of unique raw failures on the specified site after this failure was added. }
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
        int num_fails = bm1.AddFail(SITE_2, 23, 505, 1, 21);
        @endcode
        @par See also
        - Reset() method - reset all failures.
        - AccumulateFails() method - accumulate failures between BitMap objects.
        */
        int  AddFail( SITE Site, int XVal, int YVal, int ZVal, int QVal );

        /**
        @par Synopsis
        - IntM myFailCount = myBitMap.GetNumberOfRawFails (View)
        - int myFailCount = myBitMap.GetNumberOfRawFails (Site, View);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ SITE Site }
             @cell{ I }
             @cell{ A value between SITE_1 and the value returned from the GetLargestSite method of the LoadedSites or the present program. }
          @endrow
          @startrow
             @cell{ BitMapViewS View  }
             @cell{ I }
             @startcell
                #BITMAP_VIEW enumerated, one of:
                - #BITMAP_LOGICAL - logical (X, Y, Z, Q) perspective.
                - #BITMAP_PHYSICAL - physical (row, column) perspective. 
             @endcell
          @endrow
        @endtable
        @par Description
                     
        The NumberOfRawFails method returns the number of unique
        failures that have been added to the BitMap on the specified site.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Site  }
             @cell{ Optional SITE enumerated indicating the site to read failures from. }
          @endrow
          @startrow
             @cell{ View }
             @cell{ BitMapViewS enumeration indicating the perspective to be read from\, logical or physical. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell
                Integer value representing the number of unique failures on the specified 
                site and perspective or multisite Integer indicating the number of failures on all sites. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0009 - Invalid site.
        - ERR0002 - Invalid parameter.
        @par Examples
        @code
        int num_fails = bm1.GetNumberOfRawFails(SITE_1, BITMAP_PHYSICAL);
        @endcode
        @par See also
        - GetRawFails() method - get the failure data on the BitMap.
        */
        IntM GetNumberOfRawFails( const BitMapViewS& View ) const;
        /** See @ref GetNumberOfRawFails() */
        int  GetNumberOfRawFails( SITE Site, const BitMapViewS& View ) const;

        /**
        @par Synopsis
        - Integer mySparseCount = myBitMap.GetNumberOfSparseFails (View);
        - int mySparseCount = myBitMap.GetNumberOfSparseFails (Site, View);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ SITE Site }
             @cell{ I }
             @cell{ A value between SITE_1 and the value returned from the GetLargestSite method of the LoadedSites or the present program. }
          @endrow
          @startrow
             @cell{ BitMapViewS View  }
             @cell{ I }
             @startcell
                #BITMAP_VIEW enumerated\, one of:
                - #BITMAP_LOGICAL - logical (X, Y, Z, Q) perspective.
                - #BITMAP_PHYSICAL - physical (row, column) perspective. 
             @endcell
          @endrow
        @endtable
        @par Description
                     
        The NumberOfSparseFails method returns the number of remaining
        sparse failures after a compression of the BitMap failures. The BitMap marks
        the specified dirty every time a failure is added. When a query is made for
        sparse or stuck failures on a specified site and that site is marked dirty, the
        BitMap will automatically attempt to compress the failures. The compression is
        to find stuck rows or columns (greater than a single contiguous failure) and
        create a stuck failure. The remaining sparse failures are reported in the
        sparse failure methods.<br>
        It should be noted that the compression can take a measurable
        amount of time depending upon the configuration. Care should be taken to call this
        service only when you want to use the feature.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Site  }
             @cell{ Optional SITE enumerated indicating the site to read failures from. }
          @endrow
          @startrow
             @cell{ View }
             @cell{ BitMapViewS enumeration indicating the perspective to be read from\, logical or physical. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                Integer value representing the number of unique failures on the specified site and 
                perspective or multisite Integer indicating the number of failures on all sites. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0009 - Invalid site.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        int num_sparse = bm1.GetNumberOfSparseFails(SITE_1, BITMAP_LOGICAL);
        @endcode
        @par See also
        - GetNumberOfRawFails() method - non compressed failures.
        - GetSparseFails() method - get the sparse failure data.
        */
        IntM GetNumberOfSparseFails( const BitMapViewS& View ) const;
        /** See @ref GetNumberOfSparseFails() */
        int  GetNumberOfSparseFails( SITE Site, const BitMapViewS& View ) const;

        /**
        @par Synopsis
        - IntM myStuckCount = myBitMap.GetNumberOfStuckFails (View);
        - int myStuckCount = myBitMap.GetNumberOfStuckFails (Site, View);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ SITE Site }
             @cell{ I }
             @cell{ A value between SITE_1 and the value returned from the GetLargestSite method of the LoadedSites or the present program. }
          @endrow
          @startrow
             @cell{ BitMapViewS View  }
             @cell{ I }
             @startcell 
                #BITMAP_VIEW enumerated, one of:
                - #BITMAP_LOGICAL - logical (X, Y, Z, Q) perspective.
                - #BITMAP_PHYSICAL - physical (row, column) perspective. 
             @endcell
          @endrow
        @endtable
        @par Description
                     
        The GetNumberOfStuckFails method returns the number of stuck
        fail records after a compression of the BitMap failures. The BitMap marks the
        specified dirty every time a failure is added. When a query is made for sparse
        or stuck failures on a specified site and that site is marked dirty, the BitMap
        will automatically attempt to compress the failures. The compression is to find
        stuck rows or columns (greater than a single contiguous failure) and create a
        stuck failure. The remaining sparse failures are reported in the sparse failure
        methods.<br>
        It should be noted that the compression can take a measurable
        amount of time depending upon the configuration. Care should be taken to call
        this service only when you want to use the feature.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Site  }
             @cell{ Optional SITE enumerated indicating the site to read failures from. }
          @endrow
          @startrow
             @cell{ View }
             @cell{ BitMapViewS enumeration indicating the perspective to be read from\, logical or physical. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell
                Integer value representing the number of unique failures on the specified site and 
                perspective or multisite Integer indicating the number of failures on all sites. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0009 - Invalid site.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        int num_stuck = bm1.GetNumberOfStuckFails(SITE_1, BITMAP_PHYSICAL);
        @endcode
        @par See also
        - GetNumberOfRawFails() method - non compressed failures.
        - GetStuckFails() method - get stuck failure records.
        */
        IntM GetNumberOfStuckFails( const BitMapViewS& View ) const;
        /** See @ref GetNumberOfStuckFails() */
        int  GetNumberOfStuckFails( SITE Site, const BitMapViewS& View ) const;

        /**
        @par Synopsis
        - BitMapSparseFailM myFails = myBitMap.GetRawFails (View, MaxFails);
        - BitMapSparseFailS myFails = myBitMap.GetRawFails (Site, View, MaxFails);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ SITE Site }
             @cell{ I }
             @cell{ A value between SITE_1 and the value returned from the GetLargestSite method of the LoadedSites or the present program. }
          @endrow
          @startrow
             @cell{ BitMapViewS View  }
             @cell{ I }
             @startcell 
                #BITMAP_VIEW enumerated\, one of:
                - #BITMAP_LOGICAL - logical (X\, Y\, Z\, Q) perspective.
                - #BITMAP_PHYSICAL - physical (row\, column) perspective. 
             @endcell
          @endrow
          @startrow
             @cell{ int MaxFails }
             @cell{ I }
             @cell{ Integer value greater than zero or negative one (-1). }
          @endrow
        @endtable
        @par Description
                  
        The GetRawFails method will return a structure containing a set
        of arrays indicating all the fails on the optionally specified site. If the
        method without the Site parameter is called, all active sites will be stuffed
        into the arrays with their respective values.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Site  }
             @cell{ Optional SITE enumerated indicating the site to read failures from. }
          @endrow
          @startrow
             @cell{ View }
             @cell{ BitMapViewS enumeration indicating the perspective to be read from\, logical or physical. }
          @endrow
          @startrow
             @cell{ MaxFails }
             @cell{ Integer indicating the maximum number of fails to return before giving up. If this value is set to negative one (-1) the method will return all failures. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                Multisite structure:
                - IntS NumRecords - Integer indicating size of arrays.
                - IntS1D XVals - Array of X addresses or row addresses.
                - IntS1D YVals - Array of Y addresses or column addresses.
                - IntS1D ZVals - Array of Z addresses or empty.
                - IntS1D QVals - Array of output data bits or empty. If the requested view is physical the ZVals and QVals arrays will be empty, 
                  the failing row addresses will be in the XVals arra\, and the failing column addresses will be in the YVals array. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0009 - Invalid site.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        BitMapSparseFailM fails = bm1.GetRawFails(BITMAP_LOGICAL);
        @endcode
        @par See also
        - GetNumberOfRawFails() method - get number of unique failures.
        */
        BitMapSparseFailM GetRawFails( const BitMapViewS& View, int MaxFails ) const;
        /** See @ref GetRawFails() */
        BitMapSparseFailS GetRawFails( SITE Site, const BitMapViewS& View, int MaxFails ) const;

        /**
        @par Synopsis
        - BitMapSparseFailM myFails = myBitMap.GetSparseFails (View);
        - BitMapSparseFailS myFails = myBitMap.GetSparseFails (Site, View);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ SITE Site }
             @cell{ I }
             @cell{ A value between SITE_1 and the value returned from the GetLargestSite method of the LoadedSites or the present program. }
          @endrow
          @startrow
             @cell{ BitMapViewS View  }
             @cell{ I }
             @startcell
                #BITMAP_VIEW enumerated, one of:
                - #BITMAP_LOGICAL - logical (X, Y, Z, Q) perspective.
                - #BITMAP_PHYSICAL - physical (row, column) perspective. 
             @endcell
          @endrow
        @endtable
        @par Description
                     
        The GetSparseFails method will return a structure containing a
        set of arrays indicating all the remaining fails on the optionally specified
        site. If the method without the Site parameter is called, all active sites will
        be stuffed into the arrays with their respective values.
        The BitMap marks the specified dirty every time a failure is
        added. When a query is made for sparse or stuck failures on a specified site
        and that site is marked dirty, the BitMap will automatically attempt to
        compress the failures. The compression is to find stuck rows or columns
        (greater than a single contiguous failure) and create a stuck failure. The
        remaining sparse failures are reported in the sparse failure methods.
        It should be noted that the compression can take a measurable
        amount of time depending upon the configuration. Care should be taken to call
        this service only when you want to use the feature.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Site  }
             @cell{ Optional SITE enumerated indicating the site to read failures from. }
          @endrow
          @startrow
             @cell{ View }
             @cell{ BitMapViewS enumeration indicating the perspective to be read from\, logical or physical. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                Multisite structure:
                - IntS NumRecords - Integer indicating size of arrays.
                - IntS1D XVals - Array of X addresses or row addresses.
                - IntS1D YVals - Array of Y addresses or column addresses.
                - IntS1D ZVals - Array of Z addresses or empty.
                - IntS1D QVals - Array of output data bits or empty. If the requested view is physical the ZVals and QVals arrays will be empty, the failing row addresses will be in the XVals array\, and the failing column addresses will be in the YVals array. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0009 - Invalid site.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        BitMapSparseFailM sparse = bm1.GetSparseFails(BITMAP_PHYSICAL);
        @endcode
        @par See also
        - GetNumberOfSparseFails() method - get number of sparse fails.
        - GetStuckFails() method - get stuck failures.
        */
        BitMapSparseFailM GetSparseFails( const BitMapViewS& View ) const;
        /** See @ref GetSparseFails() */
        BitMapSparseFailS GetSparseFails( SITE Site, const BitMapViewS& View ) const;

        /**
        @par Synopsis
        - BitMapStuckFailM myFails = myBitMap.GetStuckFails (View);
        - BitMapStuckFailS myFails = myBitMap.GetStuckFails (Site, View);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ SITE Site }
             @cell{ I }
             @cell{ A value between SITE_1 and the value returned from the GetLargestSite method of the LoadedSites or the present program. }
          @endrow
          @startrow
             @cell{ BitMapViewS View  }
             @cell{ I }
             @startcell 
               #BITMAP_VIEW enumerated, one of:
                - #BITMAP_LOGICAL - logical (X, Y, Z, Q) perspective.
                - #BITMAP_PHYSICAL - physical (row, column) perspective. 
             @endcell
          @endrow
        @endtable
        @par Description
                     
        The GetStuckFails method will return a structure containing a
        set of arrays indicating the stuck fails on the optionally specified site. If
        the method without the Site parameter is called, all active sites will be
        stuffed into the arrays with their respective values. The BitMapStuckFailM
        structure returns a set of arrays that indicate a stuck failure in the form of
        an orientation (X or Y reference), a reference value, a stuck from value, and a
        stuck to value.@newline
        The BitMap marks the specified dirty every time a failure is
        added. When a query is made for sparse or stuck failures on a specified site
        and that site is marked dirty, the BitMap will automatically attempt to
        compress the failures. The compression is to find stuck rows or columns
        (greater than a single contiguous failure) and create a stuck failure. The
        remaining sparse failures are reported in the sparse failure methods.@newline
        It should be noted that the compression can take a measurable
        amount of time depending upon the configuration. Care should be taken to call
        this service only when you want to use the feature.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Site  }
             @cell{ Optional SITE enumerated indicating the site to read failures from. }
          @endrow
          @startrow
             @cell{ View }
             @cell{ BitMapViewS enumeration indicating the perspective to be read from\, logical or physical. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell
                Multisite structure:
                - IntS NumRecords - Integer indicating size of arrays.
                - BoolS1D YOriented - Array of flags indicating orientation, true indicating Y (column) orientation, false indicating X (row).
                - IntS1D Ref - Array of references, X or Y depending upon YOriented parameter.
                - IntS1D From - Array of from, Y or X depending upon YOriented parameter.
                - IntS1D To - Array of to, Y or X depending upon YOriented parameter.
                - IntS1D ZVals - Array of Z addresses or empty.
                - IntS1D QVals - Array of output data bits or empty. If the requested view is physical the ZVal and QVal arrays will be empty, the failing row addresses will be in the X values, and the failing column addresses will be in the Y values. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0009 - Invalid site.
        - ERR0002 - Invalid parameter
        @par Examples
        @code
        BitMapStuckFailM stuck = bm1.GetStuckFails(BITMAP_PHYSICAL);
        @endcode
        @par See also
        - GetNumberOfStuckFails() method - get number of stuck fails.
        - GetSparseFails() method - get sparse fails.
        */

        BitMapStuckFailM GetStuckFails( const BitMapViewS& View ) const;
        /** See @ref GetStuckFails() */
        BitMapStuckFailS GetStuckFails( SITE Site, const BitMapViewS& View ) const;

        /**
        @par Synopsis
        - myBitMap.AccumulateFails (From);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ BitMap From }
             @cell{ I }
             @cell{ Valid BitMap object. }
          @endrow
        @endtable
        @par Description
                  
        The AccumulateFails method is used to accumulate failures from
        another BitMap into this BitMap. The method will accumulate on all active sites
        and all perspectives.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ From }
             @cell{ BitMap object to accumulate failures from. }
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
        bm1.AccumulateFails(bm2);
        @endcode
        @par See also
        - Reset() method - reset all failures.
        */
        void AccumulateFails( const BitMap & From );

        /**
        @par Synopsis
        - bool successful = myBitMap.SaveToCache (FileName);
        - bool successful = myBitMap.SaveToCache (FileName, Path);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS FileName }
             @cell{ I }
             @cell{ Valid StringS variable at least one character long.  }
          @endrow
          @startrow
             @cell{ StringS Path }
             @cell{ I }
             @cell{ Valid StringS variable pointing to a valid path on the network. }
          @endrow
        @endtable
        @par Description
                  
        The SaveToCache method will save a BitMap into a binary
        representation on disk so it can be loaded back later and examined. If the user
        does not specify the Path variable the file will be saved in the same directory
        as the test program was loaded from.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileName }
             @cell{ Name of file to save BitMap to. }
          @endrow
          @startrow
             @cell{ Path }
             @cell{ Optional name of path to save file into. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Bool indicating the success of the save\, true if the file was created and false if it was not. }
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
        if (bm1.SaveToCache("L2CacheBM.cache")) {
        }
        @endcode
        @par See also
        - LoadFromCache() method - loading saved cache into a BitMap.
        */
        bool SaveToCache( const StringS & FileName ) const;
        /** See @ref SaveToCache() */
        bool SaveToCache( const StringS & FileName, const StringS & Path ) const;

        /**
        @par Synopsis
        - bool successful = myBitMap.LoadFromCache (FileName);
        - bool successful = myBitMap.LoadFromCache (FileName, Path);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS FileName }
             @cell{ I }
             @cell{ Valid StringS variable at least one character long.  }
          @endrow
          @startrow
             @cell{ StringS Path }
             @cell{ I }
             @cell{ Valid StringS variable pointing to a valid path on the network. }
          @endrow
        @endtable
        @par Description
                  
        The LoadFromCache method will load a saved binary BitMap into
        BitMap object. If the user does not specify the Path variable the file will be
        loaded from the same directory as the test program was loaded from.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileName }
             @cell{ Name of file to load BitMap from. }
          @endrow
          @startrow
             @cell{ Path }
             @cell{ Optional name of path to load file from. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Bool indicating the success of the load\, true if the file was found and loaded and false if it was not. }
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
        if (bm1.LoadFromCache("L2Cache.cache")) {
        }
        @endcode
        @par See also
        - SaveToCache() method - save a BitMap to a binary file.
        */
        bool LoadFromCache( const StringS & FileName );
        /** See @ref LoadFromCache() */
        bool LoadFromCache( const StringS & FileName, const StringS & Path );

        /**
        Find
        @par Synopsis
        - BitMap myBitMap = BitMap::Find(Name);
        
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
                  
        The Find static method is used to look up a Unison BitMap
        based on a specified name.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Name of Unison BitMap to look up in the form of a StringS structured variable. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                Variable of type BitMap which will be either invalid or a valid reference to the requested BitMap. 
                If the Name parameter matches a Unison object of a different type than BitMap, 
                an invalid object reference will be returned. 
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
        BitMap bm1 = BitMap::Find("L2CacheBM");
        @endcode
        @par See also
        - FindObject function - Look up of an existing object by name.
        */
        static BitMap Find( const StringS & ); // finds an object by name
        /** See @ref Find() */
        static BitMap Find( const char * );    // finds an object by name

        /**
        @par Synopsis 
        - BitMap myBitMap = BitMap::Create();
        - BitMap myBitMap = BitMap::Create(Name); 
        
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
                  
        The Create method is used to create a BitMap in the role of
        support object, optionally based on a specified name. Any Unison object
        created as a result of this function will not be saved in the program ASCII
        source. If a named version of the BitMap is created it can be viewed during the
        session using the BitmapTool. 
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @startcell 
                Optional name of BitMap to create in the form of a StringS structured variable. If the 
                Name parameter is not supplied the Unison version of the object will be created as a 
                temporary and automatically deleted once the BitMap variable goes out of scope. If the 
                name is supplied, the Unison BitMap object will not be automatically deleted so it 
                can be found later. 
             @endcell
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                Variable of type BitMap which will be either invalid or a valid reference to the 
                requested BitMap. If any error occurs in the creation due to the input parameters, an invalid 
                object reference will be returned. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0012 - String already in use.
        @par Examples
        @code
        BitMap bm1 = BitMap::Create();
        @endcode
        @par See also
        - FindBitMap() function - look up of an existing BitMap by name.
        - DeleteObject() function - delete a support object.
        */
        static BitMap Create();
        /** See @ref Create() */
        static BitMap Create( const StringS & );
        /** See @ref Create() */
        static BitMap Create( const char* );

       /** @} */

      private:
    };

    // FUNCTION DECLARATION ****************************************************
    /**
    @par Synopsis 
    - BitMap myBitMap = CreateBitMap ();
    - BitMap myBitMap = CreateBitMap (Name); 
    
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
              
    The CreateBitMap method is used to create a BitMap in the role of
    support object, optionally based on a specified name. Any Unison object
    created as a result of this function will not be saved in the program ASCII
    source. If a named version of the BitMap is created it can be viewed during the
    session using the BitmapTool.
               
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @startcell 
            Optional name of BitMap to create in the form of a StringS structured variable. If the 
            Name parameter is not supplied the Unison version of the object will be created as a 
            temporary and automatically deleted once the BitMap variable goes out of scope. If the 
            name is supplied, the Unison BitMap object will not be automatically deleted so it 
            can be found later. 
         @endcell
      @endrow
      @startrow
         @cell{ Return }
         @startcell 
            Variable of type BitMap which will be either invalid or a valid reference to the 
            requested BitMap. If any error occurs in the creation due to the input parameters, an invalid 
            object reference will be returned. 
         @endcell
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0012 - String already in use.
    @par Examples
    @code
    BitMap bm1 = CreateBitMap();
    @endcode
    @par See also
    - FindBitMap() function - look up of an existing BitMap by name.
    - DeleteObject() function - delete a support object.
    */
    BitMap CreateBitMap();
    /** See @ref CreateBitMap() */
    BitMap CreateBitMap( const StringS & );
    /** See @ref CreateBitMap() */
    BitMap CreateBitMap( const char* );

} // namespace of UTL

//------------------------------------------------------------------------------


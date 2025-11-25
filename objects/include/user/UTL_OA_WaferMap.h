////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  WaferMap.h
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
#include "UTL_OA_Bin.h"

// UTL namespace
namespace UTL
{
    /** @file
    @brief Defines @ref WaferMapAPIs "WaferMap" object APIs */
	/**
   	    @defgroup WaferMapAPIs WaferMap
        @{
	    @ingroup ObjectAccess
                
    For more information on the WaferMap object, refer to the
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_WafermapTool">Wafermap Tool</a>
    documentation.
	*/
	
    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************
    enum WAFER_DIRECTION
    {
       WAFER_DIR_NONE,        ///< Undefined direction.
       WAFER_DIR_LEFT,        ///< Incrementing left.
       WAFER_DIR_RIGHT,       ///< Incrementing right.
       WAFER_DIR_TOP,         ///< Incrementing up.
       WAFER_DIR_BOTTOM       ///< Incrementing down. 
    };

    //--------------------------------------------------------------------------
    enum WAFER_STATE
    {
       WAFER_NOT_TESTED,      ///< This die was not tested.
       WAFER_DIE_FAILED,      ///< This die failed.
       WAFER_DIE_PASSED       ///< This die passed.
    };

    //--------------------------------------------------------------------------
    typedef EnumS<WAFER_DIRECTION>      WaferDirectionS;
    typedef EnumS<WAFER_STATE>          WaferStateS;

    // STRUCT DECLARATIONS *****************************************************
   /** @brief Struct used in WaferMap objects */
    struct WaferPoint
    {
          int         XCoord;           ///< X axis coordinate.
          int         YCoord;           ///< Y axis coordinate.
          WAFER_STATE State;            ///< NotTested, fail, or pass.
          SITE        Site;             ///< Site number.
          unsigned    SerialNumber;     ///< Serial number.
          int         HWBin;            ///< Hardware bin number.
          Bin         SWBin;            ///< Software bin object.
    };

    // CLASS DECLARATION *******************************************************
	
    /** @brief %Object used for wafer-prober die site maps */
    class WaferMap : public Object
    {
        public:
            /**
            @par Synopsis
            
            - WaferMap myWaferMap(Name);
            - WaferMap myWaferMap = Name;
            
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
            
            The string initialization constructor and operator equal string
            method are supplied as a convenient way to lookup a Unison
            object by name. These services are functionally the same as
            the global GetObject() function. If the Unison object is not
            found they will fault, forcing the developer to fix the situation.
            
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
            
            @par Errors
            
            - ERR0013 - Object not found.
            
            - ERR0014 - Object does not match type.
            
            @par Examples
            
            @code
WaferMap wafer1 = "Wafer1";
wafer1 = "Wafer2";
            @endcode
            
            @par See Also
            
            -  GetType() - Use of object type enumeration.
            -  GetObject() - Find object with faults enabled.
            */

            WaferMap();

            /** See @ref WaferMap() */
            WaferMap( const Object & );

            /** See @ref WaferMap() */
            WaferMap( const WaferMap & );

            /** See @ref WaferMap() */
            explicit WaferMap( const MagicVar & );

            /** See @ref WaferMap() */
            WaferMap( const StringS & );

            /** See @ref WaferMap() */
            WaferMap( const char * );
            ~WaferMap();

            WaferMap & operator= ( const Object & );
            WaferMap & operator= ( const WaferMap & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

          /**
          @par Synopsis
          
          - StringS substrate_type = myWaferMap.GetSubstrateType ();
          
          @par Description
          
          The GetSubstrateType method will return the a string representing the Wafer
          type of substrate under test. The current supported substrate types are Wafer,
          Strip, or Tray.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ StringS variable indicating the substrate type. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
StringS type = wafer1.GetSubstrateType();
          @endcode
          
          @par See Also
          
          - GetWaferHeight() - Get the height of wafer.
          - GetWaferWidth() - Get the width of wafer.
          */
          const StringS GetSubstrateType () const;

          /**
          @par Synopsis
          
          - FloatS myWaferSize = myWaferMap.GetWaferSize ();
          
          @par Description
          
          The GetWaferSize method will return the diameter of the wafer. The units of the returned variable
          will contain the units specified for the WaferMap.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ FloatS variable indicating the diameter and units of the wafer. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
FloatS diameter = wafer1.GetWaferSize();
          @endcode
          
          @par See Also
          
          - GetWaferHeight() - Get the height of wafer.
          - GetWaferWidth() - Get the width of wafer.
          */
          const FloatS GetWaferSize () const;

          /**
          @par Synopsis
          
          - FloatS myDieHeight = myWaferMap.GetDieHeight ();
          
          @par Description
          
          The GetDieHeight method will return height of the die under test. Previously
          this method was called GetWaferHeight which is incorrect for what the method
          returns so that method has be depricated. Please move to GetDieHeight when
          in engineering mode.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ FloatS variable indicating the height and units of the die. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
FloatS die_height = wafer1.GetDieHeight();
          @endcode
          
          @par See Also
          
          - GetWaferSize() - Get the diameter of wafer.
          - GetDieWidth() - Get the width of die.
          */
          const FloatS GetDieHeight() const;
          const FloatS GetWaferHeight() const;      // Deprecated, please use GetDieHeight method

          /**
          @par Synopsis
          
          - FloatS myDieWidth = myWaferMap.GetDieWidth ();
          
          @par Description
          
          The GetDieWidth method will return height of the die under test. Previously
          this method was called GetWaferWidth which is incorrect for what the method
          returns so that method has be depricated. Please move to GetDieWidth when
          in engineering mode.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ FloatS variable indicating the width and units of the die. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
FloatS die_width = wafer1.GetDieWidth()
          @endcode
          
          @par See Also
          
          - GetWaferSize() - Get the diameter of wafer.
          - GetDieHeight() - Get the height of die.
          */
          const FloatS GetDieWidth() const;
          const FloatS GetWaferWidth() const;     // Deprecated, please use GetDieHeight method

          /**
          @par Synopsis
          
          - UnsignedS num = myWaferMap.GetNumberDieX();
          
          @par Description
          
          The GetNUmberOfDieX method will return the number die on the X axis. This parameter
          is typically used for Strip or Tray test. 
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ UnsignedS variable indicating the number of die on the X axis. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
UnsignedS num_die_x = wafer1.GetNumberDieX();
          @endcode
          
          @par See Also

          - GetNumberDieY() - Get number of die on Y axis
          
          */
          const UnsignedS GetNumberDieX() const;
          /**
          @par Synopsis
          
          - UnsignedS num = myWaferMap.GetNumberDieY();
          
          @par Description
          
          The GetNUmberOfDieY method will return the number die on the Y axis. This parameter
          is typically used for Strip or Tray test. 
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ UnsignedS variable indicating the number of die on the Y axis. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
UnsignedS num_die_y = wafer1.GetNumberDieY();
          @endcode
          
          @par See Also

          - GetNumberDieX() - Get number of die on X axis
          
          */
          const UnsignedS GetNumberDieY() const;

          /**
          @par Synopsis
          
          - StringS origin = myWaferMap.GetOriginLocation ();
          
          @par Description
          
          The GetOriginLocation method will return the a string representing the Strip
          origin. The current supported origin locations are LowerLeft, UpperRight,
          UpperLeft, LowerRight, or Center.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ StringS variable indicating the orign location, one of LowerLeft, UpperRight, UpperLeft, LowerRight, or Center. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
StringS origin = wafer1.GetOriginLocation();
          @endcode
          
          @par See Also
          
          - GetOrientation() - Get wafer orientation.
          */
          const StringS GetOriginLocation () const;

          /**
          @par Synopsis
          
          - WaferDescriptionS myWaferFlat = myWaferMap.GetOrientation ();
          
          @par Description
          
          The GetOrientation method will return the direction to the wafer "flat".
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @startcell 
                          #WAFER_DIRECTION enum: 
                           - #WAFER_DIR_NONE 
                           - #WAFER_DIR_LEFT 
                           - #WAFER_DIR_RIGHT
                           - #WAFER_DIR_TOP 
                           - #WAFER_DIR_BOTTOM
                           @endcell
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
WaferDescriptionS dir = wafer1.GetOrientation();
          @endcode
          
          @par See Also
          
          - GetXDirection() - get the direction of X axis.
          - GetYDirection() - get the direction of Y axis.
          */
          const WaferDirectionS GetOrientation() const;

          /**
          @par Synopsis
          
          - IntS my1stDieX = myWaferMap.GetFirstDieXCoord ();
          
          @par Description
          
          The GetFirstDieXCoord method will return first die tested X coordinate of the WaferMap object.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ Integer value X coordinate of the first tested die. If the value is not specified the method will return #UTL_VOID. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
IntS center_x = wafer1.GetFirstDieXCoord();
          @endcode
          
          @par See Also
          
          - GetFirstDieYCoord() - Get the Y coord of first die.
          */
          const IntS GetFirstDieXCoord() const;

          /**
          @par Synopsis
          
          - IntS my1stDieY = myWaferMap.GetFirstDieYCoord ();
          
          @par Description
          
          The GetFirstDieYCoord method will return first die tested Y coordinate of the WaferMap object.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ Integer value Y coordinate of the first tested die. If the value is not specified the method will return #UTL_VOID. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
IntS center_x = wafer1.GetFirstDieYCoord();
          @endcode
          
          @par See Also
          
          - GetFirstDieXCoord() - Get the X coord of first die.
          */
          const IntS GetFirstDieYCoord() const;

          /**
          @par Synopsis
          
          - IntS my1stDieX = myWaferMap.GetFirstDieXPosition ();
          
          @par Description
          
          The GetFirstDieXPosition method will return first die tested X position of the WaferMap object.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ Integer value X position of the first tested die. If the value is not specified the method will return #UTL_VOID. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
IntS center_x = wafer1.GetFirstDieXPosition();
          @endcode
          
          @par See Also
          
          - GetFirstDieYPosition() - Get the Y position of first die.
          */
          const IntS GetFirstDieXPosition() const;

          /**
          @par Synopsis
          
          - IntS my1stDieY = myWaferMap.GetFirstDieYPosition ();
          
          @par Description
          
          The GetFirstDieYPosition method will return first die tested Y position of the WaferMap object.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ Integer value Y position of the first tested die. If the value is not specified the method will return #UTL_VOID. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
IntS center_x = wafer1.GetFirstDieYPosition();
          @endcode
          
          @par See Also
          
          - GetFirstDieXPosition() - Get the X position of first die.
          */
          const IntS GetFirstDieYPosition() const;

          /**
          @par Synopsis
          
          - int myWaferXCount = myWaferMap.GetNumberOfXPoints ();
          
          @par Description
          
          The GetNumberOfXPoints method will return the number of points on the X axis of the WaferMap object.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Returned }
               @cell{ Integer value indicating the number of points on the X axis of the WaferMap object. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
int num_x = wafer1.GetNumberOfXPoints();
          @endcode
          
          @par See Also
          
          - GetNumberOfYPoints() - Get the number of points on the Y axis.
          */
          int GetNumberOfXPoints() const;
          /**
          @par Synopsis
          
          - WaferDirectionS myWaferXDir = myWaferMap.GetXDirection ();
          
          @par Description
          
          The GetXDirection method will return the physical direction that
          the die increment will ascend the X axis as the wafer is tested.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Return }
               @startcell 
			   #WAFER_DIRECTION enum: 
			   - #WAFER_DIR_NONE 
			   - #WAFER_DIR_LEFT 
			   - #WAFER_DIR_RIGHT
			   - #WAFER_DIR_TOP 
			   - #WAFER_DIR_BOTTOM
			   @endcell
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          @par Examples
          
          @code
WaferDirectionS xdir = wafer1.GetXDirection();
          @endcode
          
          @par See Also
          
          - GetYDirection() - get the direction of Y axis.
          */
          WaferDirectionS GetXDirection() const;

          /**
          @par Synopsis
          
          - int myWaferYCount = myWaferMap.GetNumberOfYPoints ();
          
          @par Description
          
          The GetNumberOfYPoints method will return the number of points on the Y axis of the WaferMap object.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @emptycell
               @cell{ Integer value indicating the number of points on the X axis of the WaferMap object. }
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          - ERR0002 - Invalid parameter
          
          @par Examples
          
          @code
int num_y = wafer1.GetNumberOfYPoints();
          @endcode
          
          @par See Also
          
          - GetNumberOfXPoints() - Get the number of points on the X axis.
          */
          int GetNumberOfYPoints() const;
          /**
          @par Synopsis
          
          - WaferDirectionS myWaferYDir = myWaferMap.GetYDirection ();
          
          @par Description
          
          The GetYDirection method will return the physical direction that
          the die increment will ascend the Y axis as the wafer is tested.
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Return }
               @startcell
               #WAFER_DIRECTION enum: 
			   - #WAFER_DIR_NONE
			   - #WAFER_DIR_LEFT 
			   - #WAFER_DIR_RIGHT
			   - #WAFER_DIR_TOP 
			   - #WAFER_DIR_BOTTOM
			   @endcell
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          - ERR0002 - Invalid parameter
          
          @par Examples
          
          @code
WaferDirectionS ydir = wafer1.GetYDirection();
          @endcode
          
          @par See Also
          
          - GetXDirection() - get the direction of X axis.
          */
          WaferDirectionS GetYDirection() const;

          /**
          @par Synopsis
          
          - int myWaferTestCount = myWaferMap.GetNumberOfTestedPoints ();
          
          @par Description
          
           
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @emptycell
               @emptycell
            @endrow
            @startrow
               @emptycell
               @emptycell
            @endrow
            @startrow
               @emptycell
               @emptycell
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          - ERR0002 - Invalid parameter
          
          @par See Also
          
          */
          int GetNumberOfTestedPoints() const;
          /**
          @par Synopsis
          
          - int myWaferPointCount = myWaferMap.GetNumberOfPoints ();
          
          @par Description
          
           
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @emptycell
               @emptycell
            @endrow
            @startrow
               @emptycell
               @emptycell
            @endrow
            @startrow
               @emptycell
               @emptycell
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          - ERR0002 - Invalid parameter
          
          @par See Also
          
          */
          int GetNumberOfPoints() const;
          /**
          @par Synopsis
          
          - WaferPoint myWaferPoint = myWaferMap.GetPoint (int Index);
          
          @starttable 
            @startrow
               @header{ Argument }
               @header{ In/Out }
               @header{ Acceptable Values }
            @endrow
            @startrow
               @cell{ int Index }
               @cell{ I }
               @cell{ Integer value greater than or equal to zero and less
                      than the value returned from the GetNumberOfPoints method. }
            @endrow
          @endtable
          
          @par Description
          
           
          @starttable 
            @startrow
               @header{ Argument }
               @header{ Description }
            @endrow
            @startrow
               @cell{ Return }
               @startcell 
               #WaferPoint structure: 
			   - int XCoord;
			   - int YCoord; 
			   - #WAFER_STATE State; 
			   - #SITE Site; 
			   - unsigned SerialNumber; 
			   - int HWBin; 
			   - Bin SWBin;
			   @endcell
            @endrow
          @endtable
          
          @par Errors
          
          - ERR0010 - Invalid object
          
          - ERR0002 - Invalid parameter
          
          @par See Also

          */
          WaferPoint GetPoint( int Index ) const;

          /** See @ref GetPoint() */
          WaferPoint GetPoint( int XCoord, int YCoord ) const;

            /**
            @par Synopsis
            
            - WaferMap myWaferMap = WaferMap::Find("WTName");
            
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
                 @cell{ #OBJECT_TYPE enumerated value. }
              @endrow
            @endtable
            
            @par Description
            
            The Find method will do a safe search for a Unison object
            with the specified name. If the Unison object is found a valid
            Object will be returned. If the Unison object is not found
            #UTL_VOID will be returned. If the optional type parameter is
            used, the lookup of the name will be restricted to Unison
            objects that match the specified type. This method is implemented
            as a static method so it can be called without the context of
            a valid Object. This method has the same functionality as the
            global FindObject function and is provided for convenience.
            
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
                 @cell{ Valid Object variable if the Unison object is found or #UTL_VOID if the Unison object is not found. }
              @endrow
            @endtable
            
            @par Examples
            
            @code
WaferMap myWaferMap = WaferMap::Find("WTName");                    
Object obj = Object::Find("MyLevels");
obj = obj.Find("MySpec");
            @endcode
            
            @par See Also
            
            -  FindObject() - Look up of an existing object by name.
            -  CreateObject() - Creating a support object variation
            */
            static WaferMap Find( const StringS & ); // finds an object by name

            /** See @ref Find() */
            static WaferMap Find( const char * );    // finds an object by name


        private:
    };

    /** @} */
	
} // namespace UTL
//------------------------------------------------------------------------------


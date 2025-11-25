////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Mask.h
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonObjectsCommon.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{
    /** @file
    @brief Defines @ref MaskAPIs "Mask" object APIs */
    /** @defgroup MaskAPIs Mask
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Mask object is a reference to an instance of the Unison Mask
    object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_SpecTool">Spec Tool</a>.
     The Mask object provides access to the
    parameters of the Mask object for read and situational modification. The Mask
    object is an overlay to the Spec object that provides the user a way to select a
    column cell relative to the active Category or a specific column cell on each Parameter
    object within the Spec object. The selection of Parameter cells is:
    - #PARAM_MEAS - Meas mask slot. The Meas column which is where values sent to the 
      Parameter using the "->" syntax will end up. The Meas cell is a multivalued and 
      runtime variant by design.
    - #PARAM_MIN - The Min cell on the selected category.
    - #PARAM_TYP - The Typ cell on the selected category.
    - #PARAM_MAX - The Max cell on the selected category.
    For cells that are specifically identified (do not change with
    category) the user will need to query for a specific category number.
    The Mask object contains an array of references to Spec objects,
    one for each Spec object that contains Parameter objects that the Mask overlays
    upon. The Mask object also contains an array of references to Parameter
    objects, one for each Parameter that the Mask overlay upon.
    
    @par Instantiation
    
    The Mask object is a reference object. It is not possible to
    create or delete Mask objects. Please use the SpecTool or the %Object 
    tab in the TestTool browser to perform these operations.
    */
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    /** @brief %Object used for Spec selection within a category */
    class Mask : public Object
    {
        public:
            /**
            @par Synopsis
            - Mask myMask(Name);
            - Mask myMask = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a 
                        string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The string initialization constructor and operator equal string
            method are supplied as a convenient way to lookup a Unison object by name.
            These services are functionally the same as the global GetObject() function. If
            the Unison object is not found they will fault, forcing the developer to fix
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
            Mask mask1 = "ACMask";
            mask1 = "DCMask";
            @endcode
            @par See also
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Mask();
            /** See @ref Mask() */
            Mask( const Object & );
            /** See @ref Mask() */
            Mask( const Mask & );
            /** See @ref Mask() */
            explicit Mask( const MagicVar & );
            /** See @ref Mask() */
            Mask( const StringS & );
            /** See @ref Mask() */
            Mask( const char * );
            /** See @ref Mask() */
            ~Mask();

            /** See @ref Mask() */
            Mask & operator= ( const Object & );
            /** See @ref Mask() */
            Mask & operator= ( const Mask & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            - int myMaskID = myMask.GetIdentifier();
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
            - Spec GetIdentifier() method.
            - Spec object.
            - Parameter object.
            */
            int GetIdentifier() const;

            /**
            @par Synopsis
            - ParamMaskTypeS myMaskType = myMask.GetDefaultMask();
            @par Description
                    
            The GetDefaultMask method returns the default mask selection
            assigned to the Mask object. The default mask selection allows the user to
            configure a default that is automatically applied to new Parameter objects as
            they are introduced into the Mask. The default mask it typically used when a
            single column is used such as the #PARAM_TYP column. Access to the default is
            supplied to give the Unison user the ability to apply the default as a form of
            resetting a Mask selection.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell #PARAM_MASK_TYPE enumerated:          
                              - #PARAM_MIN - Min mask slot.          
                              - #PARAM_TYP - Typical mask slot.          
                              - #PARAM_MAX - Max mask slot.          
                              - #PARAM_SELECTED - Selected slot.          
                              - #PARAM_MEAS - Meas mask slot. 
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
            ParamMaskTypeS def = mask1.GetDefaultMask();
            @endcode
            @par See also
            - ChangeMask() method - modify a mask on a specified Parameter index.
            - Spec object.
            - Parameter object.
            */
            ParamMaskTypeS GetDefaultMask() const;

            /**
            GetNumberOfParameters
            @par Synopsis
            - int myParamCount = myMask.GetNumberOfParameters ();
            @par Description
                    
            The GetNumberOfParameters method will return the number of Parameter
            objects that the Mask object overlays upon. The Parameter object array can then
            be sequenced through using a for loop from zero to one less than the number
            returned from GetNumberOfParameters. The index of the for loop can be used as
            the index to the Parameter based methods that take an index.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Positive integer value or zero if the Mask is empty. }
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
            int num_params = mask1.GetNumberOfParameters();
            for (int index = 0; index < num_params; index++) {
            }
            @endcode
            @par See also
            - FindParameter() - get Parameter index based off specified Parameter object.
            - GetParameter() - get Parameter object based off specified index.
            - GetMask() - get mask value based off specified index.
            - ChangeMask() - change mask value at specified index.
            */
            int GetNumberOfParameters() const;

            /**
            FindParameter
            @par Synopsis
            - int myParamIndex = myMask.FindParameter (Par);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const Parameter Par }
                 @cell{ I }
                 @cell{ Valid Parameter object. }
              @endrow
            @endtable
            @par Description
                      
            The FindParameter method will search the Mask array of Parameter
            objects and return the index of a specified Parameter object. If the Parameter
            object is not found, a negative one (-1) will be returned.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Par }
                 @cell{ Parameter object to find. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Index of Parameter object or negative one (-1) if not found. }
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
            int index = mask1.FindParameter("VCC");
            if (index >= 0) {
            }
            @endcode
            @par See also
            - GetNumberOfParameters() - get the number of Parameter objects in list.
            - GetParameter() - get Parameter object based off specified index.
            - GetMask() - get mask value based off specified index.
            - ChangeMask() - change mask value at specified index.
            */
            int FindParameter( const Parameter& Par ) const;

            /**
            @par Synopsis
            - Parameter myParam = myMask.GetParameter (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfParameters method. }
              @endrow
            @endtable
            @par Description
                      
            The GetParameter method is used to read a Parameter object out
            of the list of Parameter objects that the Mask object overlays upon.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Index into the list of Parameter objects to read the Parameter object from. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Valid Parameter object or #UTL_VOID upon an error. }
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
            int index = mask1.FindParameter("VCC");
            if (index >= 0) {
             Parameter param1 = mask1.GetParameter(index);
            }
            @endcode
            @par See also
            - FindParameter() method - get Parameter index based off specified Parameter object.
            - GetNumberOfParameters() method - get the number of Parameter objects in list.
            - GetMask() method - get mask value based off specified index.
            - ChangeMask() method - change mask value at specified index.
            */
            Parameter GetParameter( int Index ) const;

            /**
            @par Synopsis
            - ParamMaskTypeS myMaskType = myMask.GetMask (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfParameters method. }
              @endrow
            @endtable
            @par Description
                      
            The GetMask method is used to read the assigned Mask overlay out
            of the list of Parameter objects that the Mask object overlays upon. The Mask
            object can overlay upon a Parameter selecting one of the following columns:
            - #PARAM_MEAS - The Meas column which is where values sent to the Parameter using 
              the "->" syntax will end up. The Meas cell is multivalued and runtime variant 
              by design.
            - #PARAM_MIN - The Min cell on the selected category.
            - #PARAM_TYP - The Typ cell on the selected category.
            - #PARAM_MAX - The Max cell on the selected category.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Index into the list of Parameter objects to read the Mask overlay from. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell #PARAM_MASK_TYPE enumerated:          
                              - #PARAM_MIN - Min mask slot.          
                              - #PARAM_TYP - Typical mask slot.          
                              - #PARAM_MAX - Max mask slot.          
                              - #PARAM_MEAS - Meas mask slot. 
                 @endcell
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
            int index = mask1.FindParameter("VCC");
            if (index >= 0) {
             ParamMaskTypeS value = mask1.GetMask(index);
            }
            @endcode
            @par See also
            - FindParameter() method - get Parameter index based off specified Parameter object.        
            - GetNumberOfParameters() method - get the number of Parameter objects in list.        
            - GetParameter() method - get Parameter object based off specified index.
            - ChangeMask() method - change mask value at specified index.
            */
            ParamMaskTypeS GetMask( int Index ) const;

            /**
            @par Synopsis
            - int myCategory = myMask.GetMaskCategory (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfParameters() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetMaskCategory method is used to read the category aspect
            of the Mask overlay out of the list of Parameter objects that the Mask object
            overlays upon. The mask assignment can be applied to a fixed Spec Category or
            it can be relative to the Spec Category assigned to the Parameter within the
            Spec. The method will return a negative one (-1) if the Mask is relative to the
            Spec Category. The method will return the category number if the category is
            fixed in the Mask assignment.  
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Index into the list of Parameter objects to read the Mask overlay from. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ A negative one (-1) indicating that the category is not fixed (relative to 
                        the Spec Category assignment) or the fixed category number. If the Mask value 
                        is assigned to #PARAM_MEAS\, this method will return a negative one (-1). }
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
            int index = mask1.FindParameter("VCC");
            if (index >= 0) {
             int fixed_cat = mask1.GetMaskCategory(index);
            }
            @endcode
            @par See also        
            - FindParameter() method - get Parameter index based off specified Parameter object.
            - GetNumberOfParameters() method - get the number of Parameter objects in list.        
            - GetParameter() method - get Parameter object based off specified index.        
            - GetMask() method - get mask value based off specified index.        
            - ChangeMask() method - change mask value at specified index.
            */
            int GetMaskCategory( int Index ) const;

            /**
            @par Synopsis
            - myMask.ChangeMask (Index, Value);
            - myMask.ChangeMask (Index, Value, CatNum);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfParameters method. }
              @endrow
              @startrow
                 @cell{ ParamMaskTypeS Value }
                 @cell{ I }
                 @startcell One of:          
                              - #PARAM_MIN - Min mask slot.          
                              - #PARAM_TYP - Typical mask slot.          
                              - #PARAM_MAX - Max mask slot.          
                              - #PARAM_SELECTED - Selected slot.          
                              - #PARAM_MEAS - Meas mask slot. 
                 @endcell
              @endrow
              @startrow
                 @cell{ int CatNum }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to negative one (-1) and less than 
                        the value returned from the GetNumberOfCategories method of the Parameter 
                        object parent Spec object. }
              @endrow
            @endtable
            @par Description
                      
            The ChangeMask method is used to change the assigned Mask
            overlay of a Parameter object that the Mask object overlays upon. The Mask
            object can overlay upon a Parameter selecting one of the following columns:
            - #PARAM_MEAS - The Meas column which is where values sent to the Parameter using 
              the "->" syntax will end up. The Meas cell is multivalued and runtime variant 
              by design.
            - #PARAM_MIN - The Min cell on the selected category.
            - #PARAM_TYP - The Typ cell on the selected category.
            - #PARAM_MAX - The Max cell on the selected category.
            This service is intended for program configuration operations such as on program 
            load. If this service is executed during run time it will cause the system software 
            to significantly slow down while it rebuilds caching that is done to optimize performance.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Index into the list of Parameter objects to write the Mask overlay to. }
              @endrow
              @startrow
                 @cell{ Value }
                 @startcell #PARAM_MASK_TYPE enumerated:          
                               - #PARAM_MIN - Min mask slot.          
                               - #PARAM_TYP - Typical mask slot.          
                               - #PARAM_MAX - Max mask slot.          
                               - #PARAM_SELECTED - Selected slot.          
                               - #PARAM_MEAS - Meas mask slot.
                 @endcell
              @endrow
              @startrow
                 @cell{ CatNum }
                 @cell{ Optional specific category number or negative one (-1) to specify that 
                        the selected cell moves with the Spec Category selection. The cell moving 
                        with the Spec Category selection is the typical usage and the default 
                        used when this parameter is not specified. If the Value selected is 
                        #PARAM_MEAS then this parameter will have no effect. }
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
            int index = mask1.FindParameter("VCC");
            if (index >= 0) {
             mask1.ChangeMask(index, PARAM_MEAS);
            }
            @endcode
            @par See also
            - FindParameter() method - get Parameter index based off specified Parameter object.        
            - GetNumberOfParameters() method - get the number of Parameter objects in list.        
            - GetParameter() method - get Parameter object based off specified index.        
            - GetMask() method - get mask value based off specified index.
            */
            void ChangeMask( int Index, const ParamMaskTypeS& Value );
            /** See @ref ChangeMask() */
            void ChangeMask( int Index, const ParamMaskTypeS& Value, int CatNum );

            /**
            @par Synopsis
            - int mySpecCount = myMask.GetNumberOfSpecs () const;
            @par Description
                    
            The GetNumberOfSpecs method will return the number of Spec
            objects that the Mask overlays upon. If the Mask object overlays upon any of
            the Parameter objects within the Spec object that Spec object will be included
            in this list.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Positive integer or zero representing the number of Spec objects 
                        that are affected by this Mask object. }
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
            int num_specs = mask1.GetNumberOfSpecs();
            @endcode
            @par See also
            - GetSpec() method - read Spec object referenced by Mask.        
            - Spec object - various services. 
            */
            int GetNumberOfSpecs() const;

            /**
            @par Synopsis
            - Spec mySpec = myMask.GetSpec (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfSpecs method. }
              @endrow
            @endtable
            @par Description
                      
            The GetSpec method returns a Spec object referenced by the Mask
            object at a specified index. If the Mask object overlays upon any of the Parameter
            objects within the Spec object that Spec object will be included in this list.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Index into the list of Spec objects referenced by this Mask object. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Valid Spec object reference or #UTL_VOID. }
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
            int num_specs = mask1.GetNumberOfSpecs();
            for (int ii = 0; ii < num_specs; ii++) {
             const Spec spec1 = mask1.GetSpec(ii);
            }
            @endcode
            @par See also
            - GetNumberOfSpecs() method - return number of Specs referenced by Mask.
            - Spec object - various services.
            */
            Spec GetSpec( int Index ) const;

            /**
            @par Synopsis
            - Mask myMask = Mask::Find (Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create 
                        from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The Find static method is used to look up a Unison Mask based
            on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Mask to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Mask which will be either invalid or a valid reference 
                        to the requested Mask. If the Name parameter matches a Unison object 
                        of a different type than Mask\, an invalid object reference will be returned. }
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
            Mask mask1 = Mask::Find("ACMask");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static Mask Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static Mask Find( const char * );    // finds an object by name


        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------


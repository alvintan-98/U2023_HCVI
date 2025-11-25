////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Spec.h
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

#include "UnisonVars.h"

// UTL namespace
namespace UTL
{
    /** @file
    @brief Defines @ref SpecAPIs "Spec" object APIs */
    /** @defgroup SpecAPIs Spec
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Spec object is a reference to an instance of the Unison Spec
    object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_SpecTool">Spec Tool</a>.
    The Spec object provides access to the
    parameters of the Spec object for read and situational modification.
            
    @par Instantiation
            
    The Spec object is a reference object. It is not possible to
    create or delete Spec objects. Please use the SpecTool or the %Object tab 
    in the TestTool browser to perform these operations.
    */
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
    /** @brief Struct used Spec category info */
    struct SpecCategoryInfo
    {
    StringS Name;             /**< Category name.*/
    int     Value;            /**< Value of the category.*/
    int     ParamOffset;      /**< Index into the Param expression array.*/
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    /** @brief %Object used for user parameters seen in the SpecTool */
    class Spec : public Object
    {
        public:
            /**
            @par Synopsis
            - Spec mySpec(Name);
            - Spec mySpec = Name;
            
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
                      
            The string initialization constructor and operator equal string
            method are supplied as a convenient way to lookup a Unison object by name.
            These services are functionally the same as the global GetObject function. If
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
            Spec spec1 = "DCTable";
            spec1 = "ACTable";
            @endcode
            @par See also
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Spec();
            /** See @ref Spec() */
            Spec( const Object & );
            /** See @ref Spec() */
            Spec( const Spec & );
            /** See @ref Spec() */
            explicit Spec( const MagicVar & );
            /** See @ref Spec() */
            Spec( const StringS & );
            /** See @ref Spec() */
            Spec( const char * );
            /** See @ref Spec() */
            ~Spec();

            /** See @ref Spec() */
            Spec & operator= ( const Object & );
            /** See @ref Spec() */
            Spec & operator= ( const Spec & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            - int myID = mySpec.GetIdentifier ();
            @par Description
                    
            The GetIdentifier returns a unique integer that the system
            software assigns to each Spec. This number provides the user with a way to
            associate a unique number to a Spec.
                    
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
            int spec_id = spec1.GetIdentifier();
            @endcode
            @par See also
            Mask::GetIdentifier - same feature on Mask object.
            */
            int GetIdentifier() const;

            /**
            @par Synopsis
            - int myCategoryCount = mySpec.GetNumberOfCategories ();
            @par Description
                    
            The GetNumberOfCategories method returns the number of Category
            selections that have been assigned to the Spec.
                    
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
            int num_cats = spec1.GetNumberOfCategories();
            @endcode
            @par See also
            - GetCategoryInfo() method - read category information.
            - GetActiveCategory() method - get presently active category.
            */
            int GetNumberOfCategories() const;

            /**
            @par Synopsis
            - SpecCategoryInfo myCategoryInfo = mySpec.GetCategoryInfo (CatIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int CatIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfCategories method. }
              @endrow
            @endtable
            @par Description
                      
            The GetCategoryInfo method returns the information of a category
            given a specified index into the array of categories assigned to the Spec
            object.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ CatIndex }
                 @cell{ Index into the array of categories. If the value is out of range the 
                        method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                               - StringS Name - category name as seen on the Tool.          
                               - int Value - Integer value of the category.          
                               - int ParamOffset - integer index into the Parameter array of expressions.
                 @endcell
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
            int num_cats = spec1.GetNumberOfCategories();
            for (int ii = 0; ii < num_cats; ii++) {
             SpecCategoryInfo info = spec1.GetCategory(ii);
            }
            @endcode
            @par See also
            - GetNumberOfCategories() method - get number of categories assigned.
            - GetActiveCategory() method - get presently active category.
            */
            SpecCategoryInfo GetCategoryInfo( int CatIndex ) const;

            /**
            @par Synopsis
            - SpecCategoryInfo myCategory = mySpec.GetActiveCategory ();
            
            @par Description
                    
            The GetActiveCategory method returns the information for the
            category that is presently active. The category is set active by the category
            selection on the node of a Flow.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                               - StringS Name - category name as seen on the Tool.          
                               - int Value - Integer value of the category.          
                               - int ParamOffset - integer index into the Parameter array of 
                                 expressions. If there is no active category\, the string will 
                                 be empty\, the value will be equal to negative one (-1)\, and 
                                 the ParamOffset will be equal to negative one (-1). 
                 @endcell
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
            SpecCategoryInfo info = spec1.GetActiveCategory();
            if (info.Value >= 0) {
            }
            @endcode
            @par See also
            - GetNumberOfCategories() method - get number of categories assigned.
            - GetCategoryInfo() method - read category information.
            */
            SpecCategoryInfo GetActiveCategory() const;

            /**
            @par Synopsis
            - int myMaskCount = mySpec.GetNumberOfMasks ();
            @par Description
                    
            The GetNumberOfMasks method returns the number of Mask object
            that are associated with the Spec object.
                    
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
            int num_mask = spec1.GetNumberOfMasks();
            @endcode
            @par See also         
            - GetMask() method - get Mask based of specified index.        
            - GetActiveMask() method - get presently active Mask.
            */
            int  GetNumberOfMasks() const;

            /**
            @par Synopsis
            - Mask myMask = mySpec.GetMask (MaskIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int MaskIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the 
                        value returned from the GetNumberOfMasks method. }
              @endrow
            @endtable
            @par Description
                      
            The GetMask method returns a Mask object based off a specified
            index into the array of Mask objects that are associated with this Spec object.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ MaskIndex }
                 @cell{ Integer index value. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Valid Mask object reference. }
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
            int num_mask = spec1.GetNumberOfMasks();
            for (int ii = 0; ii < num_mask; ii++) {
             Mask mask1 = spec1.GetMask(ii);
            }
            @endcode
            @par See also        
            - GetActiveMask() method - get presently active Mask.        
            - GetNumberOfMasks() method - get number of associated Masks.        
            - Mask object - various services. 
            */             
            Mask GetMask( int MaskIndex ) const;

            /**
            @par Synopsis
            - Mask myMask = mySpec.GetActiveMask ();
            @par Description
                    
            The GetActiveMask method returns the presently active Mask
            object associated to this Spec. The active Mask selection is made via the Spec
            Mask assignments on the TestGroup object in the TestTool.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Valid Mask object reference of an invalid object if there is no 
                        active Mask assignment as of yet. }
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
            Mask mask1 = spec1.GetActiveMask();
            @endcode
            @par See also        
            - GetNumberOfMasks() method - get number of associated Masks.        
            - GetMask() method - get Mask based of specified index.        
            - Mask object - various services.
            */
            Mask GetActiveMask() const;

            /**
            @par Synopsis
            - int myParamCount = mySpec.GetNumberOfParameters ();
            @par Description
                    
            The GetNumberOfParameters method returns the number of Parameter
            objects assigned to the Spec object.
                    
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
            int num_params = spec1.GetNumParams();
            @endcode
            @par See also        
            - GetParameter() method - read a Parameterobject based on index. 
            */
            int       GetNumberOfParameters() const;

            /**
            @par Synopsis
            - Parameter myParam = mySpec.GetParameter (ParamIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ParamIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the 
                        value returned from the GetNumberOfParameters() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetParameter method returns a Parameter object based on a
            specified index.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ParamIndex }
                 @cell{ Integer index into the array of Parameter objects assigned to 
                        the Spec. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Valid Parameter object reference. }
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
            int num_params = spec1.GetNumParams();
            for (int ii = 0; ii < num_params; ii++) {
             Parameter param1 = spec1.GetParameter(ii);
            }
            @endcode
            @par See also        
            - GetNumberOfParameters() method - number of Parameter objects assigned to Spec.        
            - Parameter object - various services.
            */
            Parameter GetParameter( int ParamIndex ) const;

            /**
            @par Synopsis
            - Spec mySpec = Spec::Find (Name);
            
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
                      
            The Find static method is used to look up a Unison Spec based
            on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Spec to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Spec which will be either invalid or a valid 
                        reference to the requested Spec. If the Name parameter matches 
                        a Unison object of a different type than Spec\, an invalid object 
                        reference will be returned. }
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
            Spec spec1 = Spec::Find("DCTable");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static Spec Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static Spec Find( const char * );    // finds an object by name


        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------


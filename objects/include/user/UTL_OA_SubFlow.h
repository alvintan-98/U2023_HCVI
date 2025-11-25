////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  SubFlow.h
// Created: Thursday January 31, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/31       Initial implementation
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
    @brief Defines @ref SubFlowAPIs "SubFlow" object APIs */
    /** @defgroup SubFlowAPIs SubFlow
    @{
    @ingroup ObjectAccess
    @par Description
            
    The SubFlow object is a reference to an instance of the Unison
    SubFlow object as programmed by the
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_FlowTool">Flow Tool</a>.
    The SubFlow object provides
    access to the parameters of the SubFlow object for read and situational
    modification.
            
    @par Instantiation
            
    The SubFlow object is a reference object. It is not possible to
    create or delete SubFlow objects. Please use the FlowTool or the %Object tab 
    in the TestTool browser to perform these operations.
    */
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    /** @brief %Object used for flow execution */
    class SubFlow : public Object
    {
        public:
            /**
            @par Synopsis
            - SubFlow mySubFlow(Name);
            - SubFlow mySubFlow = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will 
                        create from a string as needed. }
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
                 @cell{ Name of Unison object to look up in the form of a StringS 
                        structured variable. }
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
            SubFlow sub1 = "DCFlow";
            sub1 = "HiStressFlow";
            @endcode
            @par See also        
            - Object::GetType - Use of object type enumeration.        
            - GetObject() function - Find object with faults enabled. 
            */
            SubFlow();
            /** See @ref SubFlow() */
            SubFlow( const Object & );
            /** See @ref SubFlow() */
            SubFlow( const SubFlow & );
            /** See @ref SubFlow() */
            explicit SubFlow( const MagicVar & );
            /** See @ref SubFlow() */
            SubFlow( const StringS & );
            /** See @ref SubFlow() */
            SubFlow( const char * );
            /** See @ref SubFlow() */
            ~SubFlow();

            /** See @ref SubFlow() */
            SubFlow & operator= ( const Object & );
            /** See @ref SubFlow() */
            SubFlow & operator= ( const SubFlow & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            - int myNodeCount = mySubFlow.GetNumberOfFlowNodes ();
            @par Description
                    
            The GetNumberOfFlowNodes method returns the total number of
            FlowNodes contained in the SubFlow object. If the SubFlow is empty the method
            will return zero.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the total number of FlowNodes contained 
                        in the SubFlow object. }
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
            int num_nodes = sub1.GetNumberOfFlowNodes();
            @endcode
            @par See also
            - GetFlowNode() method - read FlowNode object based off specified index.        
            - FlowNode object - various services.
            */
            int GetNumberOfFlowNodes() const;

            /**
            @par Synopsis
            - FlowNode myNode = mySubFlow.GetFlowNode (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than 
                        the value returned from the GetNumberOfFlowNodes() method. }
              @endrow
            @endtable
            @par Description
                      
            Get the FlowNodes by index.
             
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Which FlowNode to get. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Indexed FlowNode }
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
            @endcode
            @par See also 
            - GetNumberOfFlowNodes() - returns how many there are.
            */
            FlowNode GetFlowNode( int Index ) const;

            /**
            @par Synopsis
            - FlowNode myStartNode = mySubFlow.GetStartFlowNode ();
            @par Description 
                    
            Returns the node marked as the Start node for this subflow.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Reference to the Start FlowNode. }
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
            @endcode
            @par See also
            */
            FlowNode GetStartFlowNode() const;

            /**
            @par Synopsis
            - FloatS myTestTime = mySubFlow.GetExecuteTime ();
            @par Description 
                    
            Returns the most recent execution time for this node.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Execution time in seconds.}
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
            @endcode
            @par See also
            */
            FloatS GetExecuteTime() const;

            /**
            @par Synopsis
            - SubFlow mySubFlow = SubFlow::Find (Name);
            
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
                      
            The Find static method is used to look up a Unison SubFlow
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison SubFlow to look up in the form of a StringS structured 
                        variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type SubFlow which will be either invalid or a valid 
                        reference to the requested SubFlow. If the Name parameter matches 
                        a Unison object of a different type than SubFlow\, an invalid object 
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
            SubFlow sub1 = SubFlow::Find("DCFlow");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static SubFlow Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static SubFlow Find( const char * );    // finds an object by name


        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------


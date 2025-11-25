////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  FlowNode.h
// Created: Friday February 01, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonVars.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{
    /** @file
    @brief Defines @ref FlowNodeAPIs "FlowNode" object APIs */
    /** @defgroup FlowNodeAPIs FlowNode
    @{
    @ingroup ObjectAccess
    @par Description
            
    The FlowNode object is a reference to an instance of the
    Unison FlowNode object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_FlowTool">Flow Tool</a>.
    The Flow object
    provides access to the parameters of the FlowNode object for read and
    situational modification.
            
    @par Instantiation
            
    The FlowNode object is a reference object. It is not possible to
    create or delete FlowNode objects. Please use the FlowTool or the
    %Object tab in the TestTool browser to perform these operations.
    */
    // CONSTANT DECLARATION ****************************************************
    // CLASS DECLARATION *******************************************************

    /** @brief %Object used for execution flow nodes */
    class FlowNode : public Object
    {
        public:
            /**
            @par Synopsis
            - FlowNode myFlowNode(Name);
            - FlowNode myFlowNode = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler 
                 will create from a string as needed. }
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
            FlowNode fn1 = "Test1_1";
            fn1 = "Test1_1";
            @endcode
            @par See also
            -  Object::GetType - Use of object type enumeration.        
            -  GetObject() function - Find object with faults enabled. 
            */
            FlowNode();
            /** See @ref FlowNode() */
            FlowNode( const Object & );
            /** See @ref FlowNode() */
            FlowNode( const FlowNode & );
            /** See @ref FlowNode() */
            explicit FlowNode( const MagicVar & );
            /** See @ref FlowNode() */
            FlowNode( const StringS & );
            /** See @ref FlowNode() */
            FlowNode( const char * );
            /** See @ref FlowNode() */
            ~FlowNode();

            /** See @ref FlowNode() */
            FlowNode & operator= ( const Object & );
            /** See @ref FlowNode() */
            FlowNode & operator= ( const FlowNode & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */
            /**
            @par Synopsis
            - StringS myMajorID = myFlowNode.GetMajorIdString ();
            @par Description
                    
            The GetMajorIdString method will return a formatted string
            representing the major identifier assigned to the FlowNode. The major
            identifier could have been assigned as a string but is typically is assigned as
            an integer. If the major identifier was assigned as an integer, this method
            will return a string version of that integer value.
            Unison supports two types of MajorId, numerical (most
            typically used) and string based. The Unison test numbers are typically
            composed of two components, a MajorId and a MinorId. The MajorId is assigned to
            the Flow node in support of Test reuse where the MinorId is assigned at the
            actual test by the programmer.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS variable containing the formatted major identifier or an empty string if no identifier has been assigned to the FlowNode. }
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
            StringS majorid = fn1.GetMajorIdString();
            @endcode
            @par See also
            - GetMajorId() method - Get integer version of major identifier.                    
            - SetMajorId() method - Change major identifier assigned to FlowNode.
            */
            StringS GetMajorIdString() const;
            /**
            @par Synopsis
            - int myMajorID = myFlowNode.GetMajorId ();
            @par Description
                    
            The GetMajorId method returns the integer value of the major
            identifier assigned to the FlowNode. 
            Unison supports two types of MajorId, numerical (most
            typically used) and string based. The Unison test numbers are typically
            composed of two components, a MajorId and a MinorId. The MajorId is assigned to
            the Flow node in support of Test reuse where the MinorId is assigned at the
            actual test by the programmer.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value of the MajorId or minus 1 (-1) if MajorId was not defined or was defined as a string. }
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
            int majorid = fn1.GetMajorId();
            @endcode
            @par See also
             - SetMajorId() method - Change major identifier assigned to FlowNode.
             - GetMajorIdString() method - Formatted string version of major identifier.
            */
            int  GetMajorId() const;
            /**
            @par Synopsis
            - myFlowNode.SetMajorId (Major);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Major }
                 @cell{ I }
                 @cell{ Positive integer value. }
              @endrow
            @endtable
            @par Description
                      
            The SetMajorId method is used to modify the major identifier
            assignment of the FlowNode.
            Unison supports two types of MajorId, numerical (most
            typically used) and string based. The Unison test numbers are typically
            composed of two components, a MajorId and a MinorId. The MajorId is assigned to
            the Flow node in support of Test reuse where the MinorId is assigned at the
            actual test by the programmer.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Major }
                 @cell{ New major identifier value. }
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
            fn1.SetMajorId(100000);
            @endcode
            @par See also
            - GetMajorIdString() method - Formatted string version of major identifier.
            - GetMajorId() method - Get integer version of major identifier.
            */
            void SetMajorId( int Major );
            /**
            @par Synopsis
            - TestGroup myTest = myFlowNode.GetTest ();
            @par Description
                    
            The GetTest method will return the TestGroup object assigned as the
            executive of the FlowNode if applicable. A FlowNode can be assigned multiple
            types of executive. If the FlowNode does not have a TestGroup object assigned to it,
            the method will return a NULL object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The TestGroup object assigned as the executive or a NULL object if the executive is not a TestGroup object. }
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
            TestGroup test1 = fn1.GetTest();
            if (test1.Valid()) {
            }
            @endcode
            @par See also
            - GetSubFlow() method - get SubFlow assigned to FlowNode.
            - GetBin() method - get Bin assigned to FlowNode.
            */
            TestGroup GetTest() const;
            /**
            @par Synopsis
            - SubFlow mySubFlow = myFlowNode.GetSubFlow ();
            
            @par Description
                    
            Get the current Subflow.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The SubFlow object assigned. }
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
            SubFlow GetSubFlow() const;
            /**
            @par Synopsis
            - Bin myBin = myFlowNode.GetBin ();
            
            @par Description
                    
            Get the current Bin.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The Bin object assigned. }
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
            Bin     GetBin() const;
            /**
            @par Synopsis
            - IntM myPortNumber = myFlowNode.GetPortSelection ();
            
            @par Description
                    
            Return the port selection number.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The port selection number. }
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
            IntM GetPortSelection() const;
            /**
            @par Synopsis
            - int myPortCount = myFlowNode.GetNumberOfPorts ();
            
            @par Description
                    
            Return the number of ports.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The number of ports. }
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
            int  GetNumberOfPorts() const;
            /**
            @par Synopsis
            - FlowNode myPortConnect = myFlowNode.GetPortConnection (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfPorts() method. }
              @endrow
            @endtable
            @par Description
                      
            Return the FlowNode to which the specified port is connected.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Which port to get the connection of. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The FlowNode it is connected to. }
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
            FlowNode GetPortConnection( int Index ) const;
            /**
            @par Synopsis
            - FloatS myTestTime = myFlowNode.GetExecuteTime ();
            
            @par Description
                    
            Get the execution time of the node.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The FlowNode execution time. }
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
            - FlowNode myFlowNode = FlowNode::Find(Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @startcell
                    Structured variable of type StringS that the compiler will 
                    create from a string as needed.
                 @endcell
              @endrow
            @endtable
            @par Description
                         
            The Find static method is used to look up a Unison FlowNode
            based on a specified name.
                         
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison FlowNode to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell 
		    Variable of type FlowNode which will be either invalid or a valid 
                    reference to the requested FlowNode. If the Name parameter matches 
                    a Unison object of a different type than FlowNode, an invalid 
                    object reference will be returned. 
                 @endcell
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            No errors apply.
            @par Examples
            @code
            FlowNode fn1 = FlowNode::Find("Test1_1");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static FlowNode Find( const StringS & ); // finds an object by name
	    /** See @ref Find() */
            static FlowNode Find( const char * );    // finds an object by name


        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------


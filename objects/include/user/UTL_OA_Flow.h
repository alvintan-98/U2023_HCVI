////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Flow.h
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
typedef  void (*Callback)();
namespace UTL
{
    /** @file
    @brief Defines @ref FlowAPIs "Flow" object APIs */
    /** @defgroup FlowAPIs Flow
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Flow object is a reference to an instance of the Unison Flow
    object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_FlowTool">Flow Tool</a>.
    The Flow object provides access to the
    parameters of the Flow object for read and situational modification.
            
    @par Instantiation
            
    The Flow object is a reference object. It is not possible to
    create or delete Flow objects. Please use the FlowTool or the %Object 
    tab in the TestTool browser to perform these operations.
    */
    // CONSTANT DECLARATION ****************************************************
    // ENUM DECLARATIONS ***********************************************************
    /** Flow entry point */
    enum FLOW_ENTRY_POINT
    {
      FLOW_ON_START,           /**< Main test flow, start flow */
      FLOW_ON_RESTART,         /**< Restart test flow */
      FLOW_ON_INIT,            /**< Power up or initialization flow */
      FLOW_ON_POWERDOWN,       /**< Power down or reset flow */
      FLOW_ON_LOAD,            /**< Program load flow */
      FLOW_ON_UNLOAD,          /**< Program unload flow */
      FLOW_ON_RESET,           /**< Program reset flow */
      FLOW_ON_RUNTIME_ERROR,   /**< Runtime error flow */
      FLOW_ON_BEGIN_LOT,       /**< Beginning of lot flow */
      FLOW_ON_END_LOT,         /**< End of lot flow */
      FLOW_ON_AFTER_BIN,       /**< Flow after binning */
      FLOW_ON_START_WAFER,     /**< Start of wafer flow */
      FLOW_ON_END_WAFER,       /**< End of wafer flow */
      FLOW_ON_BIN_OVERFLOW,    /**< Flow at bin overflow */
      FLOW_ON_SUSPEND,         /**< Site suspend flow */
      FLOW_ON_RESUME,          /**< Site resume flow */
      FLOW_ON_USER_CAL,        /**< User calibration flow */
      FLOW_ON_END_SITE,        /**< Site finished flow */
      FLOW_USER_1,             /**< User defined flow 1 */
      FLOW_USER_2,             /**< User defined flow 2 */
      FLOW_USER_3,             /**< User defined flow 3 */
      FLOW_USER_4,             /**< User defined flow 4 */
      FLOW_USER_5,             /**< User defined flow 5 */
      FLOW_USER_6,             /**< User defined flow 6 */
      FLOW_USER_7,             /**< User defined flow 7 */
      FLOW_USER_8,             /**< User defined flow 8 */
      FLOW_USER_9              /**< User defined flow 9 */
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    typedef EnumS<FLOW_ENTRY_POINT>   FlowEntryPointS;
    /** @brief %Object used for execution flow */
    class Flow : public Object
    {
        public:
            /**
            @par Synopsis
            - Flow myFlow(Name);
            - Flow myFlow = Name;
            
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
            Flow flow1 = "MainFlow";
            flow1 = "Rev2.0_Flow";
            @endcode
            @par See also        
            - Object::GetType() - Use of object type enumeration.        
            - GetObject() function - Find object with faults enabled.  
            */
            Flow();
            /** See @ref Flow() */
            Flow( const Object & );
            /** See @ref Flow() */
            Flow( const Flow & );
            /** See @ref Flow() */
            explicit Flow( const MagicVar & );
            /** See @ref Flow() */
            Flow( const StringS & );
            /** See @ref Flow() */
            Flow( const char * );
            /** See @ref Flow() */
            ~Flow();

            /** See @ref Flow() */
            Flow & operator= ( const Object & );
            /** See @ref Flow() */
            Flow & operator= ( const Flow & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            - SubFlow mySubFlow = myFlow.GetSubFlow (Entry);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ #FLOW_ENTRY_POINT Entry }
                 @cell{ I }
                 @startcell 
                    #FLOW_ENTRY_POINT enum:
                    - #FLOW_ON_START
                    - #FLOW_ON_RESTART
                    - #FLOW_ON_INIT
                    - #FLOW_ON_POWERDOWN
                    - #FLOW_ON_LOAD
                    - #FLOW_ON_UNLOAD
                    - #FLOW_ON_RESET
                    - #FLOW_ON_RUNTIME_ERROR
                    - #FLOW_ON_BEGIN_LOT
                    - #FLOW_ON_END_LOT
                    - #FLOW_ON_AFTER_BIN
                    - #FLOW_ON_START_WAFER
                    - #FLOW_ON_END_WAFER
                    - #FLOW_ON_BIN_OVERFLOW
                    - #FLOW_ON_SUSPEND
                    - #FLOW_ON_RESUME
                    - #FLOW_ON_USER_CAL
                    - #FLOW_ON_END_SITE
                    - #FLOW_USER_1
                    - #FLOW_USER_2
                    - #FLOW_USER_3
                    - #FLOW_USER_4
                    - #FLOW_USER_5
                    - #FLOW_USER_6
                    - #FLOW_USER_7
                    - #FLOW_USER_8
                    - #FLOW_USER_9
                 @endcell
              @endrow
            @endtable
            @par Description
            
            The GetSubFlow method will return any SubFlow object assigned to
            the specified entry point of the Flow object. If there is no 
            SubFlow object
            assigned to the specified entry point a Null object will 
            be returned.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Entry }
                 @cell{ Flow entry point to read the SubFlow object from. If th                 is field is 
              invalid the method will fault. }
              @endrow
              @startrow
                 @cell{ Returned }
                 @cell{ A valid SubFlow object or a Null object. }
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
            SubFlow on_start = flow1.GetSubFlow(FLOW_ON_START);
            if (on_start.Valid()) {
            }
            @endcode
            @par See also                   
            - SubFlow object - various services                   
            - SetSubFlow() method - assign a SubFlow object to specified entry point.
            */
            SubFlow GetSubFlow( const FlowEntryPointS& ) const;
            /**
            @par Synopsis
            - myFlow.SetSubFlow (Entry, Sub);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ #FLOW_ENTRY_POINT Entry }
                 @cell{ I }
                 @startcell
                    #FLOW_ENTRY_POINT enum:
                    - #FLOW_ON_START
                    - #FLOW_ON_RESTART
                    - #FLOW_ON_INIT
                    - #FLOW_ON_POWERDOWN
                    - #FLOW_ON_LOAD
                    - #FLOW_ON_UNLOAD
                    - #FLOW_ON_RESET
                    - #FLOW_ON_RUNTIME_ERROR
                    - #FLOW_ON_BEGIN_LOT
                    - #FLOW_ON_END_LOT
                    - #FLOW_ON_AFTER_BIN
                    - #FLOW_ON_START_WAFER
                    - #FLOW_ON_END_WAFER
                    - #FLOW_ON_BIN_OVERFLOW
                    - #FLOW_ON_SUSPEND
                    - #FLOW_ON_RESUME
                    - #FLOW_ON_USER_CAL
                    - #FLOW_ON_END_SITE
                    - #FLOW_USER_1
                    - #FLOW_USER_2
                    - #FLOW_USER_3
                    - #FLOW_USER_4
                    - #FLOW_USER_5
                    - #FLOW_USER_6
                    - #FLOW_USER_7
                    - #FLOW_USER_8
                    - #FLOW_USER_9
                 @endcell
              @endrow
              @startrow
                 @cell{ const SubFlow Sub }
                 @cell{ I }
                 @cell{ Valid SubFlow object or Null object. }
              @endrow
            @endtable
            @par Description
                      
            The SetSubFlow method is used to assign a specified SubFlow
            object to a specified entry point of the Flow object.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Entry }
                 @cell{ Flow entry point to read the SubFlow object from. If 
                 this field is invalid the method will fault. }
              @endrow
              @startrow
                 @cell{ Sub }
                 @cell{ A valid SubFlow object or a Null object to clear the field. }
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
            flow1.SetSubFlow(FLOW_ON_START, subflow1);
            @endcode
            @par See also
            - GetSubFlow() method - read SubFlow object assigned to specified entry point.
            - SubFlow object - various services.
            */
            void    SetSubFlow( const FlowEntryPointS&, const SubFlow& );

            /**
            @par Synopsis
            - Flow myFlow = Flow::Find(Name);
            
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
                      
            The Find static method is used to look up a Unison Flow based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Flow to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell 
                    Variable of type Flow which will be either invalid or a valid reference to the 
                    requested Flow. If the Name parameter matches a Unison object of a different 
                    type than Flow, an invalid object reference will be returned. 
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
            Flow flow1 = Flow::Find("MainFlow");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static Flow Find( const StringS & ); /* finds an object by name */
            /** See @ref Find() */ 
            static Flow Find( const char * );    /* finds an object by name */

            /**
            @par Synopsis
            - int i = myFlow.WalkFlow (Callback);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ void (*Callback)() }
                 @cell{ I }
                 @cell{ Valid function pointer to a function with no parameters and returns a void. }
              @endrow
            @endtable
            @par Description
                      
            The WalkFlow method will walk every FlowNode of every SubFlow of
            each entry of the flow, sets the context for each FlowNode and then call the
            function that the user passes in. The function can then use the RunTime object
            to figure out the FlowNode context that they were call in. The order that the
            FlowNodes will be visited is not predictable. Each FlowNode will be visited
            only once. Only FlowNodes that are connected into the Flow will be visited. The
            method is used to give utility software the ability to evaluate the test
            program without executing the program. This service is not intended for run
            time performance.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Callback }
                 @cell{ An arbitrary function pointer that has no parameters and returns a void. 
                 If the user passes a NULL pointer this method will fault. }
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
            void my_callback()
            {
             FlowNode node = RunTime.GetActiveFlowNode();
             if (node.Valid()) {<br>
             }
            }
             
            flow1.WalkFlow(my_callback);
            @endcode
            @par See also
            - FlowNode object - various services.
            - RunTime object - various services.
            */
            int WalkFlow( Callback );

            /**
            @par Synopsis
            - FloatS myTestTime = myFlow.GetExecuteTime ();
            @par Description
                    
            The GetExecuteTime method returns the total time spent in the
            last execution of the Flow object. This time is the time to execute all sites
            within the Flow.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Returned }
                 @cell{ FloatS containing the last total execution time of the Flow. }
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
            FloatS exec_time = flow1.GetExecuteTime();
            @endcode
            @par See also
            - SubFlow::GetExecuteTime() method
            - GetExecuteTime() method
            */
            FloatS GetExecuteTime() const;

        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------


////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Search.h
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
    @brief Defines @ref SearchAPIs "Search" object APIs */
    /** @defgroup SearchAPIs Search
    @{
    @ingroup ObjectAccess
    @par Description
     
    The Search object is a support object that provides a set of
    services providing the ability to search Spec parameters. The Search object is
    composed of an Axis object that defines the variance, a
    hardware update object that defines the resulting tester parameters that are to
    vary, and a set of search algorithms. The search also provides the mechanisms
    for a user to create a custom algorithm. The Search makes pass / fail decisions
    based off the result of a measure callback function that needs to be defined
    within the scope of the search.<br>
    The Search object can take time to resolve the relationship
    between the parameters and the tester parameters. To this end, the user is
    given two approaches to creation of a Search object, named and anonymous. If
    the object is named, the Unison object version of the object will be
    preserved. Once created, the user can use the Find() method to find the already
    resolved object again and just use it. If the object is anonymous, the Unison
    version of the object will be deleted when the Search object is deleted which
    is usually when the variable goes out of scope. Because the Search object is
    just a reference to the Unison object, the user will have to initialize the
    Search object using either the Find() function or the CreateSearch() function.
    @par Instantiation
    
    The Search object is a support object in which it can be created
    and deleted by the user. But the Search object is unique in that it is very
    context sensitive because it operates on the tester parameters of the present
    setup.
    
    Also see
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Characterization&topic=section_Characterization">Characterization and Search</a>.

    */
    // CONSTANT DECLARATION ****************************************************
    // ENUM DECLARATIONS *******************************************************
    enum SEARCH_ALGORITHM
    {
      SEARCH_BINARY,            /**< Standard binary search.*/
      SEARCH_LINEAR,            /**< Standard linear search.*/
      SEARCH_BIN_LIN,           /**< Coarse binary - fine linear search.*/
      SEARCH_LIN_LIN,           /**< Coarse linear - fine linear search.*/
      SEARCH_PASS_TO_FAIL,      /**< Linear pass to fail search.*/
      SEARCH_FAIL_TO_PASS       /**< Linear fail to pass search.*/
    };
    typedef EnumS<SEARCH_ALGORITHM>      SearchAlgorithmS;
    typedef EnumM<SEARCH_ALGORITHM>      SearchAlgorithmM;

    //--------------------------------------------------------------------------
    enum SEARCH_ERRORS
    {
      SEARCH_NO_ERRORS,         /**< No errors.*/
      SEARCH_NO_EXEC,           /**< This site was not executed.*/
      SEARCH_NO_FAIL,           /**< No failing transition found.*/
      SEARCH_NO_PASS,           /**< No passing transition found.*/
      SEARCH_MULTIPLE,          /**< Multiple transitions found.*/
      SEARCH_BAD_INPUT,         /**< Bad input parameters.*/
      SEARCH_BAD_AXIS,          /**< Axis incomplete or undefined.*/
      SEARCH_BAD_MEASURE,       /**< Bad measure callback.*/
      SEARCH_NO_HARDWARE        /**< No affected hardware.*/
    };
    typedef EnumS<SEARCH_ERRORS>         SearchErrorsS;
    typedef EnumM<SEARCH_ERRORS>         SearchErrorsM;

    //--------------------------------------------------------------------------
    enum SEARCH_MODE
    {
      SEARCH_STANDARD,          /**< Standard input / output search.*/
      SEARCH_OUTPUT             /**< DUT output search.*/
    };
    typedef EnumS<SEARCH_MODE>           SearchModeS;
    typedef EnumM<SEARCH_MODE>           SearchModeM;

    // CLASS DECLARATION *******************************************************

    /** @brief %Object used for search execution */
    class Search : public Object
    {
        public:
            /** See @ref Create(). Create an anonymous Search object */
            Search();
            /** See @ref Create() */
            Search( const Object & );
            /** See @ref Create() */
            Search( const Search & );
            /** See @ref Create() */
            explicit Search( const MagicVar & );
            /** See @ref Create() */
            Search( const StringS & );
            /** See @ref Create() */
            Search( const char * );
            ~Search();

            /** See @ref Create() */
            Search & operator= ( const Object & );
            /** See @ref Create() */
            Search & operator= ( const Search & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            
            - Axis myAxis = mySearch.GetAxis ();
            
            @par Description
     
            The GetAxis method returns the Axis object that is assigned to
            the Search to define the search variance. The Axis provides the parameters to
            vary, the starting value, the ending value, and the number of steps. The Search
            object will configure and resolve to the settings defined in the Axis object.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The assigned Axis object reference or an invalid object. }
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
            Axis axis1 = search1.GetAxis();
            @endcode
            @par See also
            - Axis object - various services.
            - SetAxis() method - assign an axis to the Search.
            */
            Axis GetAxis() const;

            /**
            @par Synopsis
            
            - mySearch.SetAxis (axis);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Axis axis }
                 @cell{ I }
                 @cell{ Axis object reference. }
              @endrow
            @endtable
            @par Description
                      
            The SetAxis method assigns an Axis object to the Search to
            define the search variance. The Axis provides the parameters to vary, the
            starting value, the ending value, and the number of steps. The Search object
            will configure and resolve to the settings defined in the Axis object. This
            operation will cause the Search object to re-resolve upon the next execution.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ axis }
                 @cell{ Axis object to assign to Search. If the Axis is not valid or is 
                        incomplete\, the Search will fault upon execution. }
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
            search1.SetAxis(axis1);
            @endcode
            @par See also
            - Axis object - various services.
            - GetAxis() method - read the assigned Axis object.
            */
            void SetAxis( const Axis& axis );

            /**
            @par Synopsis
            
            - mySearch.Restore (AxisOnly);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ bool AxisOnly }
                 @cell{ I }
                 @cell{ True or false. }
              @endrow
            @endtable
            @par Description
     
            The Restore method will restore the parameters that the Axis
            object varies and optionally the tester values to their normal condition. It is
            very important that the Restore method is called after direct manipulation of
            the Search object. Direct manipulation is accomplished using the ExecuteStep()
            method. The Execute() methods will automatically restore both the Axis and the
            tester after the search is complete.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ axis }
                 @cell{ Bool flag indicating if just the Axis should be restored or if 
                        both the Axis and the tester values should be restored. True 
                        indicates that only the Axis should be restored. }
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
            search1.Restore(false);
            @endcode
            @par See also
            - Axis object - various services.
            - ExecuteStep() method - direct manipulation of Search.
            */
            void Restore( bool AxisOnly );

            /**
            @par Synopsis
            
            - StringS myError = mySearch.GetErrorString (Err);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ SearchErrorsS Err }
                 @cell{ I }
                 @startcell      The possible #SEARCH_ERRORS are:
                                 - #SEARCH_NO_ERRORS - No errors.          
                                 - #SEARCH_NO_EXEC - This site was not executed.          
                                 - #SEARCH_NO_FAIL - No failing transition found.          
                                 - #SEARCH_NO_PASS - No passing transition found.          
                                 - #SEARCH_MULTIPLE - Multiple transitions found.          
                                 - #SEARCH_BAD_INPUT - Bad input parameters.          
                                 - #SEARCH_BAD_AXIS - Axis incomplete or undefined.          
                                 - #SEARCH_BAD_MEASURE - Bad measure callback.          
                                 - #SEARCH_NO_HARDWARE - No affected hardware. 
                 @endcell
              @endrow
            @endtable
            @par Description
     
            The GetErrorString is used to convert the status returned from
            the Execute() or ExecuteStep() methods into a string that can be output into an
            error message or user stream.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Err }
                 @cell{ Valid SearchErrorsS enumerated value to represent with the 
                        returned string. }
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
            StringS error_code = search1.GetErrorString(search_result);
            @endcode
            @par See also
            - Axis object - various services.
            - ExecuteStep() method - direct manipulation of Search.
            - Execute() method - packaged search by algorithm.
            */
            StringS GetErrorString( const SearchErrorsS& Err ) const;

            /**
            @par Synopsis
            
            - int myDependentCount = mySearch.GetNumberOfDependants ();
            
            @par Description
     
            The GetNumberOfDependants method is used to return the number of
            tester parameters that are varied as a result of the Axis definition and the
            present setup context. 

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the number of tester parameters that are 
                        varied. If the value returned is zero\, the Search will have 
                        no effect on the hardware. This condition is usually considered 
                        an error. }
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
            int num_dependants = search1.GetNumberOfDependants();
            @endcode
            @par See also        
            - Axis object - various services. 
            */
            int GetNumberOfDependants() const;

            /**
            @par Synopsis
            
            - int myStepCount = mySearch.GetNumberOfSteps ();
            
            @par Description
     
            The GetNumberOfSteps method returns the number of steps
            assignment of the Axis object assigned to the search.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the number of steps of the search. }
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
            int num_steps = search1.GetNumberOfSteps();
            @endcode
            @par See also
            - Axis::GetNumberOfSteps method.
            */
            int GetNumberOfSteps() const;

            /**
            @par Synopsis
            
            - SearchErrorsM myErrors = mySearch.Execute (Alg, Mode);
            - SearchErrorsM myErrors = mySearch.Execute (Alg, Mode, Pins);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ SearchAlgorithmS Alg }
                 @cell{ I }
                 @startcell       One of #SEARCH_ALGORITHM:
                                  - #SEARCH_BINARY - standard binary search.          
                                  - #SEARCH_LINEAR - standard linear search.          
                                  - #SEARCH_BIN_LIN - coarse binary - fine linear search.          
                                  - #SEARCH_LIN_LIN - coarse linear - fine linear search.          
                                  - #SEARCH_PASS_TO_FAIL - linear pass to fail search.          
                                  - #SEARCH_FAIL_TO_PASS - linear fail to pass search.
                 @endcell
              @endrow
              @startrow
                 @cell{ SearchModeS Mode }
                 @cell{ I }
                 @startcell       One of #SEARCH_MODE:
                                  - #SEARCH_STANDARD - standard input / output search.          
                                  - #SEARCH_OUTPUT - DUT output search. 
                 @endcell
              @endrow
              @startrow
                 @cell{ PinML Pins }
                 @cell{ I }
                 @cell{ Valid PinML object. }
              @endrow
            @endtable
            @par Description
     
            The Execute method will execute a parameter search using the
            defined Axis, the tester parameters affected by the Axis parameters, the user
            defined measure callback, and an algorithm and mode defined on the method call.
            Optionally the user can choose to collect per pin results by passing a PinML
            parameter into the method.<br>
            The search supports six unique algorithms over two modes. 
                      
            The modes of the search are standard and output: 
            - The standard search is global and typically
            used for searching input parameters. 
            - The output search is DUT pin specific and
            fully parallel, but only works when searching parameters that react to the
            output of the DUT.
            
            The algorithms are binary search, linear search, binary -
            linear search which does a coarse binary search followed by a fine linear
            search, linear - linear search which does a coarse search linear followed by a
            fine linear search, linear search for a pass to fail transition, and linear
            search for a fail to pass transition.
            
            The user defines the measure callback by using the @ref Method_Callback "Callback Registration" 
            CallbackFunction(callback) class definition, where callback is the name of the routine to 
            be executed for each Search step.
            
            The Search object is complex and has multiple inputs that need
            to be properly resolved. If the search is executed and any of the input data or
            context is not valid, the Execute method will stop and issue an error. Also a
            search can error due to the conditions of the DUT but these errors should be
            handled by the consumer of the search. The returned search status values that
            will not stop and error are #SEARCH_NO_ERRORS, #SEARCH_NO_EXEC, #SEARCH_NO_FAIL,
            #SEARCH_NO_PASS, and SEARCH_MULTIPLE. The search status values that will be
            considered setup errors are #SEARCH_BAD_INPUT, #SEARCH_BAD_AXIS, #SEARCH_BAD_MEASURE,
            and #SEARCH_NO_HARDWARE.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Alg }
                 @cell{ SearchAlgorithmS enumerated indicating which search algorithm to use. 
                        The binary algorithm is the fastest but can be affected by DUT conditions\, 
                        the binary - linear is next\, followed by the linear - linear\, and the 
                        three linear searches are the slowest. }
              @endrow
              @startrow
                 @cell{ Mode }
                 @cell{ SearchModeS enumerated indicating the search mode\, standard or input. 
                        The output search is much faster than the standard search due to it's 
                        parallel nature but that is why it is not appropriate for searching input 
                        parameters. }
              @endrow
              @startrow
                 @cell{ Pins }
                 @cell{ Pin group to collect per pin results or not. The search will collect 
                        a global result regardless of this field. The pins in the PinML field 
                        should be a subset of any defined PinFilter in the Axis. The per pin 
                        results for the output mode search is virtually for free in performance\, 
                        but the can incur significant execution time on the standard search. 
                        The results can be read using the GetPinResults method. If an invalid 
                        PinML or empty PinML is passed in the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ SearchErrorsM structured variable which will contain a #SEARCH_ERRORS 
                        result per site. }
              @endrow
            @endtable
            @par Context
            The Search will fault if called out of the context of the entry
            setup objects or out of the context of a defined measure callback.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0001 - Invalid pins
            - ERR0002 - Invalid parameter
            @par Examples
            @code
            SearchErrors search_result = search1.Execute(SEARCH_LINEAR, SEARCH_OUTPUT, Pins);
            @endcode
            @par See also
            - Axis object - various services.
            - GetPinResults() method - reading the per pin results.
            */
            SearchErrorsM Execute( const SearchAlgorithmS& Alg );

            /**
            @par Synopsis
            
            - SearchErrorsS myErrors = mySearch.ExecuteStep (Step);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int or IntM Step }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than or equal 
                        to the value returned from the GetNumberOfSteps method. }
              @endrow
            @endtable
            @par Description
     
            The ExecuteStep method provides the user of the Search with the
            mechanism to directly control the search algorithm. The Search object becomes a
            slave to the user for setting up a specific step point of the Axis and updating
            the resulting tester resources with their new values. The user can then execute
            the desired task.
            @note It is very important that the Restore method is called after
            this type of search is executed. Failure to do so can leave the parameters of
            the Axis in a state that can cause issues later in testing.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Step }
                 @cell{ Integer with the step value desired. The Axis and Search provide 
                        supports one more step than the number of steps specified to deal 
                        with coverage of both the Start and Stop values. An example is an 
                        Axis with Start at 10nS\, Stop at 20nS\, and number of steps at two 
                        will have three points (10nS\, 15nS\, 20nS). }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ SearchErrorsS enumerated used to indicate any setup errors. The 
                        search algorithm errors due to transitions should never be returned 
                        with this method. }
              @endrow
            @endtable
            @par Context
            The Search will fault if called out of the context of the entry
            setup objects.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code

                Unison objects:

                    __WaveformTable WFTable1 {
                        __T0 = __Expression { __String = "t_per"; __Type = ANY_REAL; }     // "t_per" spec parameter as the period expr.
                        __FormatSet LTXC_Formats;
                        __AliasMap LTXC_MSDMap;
                          ...
                          ...
                    }

                    __Axis Axis_tper {
                        __NumberSteps = __Expression { __String = "20"; }                  // 21 test points (incl. end points) in the search
                        __ParameterVariance {
                            __Param t_per;                                                 // the period parameter used by the WFTable
                            __Start = __Expression { __String = "200ns"; __Type = s; }
                            __Stop = __Expression { __String = "100ns"; __Type = s; }
                        }
                    }


                Unison code:

                    Search search_tper;                                           // create a Search object
                    Axis axis_tper = Axis::Find("Axis_tper"); 
                    search_tper.SetAxis(axis_tper);                               // associate an Axis object to the Search object
                    int num_steps = search_tper.GetNumberOfSteps();

                    for (int ii=0; ii<=num_steps; ++ii) {
                        SearchErrorsS step_result = search_tper.ExecuteStep(ii);  // step the Search object one Axis step at a time
                        if (step_result == SEARCH_NO_ERRORS) {
                            < perform-the-test >
                        }
                    }
                    search_tper.Restore (false);                                  // restore the hardware to pre-search conditions

            @endcode
            @par See also
            - Axis object - various services.
            - GetErrorString() method - string version of error status.
            - GetNumberOfSteps() method - number of steps defined for Search.
            - GetPresentStep() method - get present step setting.
            */
            SearchErrorsS ExecuteStep( int Step );
            /** See @ref ExecuteStep() */
            SearchErrorsM ExecuteStep( const IntM &Step );

            /**
            @par Synopsis
            
            - int myStep = mySearch.GetPresentStep ();
            
            @par Description
     
            The GetPresentStep method returns the presently assigned step
            point number or returns a negative 1 (-1) to indicate the search is not
            presently active. This method is provided to allow the step context to be
            carried with the search object for distributed search techniques.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the present step of -1 indicating Search is 
                        not active. }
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
            int present_step = search1.GetPresentStep();
            @endcode
            @par See also
            - Axis object - various services.
            - ExecuteStep() method - direct manipulation of Search.
            */
            int GetPresentStep( SITE Site ) const;
            /** See @ref GetPresentStep(). This version returns the step as 
            a multisite Int for all sites. */
            IntM GetPresentStep() const;

            /**
            @par Synopsis
            
            - FloatM myValue = mySearch.GetValue ();
            
            @par Description
     
            The GetValue method will return the value of the Search after execution.
            The value will represent either the present step value or the result
            of the Search Execute of an algorithm. 

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM value representing the user value at the specified step index. }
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
            FloatM returned = search.GetValue();
            @endcode
            @par See also
            - Axis::GetValue - get a value out of another variance.
            - ExecuteStep() method - direct manipulation of Search.
            - Execute() method - packaged search by algorithm.
            - GetLastPassStep() - get the last passing step value from search.
            - GetLastFailStep() - get the last failing step value from search.
            */
            FloatM GetValue() const;

            /**
            @par Synopsis
            
            - FloatM myPassVal = mySearch.GetLastPass ();
            
            @par Description
     
            The GetLastPass method will return the value of the Search last passing point
            of the search after execution. The value will represent the last pass 
            step value.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM value representing the last passing value. }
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
            FloatM returned = search.GetLastPass();
            @endcode
            @par See also
            - Axis::GetValue - get a value out of another variance.
            - ExecuteStep() method - direct manipulation of Search.
            - Execute() method - packaged search by algorithm.
            - GetLastFail() - get the last failing value from search.
            - GetLastPassStep() - get the last passing step value from search.
            - GetLastFailStep() - get the last failing step value from search.
            */
            FloatM GetLastPass() const;

            /**
            @par Synopsis
            
            - FloatM myFailVal = mySearch.GetLastFail ();
            
            @par Description
     
            The GetLastFail method will return the value of the Search last failing point
            of the search after execution. The value will represent the last fail 
            step value.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM value representing the last failing value. }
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
            FloatM returned = search.GetLastFail();
            @endcode
            @par See also
            - Axis::GetValue - get a value out of another variance.
            - ExecuteStep() method - direct manipulation of Search.
            - Execute() method - packaged search by algorithm.
            - GetLastPass() - get the last passing value from search.
            - GetLastPassStep() - get the last passing step value from search.
            - GetLastFailStep() - get the last failing step value from search.
            */
            FloatM GetLastFail() const;

            /**
            @par Synopsis
            
            - IntM myPassStep = mySearch.GetLastPassStep ();
            
            @par Description
     
            The GetLastPassStep method returns the step value of the last
            passing point in the search algorithm. This is provided as a service so the
            search result can be qualified to passing condition which is typical for edge
            searches.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the last passing step or -1 indicating 
                        Search has not been Executed. }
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
            int pass_step = search1.GetLastPasstStep();
            @endcode
            @par See also
            - Axis object - various services.
            - Execute() method - packaged search by algorithm.
            */
            IntM GetLastPassStep() const;

            /**
            @par Synopsis
            
            - IntM myFailStep = mySearch.GetLastFailStep ();
            
            @par Description
     
            The GetLastFailStep method returns the step value of the last failing
            point in the search algorithm. This is provided as a service to be symmetrical
            with the GetLastPassStep() method.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the last failing step or -1 indicating 
                        Search has not been Executed. }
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
            int fail_step = search1.GetLastFailStep();
            @endcode
            @par See also
            - Axis object - various services.
            - Execute() method - packaged search by algorithm.
            */
            IntM GetLastFailStep() const;

            /**
            @par Synopsis
            
            - Search mySearch = Search::Find (Name);
            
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
     
            The Find static method is used to look up a previously created
            Search object based on a specified name.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison SignalHeader to look up in the form of a StringS 
                        structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Search which will be either invalid or a valid 
                        reference to the requested Search object. If the Name parameter 
                        matches a Unison object of a different type than Search\, an 
                        invalid object reference will be returned. }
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
            Search src = Search::Find("MySearch");
            if (src == UTL_VOID)
                src = CreateSearch("MySearch");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            - CreateSearch() function - Create a Search object.
            */
            static Search Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static Search Find( const char * );    // finds an object by name
            /**
            @par Synopsis 
            
            - Search mySearch = Search::Create ();
            - Search mySearch = Search::Create (Name); 
            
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
                      
            The Create() method is used to create a Search in the role of
            support object, optionally based on a specified name. Any Unison object
            created as a result of this function will not be saved in the program ASCII
            source.
                      
            Create() will create an object that has persistence and can be reused. It
            provides better performance because it is created and resolved once and 
            is reused after that without needing to resolve again. The typical usage
            is to create the Search by name and then use Find() to find it by name
            next time it is needed.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Optional name of Search to create in the form of a StringS 
                        structured variable. If the Name parameter is not supplied the 
                        Unison version of the object will be created as a temporary and 
                        automatically deleted once the Search variable goes out of scope. 
                        If the name is supplied\, the Unison Search object will not be 
                        automatically deleted so it can be found later. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Search which will be either invalid or 
                        a valid reference to the requested Search. If any error 
                        occurs in the creation due to the input parameters\, an 
                        invalid object reference will be returned. }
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
            Search src = Search::Find("MySearch");
            if (src == UTL_VOID)
                src = Search::Create("MySearch");
            @endcode
            @par See also
            - Find() method - Look up of an existing Search by name.
            - DeleteObject() function - Delete a support object.
            */
            static Search Create(); // create an anonymous object
            /** See @ref Create(). Create a named Search object */
            static Search Create( const StringS & ); // create a named object
            /** See @ref Create(). Create a named Search object */
            static Search Create( const char * );    // create a named object


        private:
    };

    // FUNCTION DECLARATION ****************************************************
    /** See @ref Search::Create(). Create an anonymous Search object */
    Search CreateSearch();
    /** See @ref Search::Create(). Create a named Search object */
    Search CreateSearch( const StringS & );
    /** See @ref Search::Create(). Create a named Search object */
    Search CreateSearch( const char* );
    /** @} */

} // namespace UTL
//------------------------------------------------------------------------------


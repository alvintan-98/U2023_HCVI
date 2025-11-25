////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  TestGroup.h
// Created: Tuesday January 29, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/29       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonVars.h"
#include "GlobalEnums.h"

// UTL namespace
namespace UTL
{
    /** @file
    @brief Defines @ref TestAPIs "TestGroup" object APIs */
    // ENUM DECLARATION ****************************************************
    enum TestGroupType {
        TESTGROUP,
        CONCURRENT_TESTGROUP
    };
    typedef EnumS<TestGroupType> TestGroupTypeS;

    // CLASS DECLARATION *******************************************************

    /** @brief %Object used for test execution */
    class TestGroup : public Object
    {
        public:
        /** @defgroup TestAPIs TestGroup
        @{
        @ingroup ObjectAccess
        @par TestGroup

        The TestGroup object is a reference to an instance of the Unison TestGroup
        object as programmed by the 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_TestTool">Test Tool</a>.
        The TestGroup object provides access to the
        parameters of the TestGroup object for read and situational modification.

        @par Instantiation

        The TestGroup object is a reference object. It is not possible to
        create or delete TestGroup objects. Please use the TestTool
        to perform these operations.
        */
            /**
            @par Synopsis
            
            - TestGroup myTestGroup(Name);
            - TestGroup myTestGroup = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the 
                         compiler will create from a string as needed. }
              @endrow
            @endtable

            @par Description

            The string initialization constructor and operator equal
            string method are supplied as a convenient way to lookup a
            Unison object by name.

            These services are functionally the same as the global
            GetObject function. If the Unison object is not found they
            will fault, forcing the developer to fix the situation.
            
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

            -     ERR0013 - Object not found.

            -     ERR0014 - Object does not match type.

            @par Examples
            @code
TestGroup test1 = "InputLeakage";
test1 = "PowerShorts";
            @endcode

            @par See Also

            - Object::GetType() - Use of object type
            enumeration.

            - GetObject() function -
            Find object with faults enabled.

            */
            TestGroup();
            /** See @ref TestGroup() */
            TestGroup( const Object & );
            /** See @ref TestGroup() */
            TestGroup( const TestGroup & );
            /** See @ref TestGroup() */
            explicit TestGroup( const MagicVar & );
            /** See @ref TestGroup() */
            TestGroup( const StringS & );
            /** See @ref TestGroup() */
            TestGroup( const char * );
            /** See @ref TestGroup() */
            ~TestGroup();

            /** See @ref TestGroup() */
            TestGroup & operator= ( const Object & );
            /** See @ref TestGroup() */
            TestGroup & operator= ( const TestGroup & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /** @defgroup testEntryObjs TestGroup Entry and Exit Objects
            @ingroup TestAPIs
            @{
            These APIs apply to the TestGroup entry and exit objects. */
            /**
            @par Synopsis
            
            - int myMaskCount = myTestGroup.GetNumberOfMasks ();

            @par Description
                    
            Returns the number of Mask entry objects used with the TestGroup 
            object.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @emptycell
              @endrow
              @startrow
                 @cell{ int }
                 @cell{ Number of Mask entry objects }
              @endrow
            @endtable

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also
            
             - GetMask() - get specific Mask objects
            */
            int  GetNumberOfMasks() const;

            /**
            @par Synopsis
            
            - Mask myMask = myTestGroup.GetMask (Index);
            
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
                        than the value returned from the 
                         GetNumberOfMasks() method. }
              @endrow
            @endtable

            @par Description
                      
            Returns access to the Mask object based on the Index.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also
            
            - GetNumberOfMasks() - find out how many Masks are attached 
            to the TestGroup object.

            */
            Mask GetMask( int Index ) const;

            /**
            @par Synopsis
            
            - int myEntryObjCount = myTestGroup.GetNumberOfEntryObjects ();

            @par Description
                    
            Returns the number of Entry Objects assigned to the TestGroup 
            object.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfMasks() - find out how many Masks are attached 
            to the TestGroup object.
            */
            int    GetNumberOfEntryObjects() const;

            /**
            @par Synopsis
            
            - Object myObject = myTestGroup.GetEntryObject (Index);
            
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
                        than the value returned from the 
                         GetNumberOfEntryObjects() method. }
              @endrow
            @endtable

            @par Description
            
            Returns access to the entry object based upon the Index 
            value.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfEntryObjects() - find out how many Entry 
              objects are attached to the TestGroup object.
            - GetMask() - get specific Mask objects
            */
            Object GetEntryObject( int Index ) const;

            /**
            @par Synopsis
            
            - int myExitObjCount = myTestGroup.GetNumberOfExitObjects ();

            @par Description

            Returns the number of Exit Objects assigned to the TestGroup 
            object.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also
            
            - GetExitObject() - get access to the specified exit object
            */
            int    GetNumberOfExitObjects() const;

            /**
            @par Synopsis
            
            - Object myObj = myTestGroup.GetExitObject (Index);
            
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
                        than the value returned from the 
                        GetNumberOfExitObjects() method. }
              @endrow
            @endtable

            @par Description
            
            Get access to the exit object specified by the Index.          

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter


            @par See Also

            - GetNumberOfExitObjects() - find out how many Exit objects 
            are attached to the TestGroup object.
            */
            Object GetExitObject( int Index ) const;

            /**
            @par Synopsis
            
            - int myBlockCount = myTestGroup.GetNumberOfBlocks ();

            @par Description
            
            Returns the number of test blocks plus one in the TestGroup object.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also
            
            - GetBlockTitle() - get the title of the specified block

            */
            int       GetNumberOfBlocks() const;

            /** @} */
            /** @defgroup testBlocks TestGroup Block Routines
            @ingroup TestAPIs
            @{
            These APIs apply to the test blocks in the TestGroup. */
            
            /**
            @par Synopsis
            
            - StringS myBlockName = myTestGroup.GetBlockTitle (Index);
            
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
                        than the value returned from the 
                        GetNumberOfBlocks() method. }
              @endrow
            @endtable

            @par Description

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter


            @par See Also

            - GetNumberOfBlocks() method -
            number of blocks in the TestGroup object.
            */
            StringS   GetBlockTitle( int Index ) const;

            /**
            @par Synopsis
            
            - BoolM myBlockEnable = myTestGroup.GetBlockEnable (Index);
            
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
                        than the value returned from the 
                        GetNumberOfBlocks() method. }
              @endrow
            @endtable

            @par Description
            
            Returns the setting for the Enable for the block.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfBlocks() method -
            number of blocks in the TestGroup object.
            */
            BoolM     GetBlockEnable( int Index ) const;

            /**
            @par Synopsis
            
            - StringS myBlockExec = myTestGroup.GetBlockExecName( Index );
            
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
                        than the value returned from the 
                        GetNumberOfBlocks() method. }
              @endrow
            @endtable

            @par Description
            
            Returns the name of the TestMethod or Function which is the Exec object
            for the block.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfBlocks() method -
            number of blocks in the TestGroup object.
            */
            StringS GetBlockExecName( int Index ) const;

            /**
            @par Synopsis
            
            - TMResultM myBlockResult = myTestGroup.GetBlockResult (Index);
            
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
                        than the value returned from the 
                        GetNumberOfBlocks() method. }
              @endrow
            @endtable

            @par Description
            
            Returns the multisite #TMResultM for the block specified by Index.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfBlocks() method -
            number of blocks in the TestGroup object.
            */
            TMResultM GetBlockResult( int Index ) const;

            /**
            @par Synopsis
            
            - int myArgCount = myTestGroup.GetNumberOfArguments (Index);
            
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
                        than the value returned from the 
                        GetNumberOfBlocks() method. }
              @endrow
            @endtable

            @par Description
            
            Returns the number of arguments for the call in the block
            specified by Index.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfBlocks() method -
            number of blocks in the TestGroup object.
            */
            int      GetNumberOfArguments( int Index ) const;

            /**
            @par Synopsis
            
            - StringS myArgName = myTestGroup.GetArgumentName (Index, ArgIndex);
            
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
                        than the value returned from the 
                        GetNumberOfBlocks() method. }
              @endrow
              @startrow
                 @cell{ int ArgIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less
                        than the value returned from the 
                        GetNumberOfArguments() method. }
              @endrow
            @endtable

            @par Description
            
            Returns the name of the argument specified by the ArgIndex
            in the test block specified by Index.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ Specifies which block in the TestGroup object }
              @endrow
              @startrow
                 @cell{ int ArgIndex }
                 @cell{ Specifies which argument in the test block }
              @endrow
              @startrow
                 @cell{ Return StringS }
                 @cell{ The name of the argument }
              @endrow
            @endtable
            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfBlocks() -
            number of blocks in the TestGroup object.
            - GetNumberOfArguments() -
            number of arguments in the TestGroup block.
            */
            StringS  GetArgumentName( int Index, int ArgIndex ) const;

            /**
            @par Synopsis
            
            - BasicVar myArg = myTestGroup.GetArgument (Index, ArgIndex);
            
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
                        than the value returned from the 
                        GetNumberOfBlocks() method. }
              @endrow
              @startrow
                 @cell{ int ArgIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less
                        than the value returned from the 
                        GetNumberOfArguments() method. }
              @endrow
            @endtable

            @par Description
            
            Returns access to the specified argument in the specified 
            test block.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ Specifies which block in the TestGroup object }
              @endrow
              @startrow
                 @cell{ int ArgIndex }
                 @cell{ Specifies which argument in the test block }
              @endrow
              @startrow
                 @cell{ Return BasicVar }
                 @cell{ Access to the argument }
              @endrow
            @endtable

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfBlocks() -
            number of blocks in the TestGroup object.
            - GetNumberOfArguments() -
            number of arguments in the TestGroup block.
            */
            BasicVar GetArgument( int Index, int ArgIndex ) const;

            /** @} */
            /** @defgroup testResults TestGroup Results and Ports
            @ingroup TestAPIs
            @{
            */
            /**
            @par Synopsis
            
            - TMResultM myResult = myTestGroup.GetTestResult ();

            @par Description
            
            Returns the overall #TMResultM for the TestGroup object.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also
            
            - GetExitedPorts() - get exit ports
            - GetBlockResult() - get the results of test block

            */
            TMResultM GetTestResult() const;

            /**
            @par Synopsis
            
            - IntM myPorts = myTestGroup.GetExitedPorts ();

            @par Description
            
            Returns the multisite exit ports resulting from test execution.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also
        
            - GetTestResult() - get overall test result

            */
            IntM GetExitedPorts() const;

            /**
            @par Synopsis
            
            - int myPortCount = myTestGroup.GetNumberOfPorts ();

            @par Description
            
            Returns the number of Exit Ports defined for the TestGroup object.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also
            
            - GetExitedPorts() - get port results

            */
            int  GetNumberOfPorts() const;

            /**
            @par Synopsis
            
            - int myActionCount = myTestGroup.GetNumberOfPortActions ();

            @par Description
            
            Returns the number of port actions defined for the TestGroup object.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetNumberOfPorts() - get the number of ports

            */
            int  GetNumberOfPortActions() const;

            /**
            @par Synopsis
            
            - Expression myPortExpr = myTestGroup.GetPortExpression (Index);
            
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
                        than the value returned from the 
                        GetNumberOfPorts() method. }
              @endrow
            @endtable

            @par Description
            
            Returns the port expression for the port identified by Index.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter


            @par See Also

            - GetNumberOfPorts() - get the number of ports defined.
            */
            Expression GetPortExpression( int Index ) const;

            /**
            @par Synopsis
            
            - Expression myPortAction = myTestGroup.GetPortActionExpression (Index);
            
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
                        than the value returned from the 
                        GetNumberOfPorts() method. }
              @endrow
            @endtable

            @par Description
            
            Returns the port action expression for the port specified by
            Index.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also

            - GetNumberOfPorts() - get the number of ports defined.
            */
            Expression GetPortActionExpression( int Index ) const;

            /**
            @par Synopsis
            
            - IntM myPortTally = myTestGroup.GetPortCounts (Index);
            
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
                        than the value returned from the 
                        GetNumberOfPorts() method. }
              @endrow
            @endtable

            @par Description
                      
            Returns the number of times each port has been exited, for
            each site.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            -     ERR0002 - Invalid parameter

            @par See Also
            
            - GetNumberOfPorts() - get the number of ports defined.
            */
            IntM GetPortCounts( int Index ) const;

            /**
            @par Synopsis
            
            - TestGroup myTestGroup = TestGroup::Find(Name);
            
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
                      
            The Find static function is used to look up a Unison TestGroup
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison TestGroup to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type TestGroup which will be either invalid
                        or a valid reference to the requested TestGroup.
                        If the Name parameter matches a Unison object
                        of a different type than TestGroup\, an invalid object reference will be returned. }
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
TestGroup test1 = TestGroup::Find("InputLeakage");
            @endcode

            @par See Also

            - FindObject() function - Look up of an
            existing object by name.
            */
            /** @} */
            static TestGroup Find( const StringS & ); // finds an object by name

            /** See @ref Find() */
            static TestGroup Find( const char * );    // finds an object by name

            /** @} */
            /** @addtogroup testBlocks
            @ingroup TestAPIs
            @{ */
            /**
            @par Synopsis

            - StringS1D myBlockTags = myTestGroup.GetTagNames(blockIndex, argName);

            @par Description

            Each ArrayOf argument row may have user tags applied, to allow the user
            to add meaning to the values for each row. From within the code, the tag
            names can be retrieved using this syntax, where argName is the name of
            the ArrayOf parameter.
                    
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int blockIndex }
                 @cell{ Which block in the TestGroup object is being referenced. }
              @endrow
              @startrow
                 @cell{ StringS &argName  }
                 @cell{ Name of ArrayOf parameter to get tag names of. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS1D array of tag names }
              @endrow
            @endtable

            @par See Also

            - RunTimeCache::GetActiveTestBlockTagNames() - get argument tags for the active TestGroup object

            */
            StringS1D GetTagNames(int blockIndex, const StringS &argName) const;
            /** @} */
            /** @defgroup testProps TestGroup Node Properties
            @ingroup TestAPIs
            @{ */
            /**
            @par Synopsis
            
            - TestGroupTypeS myTestType = myTestGroup.GetTestGroupType();

            @par Description
            
            Returns the type of the TestGroup object, either #TESTGROUP or
            #CONCURRENT_TESTGROUP.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetNumberOfPorts() - get the number of ports
            - @ref FlowNodeAPIs

            */
            TestGroupTypeS GetTestGroupType() const;
            /**
            @par Synopsis
            
            - StringS myMajorID = myTestGroup.GetMajorIdString();

            @par Description
            
            Returns the MajorID for the TestGroup object, expressed as
            a StringS. The MajorID is added to each datalogged MinorID
            to produce a unique test number.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetMajorId() - get the MajorID as an int.
			- @ref FlowNodeAPIs
            */
            StringS GetMajorIdString() const;
            /**
            @par Synopsis
            
            - int myMajorID = myTestGroup.GetMajorId();

            @par Description
            
            Returns the MajorID defined for the TestGroup object. The
            MajorID is added to each datalogged MinorID to produce a
            unique test number.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetMajorIdString() - get the MajorID as a StringS
            - @ref FlowNodeAPIs

            */
            int GetMajorId() const;
            /**
            @par Synopsis
            
            - myTestGroup.SetMajorId(int Major);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int Major }
                 @cell{ Value to set the MajorID to. }
              @endrow
            @endtable

            @par Description
            
            Sets the MajorID for the TestGroup object. The MajorID is
            added to each datalogged MinorID to produce a unique test 
            number.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetMajorId() - get the MajorID as an int.
            - @ref FlowNodeAPIs

            */
            void SetMajorId(int Major);
            /**
            @par Synopsis
            
            - FloatS myTestTime = myTestGroup.GetExecuteTime();

            @par Description
            
            Returns the last execution time for the TestGroup object.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - @ref FlowNodeAPIs

            */
            FloatS GetExecuteTime() const;
			/** @} */
            /** @defgroup cctest Concurrent TestGroup Routines
            @ingroup TestAPIs
            @{
            These APIs apply in the case of #CONCURRENT_TESTGROUP. */
            /**
            @par Synopsis
            
            - int mySectionCount = myTestGroup.GetNumberOfSections();

            @par Description
            
            Returns the number of sections defined for the Concurrent TestGroup object.

            @par Context
            Not context dependent.

            @par Restrictions
            Only valid for #CONCURRENT_TESTGROUP TestGroup objects

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetSectionName() - get the name of the section

            */
            int GetNumberOfSections() const;
            /**
            @par Synopsis
            
            - StringS mySectionName = myTestGroup.GetSectionName(SectionIndex);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int SectionIndex }
                 @cell{ Value less than that returned by GetNumberOfSections(). }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS name of the specified TestGroup section }
              @endrow
            @endtable

            @par Description
            
            Returns the section name for the Concurrent TestGroup section.

            @par Context
            Not context dependent.

            @par Restrictions
            Only valid for #CONCURRENT_TESTGROUP TestGroup objects

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetNumberOfSections() - get the number of sections as an int.

            */
            StringS GetSectionName(int SectionIndex) const;
            /**
            @par Synopsis
            
            - int myTestCount = myTestGroup.GetNumberOfTestGroups(SectionIndex);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int SectionIndex }
                 @cell{ Value less than that returned by GetNumberOfSections(). }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Number of TestGroups in the specified section }
              @endrow
            @endtable

            @par Description
            
            Returns the number of TestGroups in the specified Concurrent
            TestGroup section.

            @par Context
            Not context dependent.

            @par Restrictions
            Only valid for #CONCURRENT_TESTGROUP TestGroup objects

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetNumberOfSections() - get the number of sections as an int.

            */
            int GetNumberOfTestGroups(int SectionIndex) const;
            /**
            @par Synopsis
            
            - TestGroup myTestGroup = myTestGroup.GetTestGroups(SectionIndex, TestGroupIndex);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int SectionIndex }
                 @cell{ Value less than that returned by GetNumberOfSections(). }
              @endrow
              @startrow
                 @cell{ int TestGroupIndex }
                 @cell{ Value less than that returned by GetNumberOfTestGroups(). }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ TestGroup in the specified section }
              @endrow
            @endtable

            @par Description
            
            Returns the specified TestGroup object in the specified Concurrent
            TestGroup section.

            @par Context
            Not context dependent.

            @par Restrictions
            Only valid for #CONCURRENT_TESTGROUP TestGroup objects

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - GetNumberOfSections() - get the number of sections as an int.
            - GetNumberOfTestGroups() - get the number of TestGroups in 
            the section.

            */
            TestGroup GetTestGroup(int SectionIndex, int TestGroupIndex) const;
             
             /** @} */
            /** @defgroup TestgroupCharacterization TestGroup Characterization Access
            @ingroup TestAPIs
            @{
            These routines provide access to Characterization ShmooData
            object named result enable flags. The TestGroup object captures
            the user's decisions on which results are to be characterized or
            not. These flags are saved as part of the test program to allow
            the same characterizations to be run the next time the program
            is loaded. These routines allow runtime access to the enable
            flags. These routines would be used in a user program only under
            unusual circumstances.
            */

           /**
            @par Synopsis
            
            - myTestGroup.RegisterCharacterizationResult(ResultName, Enable);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ char* ResultName }
                 @cell{ I }
                 @cell{ Characterization result enable name in the form of &lt;block name&gt;.&lt;result name&gt;. }
              @endrow
              @startrow
                 @cell{ bool Enable }
                 @cell{ I }
                 @cell{ Enable is the initial enable flag state. }
              @endrow
	        @endtable

            @par Description
            
            Register the given characterization result enable flag name and specify an initial enable flag state in this TestGroup.
	        If this result name has already been registered, then only the enable state will be updated.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - DeleteCharacterizationResult() - Deletes the given ResultName enable.
	        - GetCharacterizationResultEnable() - Returns the enable flag for the given ResultName.
	        - GetCharacterizationResultNames() - Returns an array of ResultNames.
            */
	    void RegisterCharacterizationResult(const char* ResultName, bool Enable);
            /**
            @par Synopsis
            
            - myTestGroup.DeleteCharacterizationResult(ResultName);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ const char* ResultName }
                 @cell{ I }
                 @cell{ Characterization result enable name in the form of &lt;block name&gt;.&lt;result name&gt;. }
              @endrow
	        @endtable

            @par Description
            
            Delete the given characterization result enable flag from this TestGroup.
	        An error will be reported if the result name is not valid.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - RegisterCharacterizationResult() - Register the given characterization enable flag.
	        - GetCharacterizationResultEnable() - Returns the enable flag for the given ResultName.
	        - GetCharacterizationResultNames() - Returns an array of Result Names enable flags.
            */
	    void DeleteCharacterizationResult(const char* ResultName);
            /**
            @par Synopsis

            - bool myEnable = myTestGroup.GetCharacterizationResultEnable(ResultName);

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ char* ResultName }
                 @cell{ I }
                 @cell{ Characterization result enable name in the form of &lt;block name&gt;.&lt;result name&gt;. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ I }
                 @cell{ The enable flag setting for the given ResultName }
              @endrow
	        @endtable

            @par Description
            
            Returns the value of enable flag for the given characterization result name in this TestGroup.
	    If the result name has not been registered, register it and set the enable flag to false. 

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - RegisterCharacterizationResult() - Register the given characterization enable flag.
            - DeleteCharacterizationResult() - Deletes the given ResultName enable.
	        - GetCharacterizationResultNames() - Returns an array of Result Names enable flags.
            */
	    bool GetCharacterizationResultEnable(const char* ResultName) const;
            /**
            @par Synopsis

	        - StringS1D myResultNames = myTestGroup.GetCharacterizationResultNames();

            @par Description
            
            Returns a StringS1D array of all the characterization enable flag result names in this TestGroup in the form of &lt;block name&gt;.&lt;result name&gt;.

            @par Context
            Not context dependent.

            @par Restrictions
            No restrictions apply.

            @par Errors

            -     ERR0010 - Invalid object

            @par See Also
            
            - RegisterCharacterizationResult() - Register the given characterization enable flag.
            - DeleteCharacterizationResult() - Deletes the given ResultName enable.
	        - GetCharacterizationResultEnable() - Returns the enable flag for the given ResultName.
            */
	    StringS1D GetCharacterizationResultNames() const;
			/** @} */

            /** @addtogroup testBlocks
            @ingroup TestAPIs
            @{ */
            /**
            @par Synopsis

            - myTestGroup.RegisterLimitStruct(BlockIndex, Limit);

            @par Description

            This method registers the LimitStruct with a Test block for
            test sampling and test skipping. It is only needed if
            test sampling or test skipping are in use, and if
            the test may not be in the flow during the first run.
                    
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ int BlockIndex }
                 @cell{ Which block in the TestGroup object is being referenced. }
              @endrow
              @startrow
                 @cell{ LimitStruct &Limit  }
                 @cell{ LimitStruct to register }
              @endrow
            @endtable
                      
            @sa
            - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">Test Sampling</a>
            - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSkipping">Test Skipping</a>
            - RunTimeCache::LimitStructActive() - find whether LimitStruct is active
            - LimitStruct::Activated() - find whether LimitStruct is active

            */
            void RegisterLimitStruct(int BlockIndex, const LimitStruct &Limit);
            /** @} */

        private:
    };

} // namespace UTL
//------------------------------------------------------------------------------


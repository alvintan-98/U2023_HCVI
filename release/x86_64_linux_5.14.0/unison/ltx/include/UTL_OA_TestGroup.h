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

    // ENUM DECLARATION ****************************************************
    enum TestGroupType {
        TESTGROUP,
        CONCURRENT_TESTGROUP
    };
    typedef EnumS<TestGroupType> TestGroupTypeS;

    // CLASS DECLARATION *******************************************************

    class TestGroup : public Object
    {
        public:


            TestGroup();
            TestGroup( const Object & );
            TestGroup( const TestGroup & );
            explicit TestGroup( const MagicVar & );
            TestGroup( const StringS & );
            TestGroup( const char * );
            ~TestGroup();

            TestGroup & operator= ( const Object & );
            TestGroup & operator= ( const TestGroup & );
            OA_INHERIT_ASSIGN(Object);



            int  GetNumberOfMasks() const;


            Mask GetMask( int Index ) const;


            int    GetNumberOfEntryObjects() const;


            Object GetEntryObject( int Index ) const;


            int    GetNumberOfExitObjects() const;


            Object GetExitObject( int Index ) const;


            int       GetNumberOfBlocks() const;


            

            StringS   GetBlockTitle( int Index ) const;


            BoolM     GetBlockEnable( int Index ) const;


            StringS GetBlockExecName( int Index ) const;


            TMResultM GetBlockResult( int Index ) const;


            int      GetNumberOfArguments( int Index ) const;


            StringS  GetArgumentName( int Index, int ArgIndex ) const;


            BasicVar GetArgument( int Index, int ArgIndex ) const;



            TMResultM GetTestResult() const;


            IntM GetExitedPorts() const;


            int  GetNumberOfPorts() const;


            int  GetNumberOfPortActions() const;


            Expression GetPortExpression( int Index ) const;


            Expression GetPortActionExpression( int Index ) const;


            IntM GetPortCounts( int Index ) const;


            static TestGroup Find( const StringS & ); // finds an object by name

            static TestGroup Find( const char * );    // finds an object by name



            StringS1D GetTagNames(int blockIndex, const StringS &argName) const;


            TestGroupTypeS GetTestGroupType() const;

            StringS GetMajorIdString() const;

            int GetMajorId() const;

            void SetMajorId(int Major);

            FloatS GetExecuteTime() const;


            int GetNumberOfSections() const;

            StringS GetSectionName(int SectionIndex) const;

            int GetNumberOfTestGroups(int SectionIndex) const;

            TestGroup GetTestGroup(int SectionIndex, int TestGroupIndex) const;
             



	    void RegisterCharacterizationResult(const char* ResultName, bool Enable);

	    void DeleteCharacterizationResult(const char* ResultName);

	    bool GetCharacterizationResultEnable(const char* ResultName) const;

	    StringS1D GetCharacterizationResultNames() const;



            void RegisterLimitStruct(int BlockIndex, const LimitStruct &Limit);

        private:
    };

} // namespace UTL
//------------------------------------------------------------------------------


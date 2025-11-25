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


    // CONSTANT DECLARATION ****************************************************
    // CLASS DECLARATION *******************************************************

    class FlowNode : public Object
    {
        public:

            FlowNode();
            FlowNode( const Object & );
            FlowNode( const FlowNode & );
            explicit FlowNode( const MagicVar & );
            FlowNode( const StringS & );
            FlowNode( const char * );
            ~FlowNode();

            FlowNode & operator= ( const Object & );
            FlowNode & operator= ( const FlowNode & );
            OA_INHERIT_ASSIGN(Object);

            StringS GetMajorIdString() const;

            int  GetMajorId() const;

            void SetMajorId( int Major );

            TestGroup GetTest() const;

            SubFlow GetSubFlow() const;

            Bin     GetBin() const;

            IntM GetPortSelection() const;

            int  GetNumberOfPorts() const;

            FlowNode GetPortConnection( int Index ) const;

            FloatS GetExecuteTime() const;


            static FlowNode Find( const StringS & ); // finds an object by name
            static FlowNode Find( const char * );    // finds an object by name


        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------


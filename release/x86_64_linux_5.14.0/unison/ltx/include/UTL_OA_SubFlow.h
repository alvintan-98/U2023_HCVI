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


    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    class SubFlow : public Object
    {
        public:

            SubFlow();
            SubFlow( const Object & );
            SubFlow( const SubFlow & );
            explicit SubFlow( const MagicVar & );
            SubFlow( const StringS & );
            SubFlow( const char * );
            ~SubFlow();

            SubFlow & operator= ( const Object & );
            SubFlow & operator= ( const SubFlow & );
            OA_INHERIT_ASSIGN(Object);


            int GetNumberOfFlowNodes() const;


            FlowNode GetFlowNode( int Index ) const;


            FlowNode GetStartFlowNode() const;


            FloatS GetExecuteTime() const;


            static SubFlow Find( const StringS & ); // finds an object by name
            static SubFlow Find( const char * );    // finds an object by name


        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------


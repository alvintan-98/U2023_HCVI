////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Profiler.h
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2009/12/02       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"

namespace UTL
{


    // CLASS DECLARATION ***********************************************************

    class Profiler
    {
        public:


            explicit Profiler(const char *Description);
            Profiler(const StringS &Description);
            explicit Profiler(const char *Description, const char *Comment);
            Profiler(const StringS &Description, const StringS &Comment);
            ~Profiler();


            static void Marker(const char *);
            static void Marker(const StringS &);


        private:
            Profiler();
            Profiler(const Profiler &);
            Profiler &operator=(const Profiler &);
            void *operator new(size_t);

            void *pt;
            StringS m_description;
            StringS m_comment;
    };
}
//------------------------------------------------------------------------------


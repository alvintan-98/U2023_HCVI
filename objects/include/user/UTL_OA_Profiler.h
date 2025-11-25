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
    /** @file
    @brief Defines @ref ProfilerAPIs "Profiler" object APIs */
    /** @defgroup ProfilerAPIs Profiler
    @{
    @ingroup ObjectAccess
    @par Profiler
            
    The Profiler object provides access to the Unison
    ProfilerTimer object which profiles execution times when AutoProfiler is
    enabled in the Operator Tool. Instructions for setting up and 
    running the profiler are available in the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_OperatorTool">Operator Tool</a>
    help.
            
    A timer can also be paused during specific code blocks, such as a
    time-variant search routine, see @ref ProfilerDisableContext::ProfilerDisableContext() "ProfilerDisableContext()".

    @par Instantiation
    
    The Profiler object is created when a variable is declared by
    the user and deleted automatically when it goes out of scope.
    */
    // CLASS DECLARATION ***********************************************************

    /** @brief %Object used for auto-profiler execution time capture */
    class Profiler
    {
        public:

            /**
            @par Synopsis
            
            - Profiler myProfiler(Description);
            - Profiler myProfiler(Description, Comment);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const char * or StringS &Description }
                 @cell{ I } 
		         @cell{ Variable that the compiler will create from a string as needed. }
              @endrow
              @startrow
                 @cell{ const char * or StringS &Comment }
                 @cell{ I } 
		         @cell{ Variable that the compiler will create from a string as needed. }
              @endrow
            @endtable

            @par Description

            The constructor starts a timer and the destruction of the object
            stops the timer. Times are logged and used in the profiling report.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Description }
                 @cell{ String variable representing the profiler description in the profiling report. }
              @endrow
              @startrow
                 @cell{ Comment }
                 @cell{ Optional string supplementing the profiler description. } 
              @endrow
            @endtable

            @par Context
            Profiling is valid only when AutoProfiler is enabled and has no
            effect if it is disabled.

            @par Restrictions
            No restrictions apply.

            @par Errors
            No errors apply.

            @par Examples
            @code
Profiler pf("Profile Description", "comment");
            @endcode

            @par See Also

            AutoProfiler in the Operator Tool manual
            */
            explicit Profiler(const char *Description);
             /** See @ref Profiler(const char *Description) */
            Profiler(const StringS &Description);
            /** See @ref Profiler(const StringS &Description) */
            explicit Profiler(const char *Description, const char *Comment);
            /** See @ref Profiler(const char *Description, const char *Comment) */
            Profiler(const StringS &Description, const StringS &Comment);
            /** See @ref Profiler(const StringS &Description, const StringS &Comment) */
            ~Profiler();

            /**
            @par Synopsis
            
            - Profiler::Marker(Comment);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const char * or StringS &Comment }
                 @cell{ I } 
		         @cell{ Variable that the compiler will create from a string as needed. }
              @endrow
            @endtable

            @par Description
                      
            When the function is called, the timer is started and then
            stopped producing an effective mark in the output. The marker description is
            fixed to "Profiler Marker" and Comment adds more information.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Comment }
                 @cell{ Supplements the marker information. }
              @endrow
            @endtable

            @par Context
            Profiling is valid only when AutoProfiler is enabled and has no
            effect if it is disabled.

            @par Restrictions
            No restrictions apply.

            @par Errors
            No errors apply.

            @par Examples
            @code
Profiler::Marker("Marker information");
            @endcode
            */
            static void Marker(const char *);
            /** See @ref Marker() */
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
	/** @} Profiler */
}
//------------------------------------------------------------------------------


////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ENVDebugOption.hxx
// Created:     Feb 25, 2004
//
// Description: ENV Debug options for setting different from cex command
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/25/04  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/envdebug/ENVDebugOption.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(ENVDEBUGOPTION_HXX)
#define ENVDEBUGOPTION_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <limits.h>
#include <stdlib.h>
#include <stdio.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/EV_DebugShmem.hxx>
#include <envdebug/ENVDebugOptionData.hxx>
#include <pointer_base.hxx>

// CONSTANT DECLARATION ********************************************************

// FORWARD REFERENCE ***********************************************************

// CLASS DECLARATION ***********************************************************
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// at present, syntax check will assume that it is suppose to syntax check only the
// execute options because the only way to call it will be in execute mode,
// i.e. from cex or shmem
enum ENVDebugOptionParseMode { OptionStartup, OptionExecute, OptionSyntaxCheck };
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class ENVDebugOption : public EV_DebugShmemBase
{
   public:
      static bool         turn_on( void );

      // This is to access the instance of the env debug
      static ENVDebugOption* instance( void );


      static void readFromSetupFile( void );

      // Because of evtc is running after unload, the static variable needs to
      // set to NULL.
      static void reset( void ) { my_instance = NULL; }

      ~ENVDebugOption( void );

      // When error occurs in the parsing, the error is return as string.
      const ENVDebugOptionData& parsing( int the_argc, const char* the_argv[],
                                         ENVDebugOptionParseMode the_mode = OptionExecute );
      const ENVDebugOptionData& parsing( const char* the_argv,
                                         ENVDebugOptionParseMode the_mode = OptionExecute );

      const ENVDebugOptionData& parseFromFile( const char* the_file,
                                               bool        the_setupFile = false );
      const ENVDebugOptionData& parseFromFile( std::istream&    the_is,
                                               bool        the_setupFile = false );

      bool is_readFromSetupFile( void ) const { return my_setupFile; }

      // Will be in the DbgSummary.cxx
      static void EOTestSummary( void );
      static void EOProgSummary( void );

      // Is in DbgFilename.cxx
      // If the_file is true, write result only to a file
      static bool displayResult( const EV_RefString& the_str, bool the_file = false );

   protected:
      // Need this to be in the protected so there is only one item in the
      // enVision
      ENVDebugOption( void );

   private:
      enum CommandEnum
      {
         UNKNOWN_CMD,
         COUNTER_CMD,
         LAST_CMD     // Add the enumeration command before this command

         // If adding any enumeration here,
         //   1. update the string name in nameOfCommand().
         //   2. update parsing().
         //   3. update the command in cex, do_envdebug().
         //         /vobs/ltx_ui/cex/cex_routines.cxx
         //         /vobs/ltx_ui/cex/help/envdebug.hlp
         //      NOTES: Even though the cex process needs to be updated, there
         //             is actually no need to recompile the cex process, unless
         //             you want to see the help, since all of the parsing is in
         //             the ENVDebugOption::parsing() method.
         //             The envdebug.hlp is an full description of the command
      };


      static ENVDebugOption* get_instance( void );

      bool                   my_setupFile;
      static ENVDebugOption* my_instance;
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef bool(*ENVDebugStartupFunc)(ENVDebugOptionData&);
typedef bool(*ENVDebugParseFunc)(ENVDebugOptionData&, ENVDebugOptionParseMode);
typedef bool(*ENVDebugExecFunc)(ENVDebugOptionData&);
typedef EV_RefString (*ENVDebugHelpOptionsFunc)();
typedef EV_RefString (*ENVDebugHelpDescriptionFunc)();
typedef EV_RefString (*ENVDebugHelpDetailFunc)();
typedef void(*ENVDebugShutdownFunc)();

// for display what options are on when the feature is enabled.  Just the
// option, dont include command name and no '\n' char at the end of string
// Returns: true when feature is on
typedef bool ( *ENVDebugStatusFunc )( EV_RefString& );
typedef bool ( *ENVDebugResetFunc )( void );

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class ENVDebugOptionCallback
{
      // Creating an instance of this class results in registering a callback
      // that will be called when the corresponding debug option is enabled.
      // When registered, required function to be registered are:
      //    ENVDebugParseFunc           -- for syntax check, if no options for
      //                                   the command, the function can just
      //                                   return 'true'
      //    ENVDebugHelpOptionsFunc     -- just the options list, dont
      //                                   include command name
      //    ENVDebugHelpDescriptionFunc -- just one line description of the
      //                                   command without '\n' char
      //    ENVDebugHelpDetailFunc      -- detail help regarding the command.
      //                                   End each paragraph with '\n', but not
      //                                   the last paragraph.
      // All three types of help, as well as status function will be formatted
      // in the ENVDebugOptionCallback's routines.
      //
      // HelpOptions and HelpDescription:
      //    1. Any '\n' or '\t' will be replace by ' '.
      //    2. Any leading space or tailling space will be removed
      //
   public:
      ENVDebugOptionCallback(const char *name,
                             ENVDebugStartupFunc,
                             ENVDebugParseFunc,
                             ENVDebugExecFunc,
                             ENVDebugHelpOptionsFunc,
                             ENVDebugHelpDescriptionFunc,
                             ENVDebugHelpDetailFunc,
                             ENVDebugStatusFunc,
                             ENVDebugShutdownFunc,
                             ENVDebugResetFunc          = NULL,
                             bool the_enableAtStartup   = false,
                             bool the_enableEnvironment = false );
      ENVDebugOptionCallback(const EV_RefString& the_name,
                             ENVDebugStartupFunc,
                             ENVDebugParseFunc,
                             ENVDebugExecFunc,
                             ENVDebugHelpOptionsFunc,
                             ENVDebugHelpDescriptionFunc,
                             ENVDebugHelpDetailFunc,
                             ENVDebugStatusFunc,
                             ENVDebugShutdownFunc,
                             ENVDebugResetFunc          = NULL,
                             bool the_enableAtStartup   = false,
                             bool the_enableEnvironment = false );
      // HelpDetail:
      //    Here are some string to help formatting the detail description for
      //    the feature.
      //      EndLine -- to terminate a paragraph.
      //      ReqLine -- within paragraph, but need a newline
      //      OptLine -- string starting from OptLine is an option string within
      //                 the description.  The option string will be formatted
      //                 like the example here "OptLine".  The option string is
      //                 either terminted with EndLine, ReqLine, or start of
      //                 another OptLine.  Also, the assumption is that the
      //                 first 'word' is actually the option name, the system
      //                 will format the option line as
      //                 follows:
      //                    optionName -- option description
      //                                  more cause cannot fit into single line
      //      TabChar -- will be replaced by a number of spaces to make the
      //                 formmat of the detail description nice and even.

      static const EV_RefString EndLine;   // "\n" string
      static const EV_RefString ReqLine;   // "\r" string
      static const EV_RefString OptLine;   // "\1" string
      static const EV_RefString TabChar;   // "\t" string
      static const EV_RefString HelpStr;
      static const EV_RefString CmdName;   // command name

      ~ENVDebugOptionCallback();

      EV_RefString getOptionName( void ) const { return optionName; }
      void ResetEnabled()    { isEnabled = false; }
      void SetEnabled()      { isEnabled = true; }
      bool IsEnabled() const { return isEnabled; }

      bool isEnableAtStartup( void ) const   { return my_enableAtStartup; }
      bool isEnableEnvironment( void ) const { return my_enableEnvironment; }

      static bool IsEnabled(const char *name);
      static bool CallOptionStartupFunctions(ENVDebugOptionData&);
      static bool CallOptionParseFunctions(ENVDebugOptionData&);
      static bool CallOptionExecuteFunctions(ENVDebugOptionData&);

      enum HelpMode { OptionHelp = 0, DescHelp, DetailHelp };

      // To list the help depending on the HelpMode.  If the HelpMode is
      // DetailHelp, and the_callback is not given, then the detail help of all
      // the callbacks will be generated.
      static bool PrintHelp( ENVDebugOptionData&, HelpMode,
                             ENVDebugOptionCallback* the_callback = NULL,
                             ENVDebugOptionParseMode the_mode     = OptionExecute );

      // Format the status of the enabled debug feature
      static EV_RefString AcquireStatus( ENVDebugOptionData& the_data );

      static bool ResetCallOption( void );

      static bool OptionsAreInitialized() { return haveOptionsInitialized; }

      static bool isCommandName( const char* the_name );

      // This is for ART program to make sure, all callbacks has parse function
      static EV_RefString test_SyntaxCheckFunc( void );

   private:

      EV_RefString                optionName;

      ENVDebugStartupFunc         startupFn;
      ENVDebugParseFunc           parseFn;
      ENVDebugExecFunc            executeFn;
      ENVDebugHelpOptionsFunc     helpOptionsFn;
      ENVDebugHelpDescriptionFunc helpDescriptionFn;
      ENVDebugHelpDetailFunc      helpDetailFn;
      ENVDebugStatusFunc          my_statusFn;
      ENVDebugShutdownFunc        shutdownFn;
      ENVDebugResetFunc           my_resetFn;

      bool                        isEnabled;
      bool                        my_enableAtStartup;
      bool                        my_enableEnvironment;

      static PointerKeeper<ENVDebugOptionCallback>* callbacks;
      static bool           haveOptionsInitialized;
      static int            my_optionNameSpace;
      static bool           my_sorting;

      static ENVDebugOptionCallback* Find(const char *name);

      static void updateOptionNameSpace( void );

      // Due to these two -- parse and execute -- functions implements almost
      // identical routine.
      static bool CallOptionParseExecute( ENVDebugOptionData&,
                                          ENVDebugOptionParseMode );

      static EV_RefString PrintNote( ENVDebugOptionCallback* the_callback = NULL,
                                     const EV_RefString&     the_indent   = "" );

      // To format the help options for all callbacks.
      static EV_RefString PrintOption( ENVDebugOptionData& the_data,
                                       bool                the_description = false,
                                       const char*         the_indent      = "" );

      // To format the help description according to cex help
      static EV_RefString PrintDesc( ENVDebugOptionData& the_data );

      static EV_RefString PrintDetails( ENVDebugOptionData& the_data,
                                        ENVDebugOptionCallback* the_callback,
                                        ENVDebugOptionParseMode the_mode );
      static EV_RefString FormatDetails( const EV_RefString& the_help,
                                         const EV_RefString& the_indent );

      static EV_RefString RewritePara( const EV_RefString& the_para,
                                       const EV_RefString& the_indent );
      // Format each line within each paragraph to be within given line.length()
      static EV_RefString FormatPara( const EV_RefString& the_help,
                                      const EV_RefString& the_indent,
                                      bool   the_eopara      = true,
                                      bool   the_firstIndent = true,
                                      bool   the_replace     = false );

      // Replace any '\n' or '\t' with space, and remove any leading or tailling
      // spaces
      static EV_RefString RewriteLine( const EV_RefString& the_line );

      // Format each line to be no more than line.length()
      static EV_RefString FormatLine( const EV_RefString& the_help,
                                      const EV_RefString& the_indent,
                                      bool                the_eoline = true );


      // Format each option line
      static EV_RefString FormatOptLine( const EV_RefString& the_option );

      // Format the head string for detail help
      static EV_RefString FormatHead( const EV_RefString& the_name );

      static int comparingOptionName( const void* the_arg1, const void* the_arg2, void* );
      static void sortOptionName( void );
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

void displayENVDebugLibraryRevision( void );
std::ostream& operator<<( std::ostream& os, const ENVDebugOption& the_envdebug );

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // ENVDEBUGOPTION_HXX

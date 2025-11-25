////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      UTLErrorHandler.hxx
// Created:     Sep 12, 2007
//
// Description: This is the error handler that includes structured variable.
//    The error handler should be used by calling a global function
//    UTL_ReportError to report error and UTL_ProcessErrorLog to process and
//    print error.  The error is automatically processed when it's a fatal or
//    dialog at data entry time.  Other error is stored into the log until asked
//    to process.  However, at run time, the error is automatically processed
//    every time it's reported.
//    Function API is declared here at the bottom of this file and also in
//    UTLErrorHandlerSA.hxx.
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/09/12       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/UTLErrorHandler.cxx
//
////////////////////////////////////////////////////////////////////////////////

#pragma once 
// IMPORT -- STANDARD LIBRARIES ************************************************
#include <UnisonInclude.h>
#include <vector>
// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <UTLErrorHandlerSA.hxx>
#include <dev/UnisonErrors.h>
#include <condition_variable>

class utl_PinSRec;
class BaseSymbol;
class EVO_Flow;
class EVO_SubFlow;
class EVO_FlowNode;
class EVO_Test;


// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
// This structure holds a value and the corresponding description.

//------------------------------------------------------------------------------

class UTL_ProgramContext
{
   public:
      UTL_ProgramContext();
      UTL_ProgramContext( const UTL_ProgramContext& the_context );
      UTL_ProgramContext& operator=( const UTL_ProgramContext& the_context );
      ~UTL_ProgramContext();

      void AppendSymbol( const BaseSymbol* the_symbol );
      const BaseSymbol* GetSymbol( int the_index ) const;
      const EVO_FlowNode* GetFlowNodeInstance() const;
      const EVO_Test*     GetTest() const;
      int                 GetBlockNumber() const;

      const UTL::ObjectSL& GetObjectSL() const { return my_objects; }
      
      bool        FindSymbol( UTL::Object the_obj ) const;
      std::string GetContextString() const;
      bool        Empty() const;
      static const char *GetObjectName(const BaseSymbol *obj);

   private:
      std::vector<const BaseSymbol*> my_symbols;
      UTL::ObjectSL                       my_objects;
      int                            my_flow;
      int                            my_subflow;
      int                            my_flownode;
      int                            my_test;
      int                            my_block;
};

//------------------------------------------------------------------------------
class UTL_ErrorInfo : public UTL_ErrorInfoBase
{
   public:
      // Creates an error record for messages originating form
      // tr_error_handler. Calls the RetrieveContext method to fill in the
      // remaining fields. In enVision the specified file name and line number
      // are used both as the user’s and internal file and line since enVision
      // cannot differentiate between these categories. In Unison the specified
      // file name and line number are saved in the corresponding internal
      // fields and the user’s file and line are figured out automatically if
      // in a user context. Otherwise they will be left unspecified.
      UTL_ErrorInfo( UTL_ERR_CODE code,
                     const char*  message,
                     statement_id statement,
                     const char*  file_name,
                     int          line_number );

      // Creates an error record with site (can be NO_SITES),
      // and value (UTL_VOID) information.  Calls the RetrieveContext method to
      // fill in the remaining fields.  The values array gets a single element
      // with an unspecified description.
      UTL_ErrorInfo( UTL_ERR_CODE        code,
                     const char*         message,
                     UTL::SITE                site,
                     const UTL::BasicVar&     value,
                     const char*         internal_file_name,
                     int                 internal_line_number );

      // In this version, the value argument is an Object instead of a BasicVar.
      UTL_ErrorInfo( UTL_ERR_CODE        code,
                     const char*         message,
                     const UTL::PinML&        pins,
                     UTL::SITE                site,
                     const UTL::Object&     value,
                     const char*         internal_file_name,
                     int                 internal_line_number );

      // Creates an error record with optional pin (UTL_VOID), site (NO_SITES),
      // and value (UTL_VOID) information.  Calls the RetrieveContext method to
      // fill in the remaining fields.  The values array gets a single element
      // with an unspecified description.
      UTL_ErrorInfo( UTL_ERR_CODE        code,
                     const char*         message,
                     const UTL::PinML&        pins,
                     UTL::SITE                site,
                     const UTL::BasicVar&     value,
                     const char*         internal_file_name,
                     int                 internal_line_number );

      // Creates an error record from a pin iterator with value (UTL_VOID)
      // information.  Calls the RetrieveContext method to fill in the remaining
      // fields.  This is intended for use with drivers where an error is
      // identified in a pin iteration and the utl_PinSRec structure is
      // accessible from the iterator. The values array gets a single element
      // with an unspecified description.
      UTL_ErrorInfo( UTL_ERR_CODE        code,
                     const char*         message,
                     const utl_PinSRec&  pin_rec,
                     const UTL::BasicVar&     value,
                     const char*         internal_file_name,
                     int                 internal_line_number );
      
      // Creates an error record against a hardware type with an optional value
      // (UTL_VOID) information.  Calls the RetrieveContext method to fill in
      // the remaining fields.  This is intended for use with drivers when
      // validating against hardware types.  The values array gets a single
      // element with an unspecified description.
      UTL_ErrorInfo( UTL_ERR_CODE        code,
                     const char*         message,
                     int                 hardware_type,
                     const UTL::BasicVar&     value,
                     const char*         internal_file_name,
                     int                 internal_line_number );

      // Creates an error record with site (can be NO_SITES),
      // and value (UTL_VOID) information.  Calls the RetrieveContext method to
      // fill in the remaining fields.
      UTL_ErrorInfo( UTL_ERR_CODE              code,
                     const char*               message,
                     UTL::SITE                      site,
                     const UTL_ErrorValueList& values,
                     const char*               internal_file_name,
                     int                       internal_line_number );

      // Creates an error record with optional pin (UTL_VOID), site (NO_SITES),
      // and value (UTL_VOID) information.  Calls the RetrieveContext method to
      // fill in the remaining fields.
      UTL_ErrorInfo( UTL_ERR_CODE              code,
                     const char*               message,
                     const UTL::PinML&              pins,
                     UTL::SITE                      site,
                     const UTL_ErrorValueList& values,
                     const char*               internal_file_name,
                     int                       internal_line_number );

      // Creates an error record from a pin iterator with value (UTL_VOID)
      // information.  Calls the RetrieveContext method to fill in the remaining
      // fields.  This is intended for use with drivers where an error is
      // identified in a pin iteration and the utl_PinSRec structure is
      // accessible from the iterator.
      UTL_ErrorInfo( UTL_ERR_CODE              code,
                     const char*               message,
                     const utl_PinSRec&        pin_rec,
                     const UTL_ErrorValueList& values,
                     const char*               internal_file_name,
                     int                       internal_line_number );
      
      // Creates an error record against a hardware type with an optional value
      // (UTL_VOID) information.  Calls the RetrieveContext method to fill in
      // the remaining fields.  This is intended for use with drivers when
      // validating against hardware types.
      UTL_ErrorInfo( UTL_ERR_CODE              code,
                     const char*               message,
                     int                       hardware_type,
                     const UTL_ErrorValueList& values,
                     const char*               internal_file_name,
                     int                       internal_line_number );

      UTL_ErrorInfo();
      UTL_ErrorInfo( const UTL_ErrorInfo& err );
      UTL_ErrorInfo& operator=( const UTL_ErrorInfo& err );

      virtual ~UTL_ErrorInfo();

      // Returns a list of objects representing the program contexts.
      const UTL::ObjectSL& GetProgramContext() const { return ProgramContextList.GetObjectSL(); }
      const UTL_ProgramContext& GetProgramContextList() const { return ProgramContextList; }

      // Return the pin information.  UTL_VOID if unknown.
      const UTL::PinML& GetPins() const { return Pins; }

      // Return the site information.  NO_SITES if unknown.
      UTL::SITE GetSite() const { return Site; }

      // A tester resource identifier if applicable. UTL_NULL_RESOURCE if
      // unknown.
      int GetResource() const { return Resource; }

      // A hardware type identifier if applicable. UTL_INVALID_HARDWARE_TYPE if
      // unknown.
      int GetHardwareType() const { return HardwareType; }

      // The offecding values and constraints if applicable.  The length of the
      // vector will be zero otherwise.
      const UTL_ErrorValueList& GetValues() const { return Values; }

      // Modifies the pin information. UTL_VOID if pins are unknown.
      // NO_SITES if site is unknown. It updates the resource accordingly.
      void SetPinInfo( const UTL::PinML& pins, UTL::SITE site );
      void SetSite( UTL::SITE site );


      // Produces a multi-line message for display purposes.
      virtual std::string GetDisplayMessageString() const;

      // Produces a multi-line message for logging into a file.
      virtual std::string GetLogMessageString( bool unittest = true ) const;

      // Produces a multi-line message for Extended Validaton.
      virtual std::string GetExtValidationMessageString( bool unittest = true ) const;

      // no context here, so no test method either.  Do nothing here.
      virtual void ExecuteTestMethodErrorHandler();

      // Specifically check whether there's a test object in the context.
      virtual bool HasTestMethodContext() const;

      // Return true if it's not the base class.
      virtual bool HasContext() const { return true; }

      // this check the error context against the iterator context.  return true
      // if the error context is a superset of the iterator context.  Nothing to
      // pass in.  The iterator context is obtained thru a static function of
      // the iterator class.
      virtual bool ContainContext() const;

   protected:
      virtual void SetProgramContext();

   private:
      // A list of objects representing the program context - flow, subflow,
      // flownode, test, block id, etc.  Including ObjectSL
      UTL_ProgramContext ProgramContextList;

      UTL::PinML            Pins;    // Pin information.  UTL_VOID if unknown.

      UTL::SITE             Site;    // Site information.  NO_SITES if unknown.

      // A tester resource identifier if applicable. UTL_NULL_RESOURCE if
      // unknown.
      int  Resource;

      // A hardware type identifier if applicable. UTL_INVALID_HARDWARE_TYPE if
      // unknown.
      int  HardwareType;

      // The offending values and constraints if applicable.  The length of the
      // vector will be zero otherwise.
      UTL_ErrorValueList Values;
};

//------------------------------------------------------------------------------
class UTL_ErrorLogIter
{
   public:
      // Instantiates an iterator to go through the error log entries of a given
      // context, i.e. the iterator will show an error if the ProgramContext of
      // the error is a superset of the given context. The context must have
      // been specified previously with SetContext.
      UTL_ErrorLogIter();
      ~UTL_ErrorLogIter();

      // Passes the iterator context. It will be copied into the corresponding
      // member variable.
      static void SetContext( const UTL::ObjectSL* context );
      static UTL::ObjectSL* GetContext() { return Context; }

      // Rewinds the iterator to the beginning of the log.
      void Start();

      // Tests if the iterator points beyond the end of the log. Note that if
      // the log size changes during the iteration, this method will continue to
      // be accurate.
      bool End() const;

      // Returns a pointer to the information of the current error or NULL if
      // the iterator points outside of the log.
      UTL_ErrorInfoBase* operator*() const;

      // Pre-increment - increments the iterator and return it back.
      UTL_ErrorLogIter& operator++();

      // Post-increment - returns the iterator and increments it afterwards.
      UTL_ErrorLogIter& operator++( int );

      // Pre-decrement - decrements the iterator and return it back.
      UTL_ErrorLogIter& operator--();

      // Post-decrement - decrements the iterator and decrements it afterwards.
      UTL_ErrorLogIter& operator--( int );

      // Deletes the current error from the error log.  Leaves the iterator
      // pointing to the next one, which may be beyond the end of the log.
      void Delete();

      // Inserts a new error to the log right before the current index.  Will be
      // ignored if the iterator does not point to a valid error log element.
      void Insert( const UTL_ErrorInfoBase* error );

   private:
      int Index;

      static UTL::ObjectSL* Context;
};
   
 template <class T>
     T* UTL_FaultIfNull (T* myPointer, const char *file, int line) {
     if (myPointer == NULL)
         UTL_ReportError ( UTL_ERR_INTERNAL, "Internal error: null pointer", NULL, file, line);
     return myPointer;
 }
//------------------------------------------------------------------------------

namespace LTXC
{
    // This class sets a flag while the exec thread is hung waiting on a response to an error message
    class WaitingOnErrorResponse
    {
    public:
        WaitingOnErrorResponse();
        ~WaitingOnErrorResponse();
        // true if we are waiting on an error response
        static bool isWaiting();
        // wait for flag to be cleared with optional timeout
        static void wait(const std::chrono::seconds& timeout = std::chrono::seconds::zero());
    private:
        static std::mutex                  s_mtx;      // mutex for flag
        static std::condition_variable     s_condVar;  // condition variable for waiting on flag
        static bool s_waitingOnErrorResponse;          // flag which indicates that we are waiting on an error
    };
}

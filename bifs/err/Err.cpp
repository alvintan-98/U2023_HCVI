// ****************************** Unison ***************************************
// Err.cpp
// Source for err functions
// ****************************** Unison ***************************************

#include <contextStack.hxx>
#include <VarSupport.h> // This picks up UnisonInclude.h
#include <UTLErrorHandler.hxx>
#include <RunTimeData.hxx>
#include <UTL_UTest.h>

using namespace UTL;

namespace UTL {
  UTL_ERR ERR; // useless since all methods are static be still define for completeness
}

UTL_ERR_CODE Get_UTL_ERR_CODE( ERR_CODE the_code )
{
   switch( the_code )
   {
      case ERR_RECURSIVE_ERROR_HANDLER: return UTL_ERR_RECURSIVE_ERROR_HANDLER;
      case ERR_INTERNAL:                return UTL_ERR_INTERNAL;
      case ERR_GENERIC_ADVISORY:        return UTL_ERR_GENERIC_ADVISORY;
      case ERR_GENERIC_WARNING:         return UTL_ERR_GENERIC_WARNING;
      case ERR_GENERIC_CRITICAL:        return UTL_ERR_GENERIC_CRITICAL;
      case ERR_XLEGACY_CRITICAL:        return UTL_ERR_XLEGACY_CRITICAL;
      case ERR_GENERIC_YES_NO_DIALOG:   return UTL_ERR_GENERIC_YES_NO_DIALOG;
      case ERR_INVALID_PIN:             return UTL_ERR_INVALID_PIN;
      case ERR_INVALID_SITE:            return UTL_ERR_INVALID_SITE;
      case ERR_INVALID_PARAMETER:       return UTL_ERR_INVALID_PARAMETER;
      case ERR_INVALID_OBJECT:          return UTL_ERR_INVALID_OBJECT;
      case ERR_INVALID_CONTEXT:         return UTL_ERR_INVALID_CONTEXT;
      case ERR_INVALID_NAME:            return UTL_ERR_INVALID_NAME;
      case ERR_INVALID_SETUP:           return UTL_ERR_INVALID_SETUP;
      case ERR_PARAMETER_OUT_OF_RANGE:  return UTL_ERR_PARAMETER_OUT_OF_RANGE;
      case ERR_OBJECT_NOT_FOUND:        return UTL_ERR_OBJECT_NOT_FOUND;
      case ERR_TYPE_MISMATCH:           return UTL_ERR_TYPE_MISMATCH;
      case ERR_TYPE_CHANGE:             return UTL_ERR_TYPE_CHANGE;
      case ERR_DELETE_NOT_ALLOWED:      return UTL_ERR_DELETE_NOT_ALLOWED;
      case ERR_CHANGE_NOT_ALLOWED:      return UTL_ERR_CHANGE_NOT_ALLOWED;
      case ERR_RESOURCE_UNAVAILABLE:    return UTL_ERR_RESOURCE_UNAVAILABLE;
      case ERR_INSUFFICIENT_DATA:       return UTL_ERR_INSUFFICIENT_DATA;
      case ERR_INSUFFICIENT_CRITICAL_MEMORY: return UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY;
      case ERR_INSUFFICIENT_FATAL_MEMORY:    return UTL_ERR_INSUFFICIENT_FATAL_MEMORY;
      case ERR_GENERIC_OK_DIALOG:       return UTL_ERR_GENERIC_OK_DIALOG;
      default: break;
   }
   return UTL_ERR_GENERIC_ADVISORY;
}

ERR_CODE Get_ERR_CODE( UTL_ERR_CODE the_code )
{
   switch( the_code )
   {
      case UTL_ERR_RECURSIVE_ERROR_HANDLER: return ERR_RECURSIVE_ERROR_HANDLER;
      case UTL_ERR_INTERNAL:                return ERR_INTERNAL;
      case UTL_ERR_GENERIC_ADVISORY:        return ERR_GENERIC_ADVISORY;
      case UTL_ERR_GENERIC_WARNING:         return ERR_GENERIC_WARNING;
      case UTL_ERR_GENERIC_CRITICAL:        return ERR_GENERIC_CRITICAL;
      case UTL_ERR_XLEGACY_CRITICAL:        return ERR_XLEGACY_CRITICAL;
      case UTL_ERR_GENERIC_YES_NO_DIALOG:   return ERR_GENERIC_YES_NO_DIALOG;
      case UTL_ERR_INVALID_PIN:             return ERR_INVALID_PIN;
      case UTL_ERR_INVALID_SITE:            return ERR_INVALID_SITE;
      case UTL_ERR_INVALID_PARAMETER:       return ERR_INVALID_PARAMETER;
      case UTL_ERR_INVALID_OBJECT:          return ERR_INVALID_OBJECT;
      case UTL_ERR_INVALID_CONTEXT:         return ERR_INVALID_CONTEXT;
      case UTL_ERR_INVALID_NAME:            return ERR_INVALID_NAME;
      case UTL_ERR_INVALID_SETUP:           return ERR_INVALID_SETUP;
      case UTL_ERR_PARAMETER_OUT_OF_RANGE:  return ERR_PARAMETER_OUT_OF_RANGE;
      case UTL_ERR_OBJECT_NOT_FOUND:        return ERR_OBJECT_NOT_FOUND;
      case UTL_ERR_TYPE_MISMATCH:           return ERR_TYPE_MISMATCH;
      case UTL_ERR_TYPE_CHANGE:             return ERR_TYPE_CHANGE;
      case UTL_ERR_DELETE_NOT_ALLOWED:      return ERR_DELETE_NOT_ALLOWED;
      case UTL_ERR_CHANGE_NOT_ALLOWED:      return ERR_CHANGE_NOT_ALLOWED;
      case UTL_ERR_RESOURCE_UNAVAILABLE:    return ERR_RESOURCE_UNAVAILABLE;
      case UTL_ERR_INSUFFICIENT_DATA:       return ERR_INSUFFICIENT_DATA;
      case UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY: return ERR_INSUFFICIENT_CRITICAL_MEMORY;
      case UTL_ERR_INSUFFICIENT_FATAL_MEMORY:    return ERR_INSUFFICIENT_FATAL_MEMORY;
      case UTL_ERR_GENERIC_OK_DIALOG:       return ERR_GENERIC_OK_DIALOG;
      default: break;
   }
   return ERR_GENERIC_ADVISORY;
}

ERR_SEVERITY Get_ERR_SEVERITY( UTL_ERR_SEVERITY the_sev )
{
   switch( the_sev )
   {
      case UTL_ERR_ADVISORY:      return UTL::ERR_ADVISORY;
      case UTL_ERR_WARNING:       return ERR_WARNING;
      case UTL_ERR_CRITICAL:      return ERR_CRITICAL;
      case UTL_ERR_FATAL:         return UTL::ERR_FATAL;
      case UTL_ERR_DIALOG_YES_NO: return ERR_DIALOG_YES_NO;
      case UTL_ERR_DIALOG_OK:     return ERR_DIALOG_OK;
      default: break;
   }
   return UTL::ERR_ADVISORY;
}

UTL_ERR_SEVERITY Get_UTL_ERR_SEVERITY( ERR_SEVERITY the_sev )
{
   switch( the_sev )
   {
      case UTL::ERR_ADVISORY:      return UTL_ERR_ADVISORY;
      case ERR_WARNING:       return UTL_ERR_WARNING;
      case ERR_CRITICAL:      return UTL_ERR_CRITICAL;
      case UTL::ERR_FATAL:         return UTL_ERR_FATAL;
      case ERR_DIALOG_YES_NO: return UTL_ERR_DIALOG_YES_NO;
      case ERR_DIALOG_OK:     return UTL_ERR_DIALOG_OK;
      default: break;
   }
   return UTL_ERR_ADVISORY;
}

ERR_DIALOG_ANSWER Get_ERR_DIALOG_ANSWER( UTL_ERR_DIALOG_ANSWER the_ans )
{
   switch( the_ans )
   {
      case UTL_ERR_DIALOG_ANSWER_YES:   return ERR_DIALOG_ANSWER_YES;
      case UTL_ERR_DIALOG_ANSWER_NO:    return ERR_DIALOG_ANSWER_NO;
      case UTL_ERR_DIALOG_ANSWER_RESET: return ERR_DIALOG_ANSWER_RESET;
      default: break;
   }
   return ERR_DIALOG_ANSWER_INVALID;
}


//------------------------------------------------------------------------------
ErrDialogAnswerS UTL_ERR::ReportError( const ErrCodeS& Code,
                           const StringS&  Message,
                           const BasicVar& Value,
                           const SITE&     Site,
                           const PinML&    Pins )
{
   UTL_ERR_CODE code = Get_UTL_ERR_CODE( Code );

   // for tool to show the failed parameter if Value is a test method parameter
   UUT_Block *block = ev_RunTime.GetActiveTestBlock();
   if (block)
     block->SetParamCheckFail(Value);

   return Get_ERR_DIALOG_ANSWER(UTL_ReportError( code, Message, Pins, Site, Value, "", 0 ));
}

ErrDialogAnswerS UTL_ERR::ReportError( const ErrCodeS& Code,
                           const StringS&  Message,
                           const BasicVar& ArrayOfValue,
                           const IntS& RowIndex,
                           const SITE&     Site,
                           const PinML&    Pins )
{
   UTL_ERR_CODE code = Get_UTL_ERR_CODE( Code );

   // for tool to show the failed parameter if Value is a test method parameter
   UUT_Block *block = ev_RunTime.GetActiveTestBlock();
   if (block)
     block->SetParamCheckFail(ArrayOfValue, RowIndex);

   BasicVar singleValue = ArrayOfValue;
   if (ArrayOfValue.GetType() == SV_ARRAY_OF)
   {
       ArrayOfBasicVar array = ArrayOfValue.GetArrayOfBasicVar();
       if (RowIndex >= 0 && RowIndex < array.GetSize())
           singleValue = array[(int)RowIndex];
   }
   return Get_ERR_DIALOG_ANSWER(UTL_ReportError( code, Message, Pins, Site, singleValue, "", 0 ));
}


ErrDialogAnswerS UTL_ERR::ReportError( const ErrCodeS& Code,
                           const StringS&  Message,
                           const Object&   Value,
                           const SITE&     Site,
                           const PinML&    Pins )
{
   UTL_ERR_CODE code = Get_UTL_ERR_CODE( Code );

   // for tool to show the failed parameter if Value is a test method parameter
   UUT_Block *block = ev_RunTime.GetActiveTestBlock();
   if (block)
     block->SetParamCheckFail(Value);

   return Get_ERR_DIALOG_ANSWER(UTL_ReportError( code, Message, Pins, Site, Value, "", 0 ));
}


// void UTL_ERR::ReportError( const ErrCodeS&         Code,
//                            const StringS&          Message,
//                            const ERRValueStructSL& Values,
//                            const SITE&             Site,
//                            const PinML&            Pins )
// {
//    UTL_ERR_CODE code = Get_UTL_ERR_CODE( Code );

// }


void UTL_ERR::InstallErrorHandler (void (*Handler)() )
{
   UTL_InstallErrorHandler( Handler );
}

void UTL_ERR::UninstallErrorHandler ()
{
   UTL_UninstallErrorHandler();
}

//------------------------------------------------------------------------------
ErrLogIter::ErrLogIter()
   : i_ptr( NULL )
{}

ErrLogIter::~ErrLogIter()
{
   if( i_ptr != NULL )
   {
      delete i_ptr;
      i_ptr = NULL;
   }
}

void ErrLogIter::Start()
{
   ObjectSL objs;
   ContextStackIterator iter;
   for( BaseSymbol* node = iter.startLoop(); node; node = iter.nextEntry() )
   {
      const char* name = UTL_ProgramContext::GetObjectName(node);
      Object obj  = ( name && name[0] ? Object::Find( name ) : UTL_VOID );
      if( obj.Valid() )
         objs.PushBack( obj );
   }
   // SetContext will copy the ObjectSL, so a local was fine.
   UTL_ErrorLogIter::SetContext( &objs );
   if( i_ptr != NULL )
   {
      delete i_ptr;
      i_ptr = NULL;
   }
   i_ptr = new UTL_ErrorLogIter();

   if( i_ptr )
      i_ptr->Start();
}

bool ErrLogIter::End() const
{
   if( i_ptr )
      return i_ptr->End();
   return true;
}

void ErrLogIter::Delete()
{
   if( !End() )
      i_ptr->Delete();
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to delete an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
}

void ErrLogIter::InsertError( const ErrCodeS& Code,
                              const StringS&  Message,
                              const BasicVar& Value,
                              const SITE&     Site,
                              const PinML&    Pins )
{
   UTL_ERR_CODE     code = Get_UTL_ERR_CODE( Code );
   UTL_ERR_SEVERITY sev  = UTL_ErrorInfoBase::ObtainSeverity( code );
   if( !End() )
   {
      UTL_ErrorInfo* err = new UTL_ErrorInfo( code, (const char*)Message,
                                              Pins, Site, Value, __FILE__,
                                              __LINE__ );
      i_ptr->Insert( err );
   }
   else if( sev == UTL_ERR_FATAL )
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to insert a fatal error record.",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   else if( sev == UTL_ERR_DIALOG_YES_NO )
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to insert a dialog error record.",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to insert an error record before an invalid iterator",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
}

// void ErrLogIter::InsertError( const ErrCodeS& Code,
//                               const StringS&  Message,
//                               const ERRValueStructSL& Value,
//                               const SITE&     Site,
//                               const PinML&    Pins )
// {}

time_t ErrLogIter::GetTime() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         return err->GetTime();
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return time( NULL );
}

ObjectSL ErrLogIter::GetProgramContext() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err && err->HasContext() )
         return ( (UTL_ErrorInfo*)err )->GetProgramContext();
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return UTL_VOID;
}

StringS ErrLogIter::GetStatementName() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         return StringS( err->GetStatementName() );
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return UTL_VOID;
}

StringS ErrLogIter::GetFileName() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         return err->GetFileName();
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return UTL_VOID;
}

IntS ErrLogIter::GetLineNumber() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         return err->GetLineNumber();
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return UTL_VOID;
}

ErrSeverityS ErrLogIter::GetSeverity() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         return Get_ERR_SEVERITY( err->GetSeverity() );
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return ERR_ADVISORY;
}

ErrCodeS ErrLogIter::GetCode() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         return Get_ERR_CODE( err->GetCode() );
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return ERR_GENERIC_ADVISORY;
}

StringS ErrLogIter::GetMessage() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         return StringS( err->GetMessage() );
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return UTL_VOID;
}

PinML ErrLogIter::GetPins() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err && err->HasContext() )
         return ( (UTL_ErrorInfo*)err )->GetPins();
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return UTL_VOID;
}

SITE ErrLogIter::GetSite() const
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err && err->HasContext() )
         return ( (UTL_ErrorInfo*)err )->GetSite();
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
   return NO_SITES;
}

// ERRValueStructSL ErrLogIter::GetValues() const{}

void ErrLogIter::SetCode( ErrCodeS code )
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         err->SetCode( Get_UTL_ERR_CODE( code ));
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
}

void ErrLogIter::SetSeverity( ErrSeverityS severity )
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         err->SetSeverity( Get_UTL_ERR_SEVERITY( severity ));
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
}

void ErrLogIter::SetMessage( const StringS& message )
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err )
         err->SetMessage( (const char*)message );
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
}

void ErrLogIter::SetPins( const PinML& pins )
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err && err->HasContext() )
         ( (UTL_ErrorInfo*)err )->SetPinInfo( pins, NO_SITES );
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
}

void ErrLogIter::SetSite( SITE site )
{
   if( !End() )
   {
      UTL_ErrorInfoBase* err = *( *i_ptr );
      if( err && err->HasContext() )
         ( (UTL_ErrorInfo*)err )->SetSite( site );
   }
   else
      UTL_ReportError( UTL_ERR_RECURSIVE_ERROR_HANDLER,
                       "Attempt to access an error record beyond the end of the log",
                       NO_SITES, UTL_VOID, __FILE__, __LINE__ );
}

// void ErrLogIter::SetValues( const ERRValueStructSL& values ){}

ErrLogIter& ErrLogIter::operator++()
{
   if( i_ptr )
      (*i_ptr)++;
   return *this;
}

ErrLogIter& ErrLogIter::operator++( int )
{
   ++(*this);
   return *this;
}

ErrLogIter& ErrLogIter::operator--()
{
   if( i_ptr )
      (*i_ptr)--;
   return *this;
}

ErrLogIter& ErrLogIter::operator--( int )
{
   --(*this);
   return *this;
}



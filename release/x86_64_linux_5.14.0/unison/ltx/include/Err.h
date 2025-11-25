// Container class for the err bifs.

#pragma once

#include "UnisonDriversCommon.h"

class UTL_ErrorLogIter;
namespace UTL
{



//  ERR_CODE and ERR_SEVERITY moved to /vobs/idrivers/include/user/UnisonDriversCommon.h
    enum ERR_DIALOG_ANSWER 
    {
	ERR_DIALOG_ANSWER_NO,      /* The dialog has been answered with "No". */
	ERR_DIALOG_ANSWER_YES,     /* The dialog has been answered with "Yes". */
	ERR_DIALOG_ANSWER_RESET,   /* The dialog has been answered with "Reset" and the program will be terminated. */
	ERR_DIALOG_ANSWER_INVALID  /* No dialog has occurred. */
    };
    typedef EnumS<ERR_DIALOG_ANSWER> ErrDialogAnswerS;
    struct ERR_VALUE_STRUCT
    {
	StringS  Description; /* Value Description */
	BasicVar Value;       /* Value */
    };
//    typedef StructSL<ERR_VALUE_STRUCT> ERRValueStructSL;
   
    class UTL_ERR
    {
        public:


            static ErrDialogAnswerS ReportError( const ErrCodeS& Code,
                                     const StringS&  Message,
                                     const BasicVar& Value,
                                     const SITE&     Site,
                                     const PinML&    Pins );

            static ErrDialogAnswerS ReportError( const ErrCodeS& Code,
                                     const StringS&  Message,
                                     const BasicVar& ArrayOfValue,
                                     const IntS& ArrayOfRowIndex,
                                     const SITE&     Site,
                                     const PinML&    Pins );

            static ErrDialogAnswerS ReportError( const ErrCodeS& Code,
                                     const StringS&  Message,
                                     const Object&   Value,
                                     const SITE&     Site,
                                     const PinML&    Pins );


           static void    InstallErrorHandler ( void (*Handler)() );


            static void    UninstallErrorHandler ();
    };
    extern UTL_ERR ERR; /* Instantiated class for "ERR.*" built-in error handling functions */

    class ErrLogIter
    {


        public:

            ErrLogIter();
            ~ErrLogIter();


            void Start();

            bool End() const;


            void Delete();

            void InsertError( const ErrCodeS& Code,
                              const StringS&  Message,
                              const BasicVar& Value,
                              const SITE&     Site,
                              const PinML&    Pins );
//             void InsertError( const ErrCodeS& Code,
//                               const StringS&  Message,
//                               const ERRValueStructSL& Value,
//                               const SITE&     Site,
//                               const PinML&    Pins );


            time_t           GetTime() const;

            ObjectSL         GetProgramContext() const;

            StringS          GetStatementName() const;

            StringS          GetFileName() const;

            IntS             GetLineNumber() const;

            ErrSeverityS     GetSeverity() const;

            ErrCodeS         GetCode() const;

            StringS          GetMessage() const;

            PinML            GetPins() const;

            SITE             GetSite() const;
            #ifdef GetValues_Uncommented 

            #endif
//            ERRValueStructSL GetValues() const;


            void SetCode( ErrCodeS code );

            void SetSeverity( ErrSeverityS severity );

            void SetMessage( const StringS& message );

            void SetPins( const PinML& pins );

            void SetSite( SITE site );
            #ifdef SetValues_Uncommented

#endif
//            void SetValues( const ERRValueStructSL& values );

            ErrLogIter& operator++();
	    ErrLogIter& operator++( int );
            ErrLogIter& operator--();
            ErrLogIter& operator--( int );

        private:
            UTL_ErrorLogIter* i_ptr;
    };
}


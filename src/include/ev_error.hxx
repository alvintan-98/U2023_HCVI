#ifndef EV_ERROR_HXX
#define EV_ERROR_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module:ev_error.hxx 

        Created:Ivy Chow, March 4,1993 

 ***************************************************************************/

#include <tr_typedefs.h>

class EV_ErrorData {

    public:
       enum SEVERITY  {
           START_SEVERITY,
           C_NO_LOG,            /* do not save on file */
           C_ADVISORY,          /* display without ack */
           C_EVERROR,             /* wait continue is pushed */
           C_CONTINUE,          /* wait continue is pushed */
           C_YES_NO,            /* wait yes/no is pushed */
           C_SEVERE,             /* wait reset/continue is pushed */
           C_XSEVERE,            /* wait reset is pushed */
           C_FATAL,             /* wait ack is pushed */
           C_SILENT_FATAL,      /* Silently exit the process without showing */
	   C_FORCED_FATAL,      /* if used in errorTool, wait ack is pushed */
           END_SEVERITY
       };

       enum TYPE {
           START_TYPE,
           UNIX_INTERNAL,
           RPC_INTERNAL,
           EV_INTERNAL,
           X_INTERNAL,
           END_TYPE
       };

        const char *GetErrString() const;
        int   GetErrNo() const;
        const char *GetMsg() const;
        int GetCount() const;
        boolean GetOutputStatus() const;

    private:

        SEVERITY        SeverLevel;
        char *          Module;
        TYPE            ErrType;
        char *          ErrString; 
        int             ErrNo; 
        char *          file;
        int             line;
        char *          msg; 
        int             count; 
        boolean         out; 

        EV_ErrorData (SEVERITY, const char *, TYPE, const char *, int,
                  const char *, int, const char *,boolean);
        int Detach();
        ~EV_ErrorData();
        friend class EV_ErrorStatus;
        friend EV_ErrorData *ev_error_status_log (int tpa, const char *message,
             EV_ErrorData::SEVERITY, const char *mod, EV_ErrorData::TYPE, 
             const char *err_name,int err_no,const char *filename,int line_no,
             boolean output_status);
};             
        
class EV_ErrorStatus  {
    
    public:

       enum BITS {
           FIRST_TC =   0x1,
           OTHER_TC =   0x2,
           FIRST_TPA0 = 0x4,
           OTHER_TPA0 = 0x8,
           FIRST_TPA1 = 0x10,
           OTHER_TPA1 = 0x20
       };
 
       enum HINT {
           DEFAULT,
           SEVER_ONLY,
           SUGGEST_RETURN,
           SUGGEST_OUTPUT,
           FORCE_RETURN,
           FORCE_OUTPUT
       }; 
           
       EV_ErrorStatus();
       EV_ErrorStatus(HINT);
       int GetErrorBits() const;
       HINT GetHint() const;
       void SetHint(HINT);
       boolean IsFirstTCSet() const;
       boolean IsOtherTCSet() const;
       boolean IsFirstTPASet(int tpa) const;
       boolean IsOtherTPASet(int tpa) const;
       EV_ErrorData *GetErrorData(BITS) const;
       EV_ErrorData *GetFirstTC() const;
       EV_ErrorData *GetOtherTC() const;
       EV_ErrorData *GetFirstTPA(int tpa) const;
       EV_ErrorData *GetOtherTPA(int tpa) const;
       void ResetError();
       EV_ErrorStatus *GetPrevious();
       EV_ErrorStatus *GetNext();
       void SetPrevious(EV_ErrorStatus *);
       void SetNext(EV_ErrorStatus *);
       
       ~EV_ErrorStatus();

    private:

       int   error_bits;
       HINT  hint;
       EV_ErrorData *FirstTC;
       EV_ErrorData *OtherTC;
       // WARNING: hard coded for 2 tpas
       EV_ErrorData *FirstTPA[2];
       EV_ErrorData *OtherTPA[2];
       EV_ErrorStatus *next;
       EV_ErrorStatus *prev;
             
// SPR LTXun13457 [dls]
    friend EV_ErrorStatus::HINT ev_set_error_hint( EV_ErrorStatus::HINT thint );
// end SPR LTXun13457 [dls]
       friend EV_ErrorStatus::HINT ev_get_error_hint();
       friend EV_ErrorData *ev_error_status_log (int tpa, const char *message,
             EV_ErrorData::SEVERITY, const char *, EV_ErrorData::TYPE, 
             const char *,int,const char *,int,boolean);

};

// SPR LTXun13457 [dls]
EV_ErrorStatus::HINT ev_set_error_hint( EV_ErrorStatus::HINT thint = EV_ErrorStatus::DEFAULT );
// end SPR LTXun13457 [dl
EV_ErrorStatus::HINT ev_get_error_hint();

int ev_error_handler(EV_ErrorData::SEVERITY, const char *, 
             EV_ErrorData::TYPE, const char *,int,const char *,int, ...);

int ev_tpa_error_handler(int tpa, EV_ErrorData::SEVERITY, const char *, 
             EV_ErrorData::TYPE, const char *,int,const char *,int, ...);

void ev_error_status_logger (EV_ErrorData::SEVERITY, int,
             EV_ErrorData::TYPE, const char *,int,const char *,int, ...);

// A flag per production process
// It is a filter device for types of error which get reported 
// from Ev_Exec to production process.
// Question: How can I distinguish which error is what type?
/*
enum EV_ERROR_REPORT {
    EV_ALL_ERRORS,
    EV_TP_ERRORS,
    EV_TESTER_ERRORS,
    EV_TPA_ERRORS,
    EV_TESTHEAD_ERRORS
};

// A flag per test program, i.e. per Ev_Exec()
// This value will be sent to Ev_Exec from production process
enum EV_ERROR_ACTION {
    EV_ERROR_TOOL,
    EV_ERROR_CONTINUE,
    EV_ERROR_RESET
};    
*/

#endif

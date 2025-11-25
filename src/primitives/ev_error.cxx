/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module:ev_error.cxx 

        Created:Ivy Chow, March 4,1993 

 ***************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ev_error_list.hxx>

/*  Static member initialization for C++ 3.0   Neela */
EV_ErrorStatus* EV_ErrorList::head = NULL;
EV_ErrorStatus* EV_ErrorList::tail = NULL;
     
EV_ErrorData::EV_ErrorData (SEVERITY sev, const char *mod, TYPE type, 
                            const char *err_str, int err_no,
              const char *filename, int lineno, const char *message,
              boolean out_flag)
{
    SeverLevel = sev;
    if (mod != NULL  && mod[0] != '\0')  {
        Module = new char[strlen(mod) + 1];
        strcpy(Module,mod);
    }
//     else Module = empty_string;
    ErrType = TYPE(type);
    if (err_str != NULL && err_str[0] != '\0')  {
        ErrString = new char[strlen(err_str) + 1];
        strcpy(ErrString,err_str);
    }
//     else ErrString = empty_string;
    ErrNo = err_no;
    if (filename != NULL && filename[0] != '\0') {
        file = new char[strlen(filename) + 1];
        strcpy(file,filename);
    }
//     else file = empty_string;
    line = lineno;
    if (message != NULL && message[0] != '\0')  {
        msg = new char[strlen(message) + 1];
        strcpy(msg,message);
    }
//     else msg = empty_string;
    count = 0;
    out = out_flag; 
}
const char *
EV_ErrorData::GetMsg() const
{
   return msg ? msg : "";
}

int
EV_ErrorData::Detach()
{
    return --count;
}

EV_ErrorData::~EV_ErrorData()
{
   if (Module != NULL)// && Module != empty_string)
        delete[] Module;
   if (ErrString != NULL)// && ErrString != empty_string)
        delete[] ErrString;
   if (file != NULL)// && file != empty_string)
        delete[] file;
   if (msg != NULL)// && msg != empty_string)
        delete[] msg;
}

EV_ErrorStatus::EV_ErrorStatus()
{
    error_bits = 0;
    hint = DEFAULT;
    FirstTC = NULL;
    OtherTC = NULL;
    for (int ii = 0; ii < 2; ii++)  {
       FirstTPA[ii] = NULL;
       OtherTPA[ii] = NULL;
    }
    next = NULL;
    prev = NULL;
    if (EV_ErrorList::head == NULL && EV_ErrorList::tail == NULL) {
        EV_ErrorList::head = this;
        EV_ErrorList::tail = this;
    }
    else if (EV_ErrorList::head != NULL && EV_ErrorList::tail != NULL)  {
         hint = EV_ErrorList::tail->GetHint();  // inheritance
         if (EV_ErrorList::head == EV_ErrorList::tail)  {
              EV_ErrorList::tail = this;
              EV_ErrorList::head->next = this;
              prev = EV_ErrorList::head;
         }
         else {
              EV_ErrorList::tail->next = this;
              prev = EV_ErrorList::tail;
              EV_ErrorList::tail = this;
         }
    }
}

EV_ErrorStatus::EV_ErrorStatus(HINT hint_enum)
{
    error_bits = 0;
    hint = hint_enum;
    FirstTC = NULL;
    OtherTC = NULL;
    for (int ii = 0; ii < 2; ii++)  {
       FirstTPA[ii] = NULL;
       OtherTPA[ii] = NULL;
    }
    next = NULL;
    prev = NULL;
    if (EV_ErrorList::head == NULL && EV_ErrorList::tail == NULL) {
        EV_ErrorList::head = this;
        EV_ErrorList::tail = this;
    }
    else if (EV_ErrorList::head != NULL && EV_ErrorList::tail != NULL)  {
         if (EV_ErrorList::head == EV_ErrorList::tail)  {
              EV_ErrorList::tail = this;
              EV_ErrorList::head->next = this;
              prev = EV_ErrorList::head;
         }
         else {
              EV_ErrorList::tail->next = this;
              prev = EV_ErrorList::tail;
              EV_ErrorList::tail = this;
         }
    }
}

int 
EV_ErrorStatus::GetErrorBits() const
{
    return error_bits;
}

EV_ErrorStatus::HINT
EV_ErrorStatus::GetHint() const
{
    return hint;
}

void
EV_ErrorStatus::SetHint(EV_ErrorStatus::HINT h)
{
    hint = h;
}

boolean
EV_ErrorStatus::IsFirstTCSet() const
{
    return boolean(error_bits & FIRST_TC);
}

void
EV_ErrorStatus::ResetError()
{
    int kk;
    error_bits = 0;
    if (FirstTC != NULL)  {
       kk = FirstTC->Detach();
       if (kk <=0) delete FirstTC;
       FirstTC = NULL;
    }
    if (OtherTC != NULL)   {
       kk = OtherTC->Detach();
       if (kk <=0) delete OtherTC;
       OtherTC = NULL;
    }
    // WARNING: hard coded for 2 tpas
    for (int ii = 0; ii < 2; ii++)  {
        if (FirstTPA[ii] != NULL) {
            kk = FirstTPA[ii]->Detach();
            if (kk <= 0) delete FirstTPA[ii];
            FirstTPA[ii] = NULL;
        }
        if (OtherTPA[ii] != NULL)  {
            kk = OtherTPA[ii]->Detach();
            if (kk <= 0) delete OtherTPA[ii];
            OtherTPA[ii] = NULL;
        }
    }
}

EV_ErrorData *
EV_ErrorStatus::GetErrorData(BITS bit_set) const
{
    if (error_bits & bit_set) {
        switch (bit_set)  {
        case FIRST_TC:
            return FirstTC;
        case OTHER_TC:
            return OtherTC;
        case FIRST_TPA0:
            return FirstTPA[0];
        case OTHER_TPA0:
            return OtherTPA[0];
        case FIRST_TPA1:
            return FirstTPA[1];
        case OTHER_TPA1:
            return OtherTPA[1];
        }
    }
    else return NULL;  
    return NULL;
}

EV_ErrorData *
EV_ErrorStatus::GetFirstTC() const
{
    if (error_bits & FIRST_TC) return FirstTC;
    else return NULL;
}

EV_ErrorStatus::~EV_ErrorStatus()
{
    int kk;
    if (FirstTC != NULL)  {
        kk = FirstTC->Detach();
        if (kk <= 0) delete FirstTC;
    }
    if (OtherTC != NULL) {
        kk = OtherTC->Detach();
        if (kk <= 0) delete OtherTC;
    }
    for (int ii = 0; ii < 2; ii++)  {
        if (FirstTPA[ii] != NULL) {
            kk = FirstTPA[ii]->Detach();
            if (kk <= 0) delete FirstTPA[ii];
        }
        if (OtherTPA[ii] != NULL)  {
            kk = OtherTPA[ii]->Detach();
            if (kk <= 0) delete OtherTPA[ii];
        }
    }
    EV_ErrorStatus *previous = prev;
    EV_ErrorStatus *next_rec = next;
    if (prev != NULL && next != NULL)  {
        previous->next = next;
        next_rec->prev = prev;
    }
    else if (prev == NULL && next != NULL) {
        EV_ErrorList::head = next;
        next->prev = NULL;
    }
    else if (prev != NULL && next == NULL) {
        EV_ErrorList::tail = prev;
        prev->next = NULL;
    } 
    else {
        EV_ErrorList::head = NULL;
        EV_ErrorList::tail = NULL;
    }
}


EV_ErrorList::EV_ErrorList()
{
}

EV_ErrorList::~EV_ErrorList()
{
}


EV_ErrorData *
ev_error_status_log(int tpa,const char *message,EV_ErrorData::SEVERITY sev,
              const char *mod, EV_ErrorData::TYPE type, const char *string,
              int err_no, const char *filename,int lineno,boolean out_flag)
{
    if (EV_ErrorList::head == NULL) return NULL;
    EV_ErrorData *new_error = new EV_ErrorData(sev,mod,type,string,err_no,
                              filename,lineno,message,out_flag);
    if (new_error == NULL) {
        fprintf(stderr,"New EV_ErrorData failed\n");
        perror("new");
        exit(1);
    }
    EV_ErrorStatus *p = EV_ErrorList::head;
    while (p != NULL)  {
        if ((tpa == -1) && (p->error_bits & EV_ErrorStatus::OTHER_TC)) {
            // If first tc is set
            if (p->OtherTC != NULL) {
               int kk = p->OtherTC->Detach();
               if (kk <= 0) delete p->OtherTC;
            }
            p->OtherTC = new_error;
            p->error_bits |= EV_ErrorStatus::OTHER_TC;
            new_error->count++;
        }
        else if ((tpa == -1) && !(p->error_bits & EV_ErrorStatus::FIRST_TC)) {
            // If first tc is not set
            if (p->FirstTC != NULL)  {
               int kk = p->FirstTC->Detach();
               if (kk <= 0) delete p->FirstTC;
            }
            p->FirstTC = new_error;
            p->error_bits |= EV_ErrorStatus::FIRST_TC;
            new_error->count++;
        }
        else if ((tpa == 0) && (p->error_bits & EV_ErrorStatus::OTHER_TPA0)) {
            // If first tpa0 is set
            if (p->OtherTPA[0] != NULL) {
                int kk = p->OtherTPA[0]->Detach();
                if (kk <= 0) delete p->OtherTPA[0];
            }
            p->OtherTPA[0] = new_error;
            p->error_bits |= EV_ErrorStatus::OTHER_TPA0;
            new_error->count++;
        }
        else if ((tpa == 0) && !(p->error_bits & EV_ErrorStatus::FIRST_TPA0)) {
            // If first tpa0 is not set
            if (p->FirstTPA[0] != NULL) {
                int kk = p->FirstTPA[0]->Detach();
                if (kk <= 0) delete p->FirstTPA[0];
            }
            p->FirstTPA[0] = new_error;
            p->error_bits |= EV_ErrorStatus::FIRST_TPA0;
            new_error->count++;
        }
        else if ((tpa == 1) && (p->error_bits & EV_ErrorStatus::OTHER_TPA1)) {
            // If first tpa1 is set
            if (p->OtherTPA[1] != NULL)  {
                int kk = p->OtherTPA[1]->Detach();
                if (kk <= 0) delete p->OtherTPA[1];
            }
            p->OtherTPA[1] = new_error;
            p->error_bits |= EV_ErrorStatus::OTHER_TPA1;
            new_error->count++;
        }
        else if ((tpa == 1) && !(p->error_bits & EV_ErrorStatus::FIRST_TPA1)) {
            // If first tpa1 is not set
            if (p->FirstTPA[1] != NULL) {
                int kk = p->FirstTPA[1]->Detach();
                if (kk <= 0) delete p->FirstTPA[1];
            }
            p->FirstTPA[1] = new_error;
            p->error_bits |= EV_ErrorStatus::FIRST_TPA1;
            new_error->count++;
        }
        p = p->next;      
    }
    return new_error;
}

/////////////////////////////////////////////////////////////////////////////
// This routine walk through the ev_error_list to determine whether to output
// a error message.
/////////////////////////////////////////////////////////////////////////////
// SPR LTXun13457 [dls]
EV_ErrorStatus::HINT
ev_set_error_hint( EV_ErrorStatus::HINT thint )
{
    EV_ErrorStatus *statusP = EV_ErrorList::head;
    // Is ErrorStatus allocated?
    if( statusP == NULL )	// No
	statusP = new EV_ErrorStatus;
    if( statusP == NULL )	// Allocation error?
	return EV_ErrorStatus::DEFAULT;	// Yes
    statusP->SetHint(thint);	// Set requested hint
    // Initialize linked list
    EV_ErrorList::head = statusP;
    EV_ErrorList::tail = statusP;
    statusP->next = NULL;

    return statusP->GetHint();	// Return with same 
}
// end SPR LTXun13457 [dls]

EV_ErrorStatus::HINT
ev_get_error_hint()
{
    EV_ErrorStatus::HINT hint = EV_ErrorStatus::DEFAULT;
    if (EV_ErrorList::head == NULL) return hint;
    EV_ErrorStatus *p = EV_ErrorList::head;
    EV_ErrorStatus::HINT new_hint;
    while (p != NULL)  {
        new_hint = p->GetHint();
        switch (new_hint) {
        case EV_ErrorStatus::SEVER_ONLY:
            if (hint < EV_ErrorStatus::SEVER_ONLY) 
                   hint = EV_ErrorStatus::SEVER_ONLY;
            break;
        case EV_ErrorStatus::SUGGEST_RETURN:
            if (hint <= EV_ErrorStatus::SUGGEST_OUTPUT) 
                   hint = EV_ErrorStatus::SUGGEST_RETURN;
            break;
        case EV_ErrorStatus::SUGGEST_OUTPUT:
            if (hint < EV_ErrorStatus::SUGGEST_OUTPUT) 
                   hint = EV_ErrorStatus::SUGGEST_OUTPUT;
            break;      
        case EV_ErrorStatus::FORCE_RETURN:
            if (hint < EV_ErrorStatus::FORCE_RETURN) 
                 hint = EV_ErrorStatus::FORCE_RETURN;
            break;
        case EV_ErrorStatus::FORCE_OUTPUT:
            if (hint != EV_ErrorStatus::FORCE_OUTPUT) 
                    hint = EV_ErrorStatus::FORCE_OUTPUT;
            break;
        default: break;
        }
        p = p->next; 
    }
    return hint;
}



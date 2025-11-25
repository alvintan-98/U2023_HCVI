#ifdef CLASS_DOC 
 
NAME
    pat_stmtp_list  - list of pattern statements pointers
 
BASE CLASS 
    LIST

SYNOPSIS 
    PAT_STMTP_LIST    
            PAT_STMTP_LIST () 
            PAT_STMTP_LIST (PAT_STMT *elem) 
            PAT_STMTP_LIST (PAT_STMTP_LIST &list) 
        VOID            operator= (const PAT_STMTP_LIST &list) 
        VOID            append (PAT_STMT elem) 
        PAT_STMT        *del (LCOUNT index) 
        PAT_STMT        *operator[] (LCOUNT index) 
        VOID            print (STRM &strm = strm_stdout) 
        PAT_STMTP_LIST  operator+ (const PAT_STMTP_LIST &list) const 
        VOID            operator+= (const PAT_STMTP_LIST &list) 

DATA TYPES 
    PAT_STMT    - pattern statement class.  See pat_stmt.hxx

DESCRIPTION
    list of pattern statement pointers.  See list.hxx for a description of 
    the list capabilities

    It is included in a separate file because pattern statement lists are 
    used in pattern symbols and pattern symbol lists are used in pattern 
    statements.  Separating out the list into a separate file makes this 
    possible. 

REVISION HISTORY 
 
    21-Feb-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef PAT_STMTP_LIST_HXX 
#define PAT_STMTP_LIST_HXX
 
class PAT_STMT;
DEFINE_LIST (PAT_STMT *, PAT_STMTP_LIST, NULL);

#endif

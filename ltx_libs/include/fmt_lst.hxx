//
// fmt_lst.hxx - format linked list class  
//
//   Revision History: 
//       02-20-91   Alla   Created
//
//
//

#ifndef FMT_LSTHXX 
#define FMT_LSTHXX 
 
#include "include/strm.hxx"
#include "include/fmt.hxx" 
#include "include/dlc_val.hxx"

// 
// Linked list of format records and related routines
//

class FMT_LST : public FMT_REC_LL
    {
    public: 
             FMT_LST () {}  
     VOID    read (STRM &strm, STS &sts);   
     VOID    write (STRM &strm, STS &sts); 
     FMT_REC *find_key      (WORD key_no, STS &sts); 
     FMT_REC *find_key_data (VOID *data,WORD  key_no, DLC_VAL &val,
                             VOID **edata,STS &sts); 
    };

#endif

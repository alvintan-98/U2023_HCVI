//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: David Phu
// vti_dseg_class.hxx  --  contains structures used in data segment
//
// Revision History:
// -----------------
// 06-05-02      phu     Created
// 
//////////////////////////////////////////////////////////////////////
#ifndef VTI_DSEG_CLASS_HXX
#define VTI_DSEG_CLASS_HXX

#include "include/ltx_std.h"
#include "include/vti_dseg.h"
#include "include/ll.hxx"


class DITEM : public LL_ENTRY
{ 
public:
    DITEM   *thread ;        /* next item in thread */ 
    LWORD   address ;        /* address of item */ 
    LWORD   size ;           /* size of item (bytes) */
    LWORD   bday ;           /* 'date' item was freed */
    DINIT   *dinit ;         /* initialization record (if any)*/
    
    /* Constructor */
    DITEM() : LL_ENTRY()
        {
        thread  = NULL;
        address = 0;
        size    = 0;
        bday    = 0;
        dinit   = NULL;
        }

    /* Destructor */
    ~DITEM() {;}        
};


/* Define DITEM_LL linked list class */
DEFINE_LL(DITEM);


class DSIZE : public LL_ENTRY
{
public:
    DITEM_LL  item_list ;         /* list of items of this size */ 
    
    /* Constructor */
    DSIZE() : LL_ENTRY() {;}
    
    /* Destructor */
    ~DSIZE() {;}
}; 


/* Define DSIZE_LL linked list class */
DEFINE_LL(DSIZE);


//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif


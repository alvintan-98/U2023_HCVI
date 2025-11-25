/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __Dlink_h__
#define __Dlink_h__

#include "ClassUtilsDLL.h"

typedef enum
{
     DLINK_FROM_START = 0,
     DLINK_FROM_END,
     DLINK_FROM_THIS_TO_END,
     DLINK_FROM_THIS_TO_START
} DlinkDirection;

typedef enum
{
     DLINK_ADD_TO_START = 0,
     DLINK_ADD_AFTER_THIS,
     DLINK_ADD_BEFORE_THIS,
     DLINK_ADD_TO_END
} DlinkAddOperation;

typedef enum
{
     DLINK_SPLIT_AFTER_THIS = 0,
     DLINK_SPLIT_BEFORE_THIS
} DlinkSplitOperation;

typedef enum
{
     DLINK_NUM_BEFORE = 0,
     DLINK_NUM_AFTER,
     DLINK_NUM_TOTAL
} DlinkNumOperation;

class ClassUtilsExport Dlink {

 public:
     Dlink(void);
     virtual              ~Dlink ();

     // navigation of the list;
     virtual Dlink  *Head      (void)                const;
     virtual Dlink  *Tail      (void)                const;
     virtual Dlink  *Next      (void)                const;
     virtual Dlink  *Prev      (void)                const;
     virtual Dlink  *Find      (const Dlink   *dl)   const;
     virtual Dlink  *GetAt     (unsigned int  index, 
                                DlinkDirection dlDir = DLINK_FROM_START)  
	  const;
     Dlink  *operator[](unsigned int index) const;

     // list management;
     virtual void          Add   (Dlink *dl, DlinkAddOperation dlAddOp 
                                  = DLINK_ADD_TO_END);
     virtual void          Join  (Dlink *dl, DlinkAddOperation dlAddOp 
                                  = DLINK_ADD_TO_END);
     virtual Dlink        *Split (DlinkSplitOperation dlSplitOp 
                                  = DLINK_SPLIT_AFTER_THIS);
     virtual void          Unlink(void);

     // sort the elements;
     virtual Dlink        *Reverse(void);


     // Count the number of elements;
     virtual unsigned int Num   (DlinkNumOperation dlNumOp 
                                  = DLINK_NUM_TOTAL) const;


     
 private:

     void Init(void);

     Dlink *m_next;
     Dlink *m_prev;
};

#endif

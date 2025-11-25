/*
 * Copyright (c) 1999 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#include "Dlink.h"
#include <assert.h>

//**************************************************
Dlink::Dlink(void)
{
     Init();
}

//**************************************************
Dlink::~Dlink (void)
{
     Unlink();
}

//**************************************************
// navigation of the list;
//**************************************************

//**************************************************
Dlink  *
Dlink::Head  (void) const
{
     const Dlink *dl = this;
     while(dl && dl->m_prev != this && dl->m_prev) dl = dl->m_prev;
     return (Dlink *)dl;
}

//**************************************************
Dlink  *
Dlink::Tail  (void) const
{
     const Dlink *dl = this;
     while(dl && dl->m_next != this && dl->m_next) dl = dl->m_next;
     return (Dlink *)dl;
}

//**************************************************
Dlink  *
Dlink::Next  (void) const
{
     assert(this);

     return m_next;
}

//**************************************************
Dlink  *
Dlink::Prev  (void) const
{
     assert(this);

     return m_prev;
}

//**************************************************
Dlink        *
Dlink::Find      (const Dlink *dl)     const
{
     assert(this);
     assert(dl);

     const Dlink *df = this;

     while(df && df->m_next != this && df != dl) df = df->m_next;
     if (df == dl) return (Dlink *)df;

     df = this->m_prev;
     while(df && df->m_prev != this && df != dl) df = df->m_prev;
     if (df == dl) return (Dlink *)df;

     return (Dlink *)0;
}

//**************************************************
Dlink  *
Dlink::GetAt     (unsigned int  index, 
                  DlinkDirection dlDir) const
{
     const Dlink *dl;

     switch (dlDir)
     {
     case DLINK_FROM_START:
     {
	  dl    = Head();
	  dlDir = DLINK_FROM_THIS_TO_END;
	  break;
     }
     case DLINK_FROM_END:
     {
	  dl    = Tail();
	  dlDir = DLINK_FROM_THIS_TO_START;
	  break;
     }
     case DLINK_FROM_THIS_TO_END:
     case DLINK_FROM_THIS_TO_START:
     default:
     {
	  dl = this;
	  break;
     }
     }

     switch (dlDir)
     {
     case DLINK_FROM_THIS_TO_START:
     {
	  while(index && dl) 
	  {
	       dl = dl->m_prev;
	       index--;
	  }
	  break;
     }
     case DLINK_FROM_THIS_TO_END:
     default:
     {
	  while(index && dl)
	  {
	       dl = dl->m_next;
	       index--;
	  }
	  break;
     }
     }

     if (index == 0)
     {
	  return (Dlink *)dl;
     }

     return (Dlink *)0;
}

//**************************************************
Dlink        *
Dlink::operator[](unsigned int index) const
{
     return GetAt(index, DLINK_FROM_START);
}


//**************************************************
// list management;
//**************************************************

//**************************************************
void          
Dlink::Add   (Dlink *dl, DlinkAddOperation dlAddOp)
{
     assert(dl);
     assert(this);
     assert(dl != this);
     assert(dl->m_prev == (Dlink *)0);
     assert(dl->m_next == (Dlink *)0);

     Join(dl, dlAddOp);
}

//**************************************************
void          
Dlink::Join  (Dlink *dl, DlinkAddOperation dlAddOp)
{
     assert(dl);
     assert(this);

     Dlink *dh = dl->Head();
     Dlink *dt = dl->Tail();

     Dlink *el;

     switch (dlAddOp)
     {
     case  DLINK_ADD_TO_START:
     {
	  el = Head();
	  dlAddOp = DLINK_ADD_BEFORE_THIS;
	  break;
     }
     case DLINK_ADD_TO_END:
     {
	  el = Tail();
	  dlAddOp = DLINK_ADD_AFTER_THIS;
	  break;
     }
     case DLINK_ADD_BEFORE_THIS:
     case  DLINK_ADD_AFTER_THIS:
     default:
     {
	  el = this;
	  break;
     }
     }

     switch (dlAddOp)
     {
     case DLINK_ADD_BEFORE_THIS:
     {
	  if (el->m_prev)
	  {
	       el->m_prev->m_next = dh;
	       dh->m_prev         = el->m_prev;
	  }
	  dt->m_next = el;
	  el->m_prev = dt;
	  break;
     }
     case  DLINK_ADD_AFTER_THIS:
     default:
     {
	  if (el->m_next)
	  {
	       el->m_next->m_prev = dt;
	       dt->m_next         = el->m_next;
	  }
	  dh->m_prev = el;
	  el->m_next = dh;
	  break;
     }
     }
}

//**************************************************
Dlink        *
Dlink::Split (DlinkSplitOperation dlSplitOp)
{
     assert(this);

     Dlink *dl;

     switch (dlSplitOp)
     {
     case DLINK_SPLIT_BEFORE_THIS:
     {
	  dl = m_prev;
	  if (m_prev)
	  {
	       m_prev->m_next = (Dlink *)0;
	  }
	  m_prev = (Dlink *)0;
	  break;
     }
     case DLINK_SPLIT_AFTER_THIS:
     default:
     {
	  dl = m_next;
	  if (m_next)
	  {
	       m_next->m_prev = (Dlink *)0;
	  }
	  m_next = (Dlink *)0;
	  break;
     }
     }

     return dl;
}

//**************************************************
void          
Dlink::Unlink(void)
{
     assert(this);

     if (m_prev)
     {
	  m_prev->m_next = m_next;
     }
     if (m_next)
     {
	  m_next->m_prev = m_prev;
     }
     m_next = m_prev = (Dlink *)0;
}

//**************************************************
// sort the elements;
//**************************************************

//**************************************************
Dlink *          
Dlink::Reverse(void)
{
     Dlink        *dt         = Tail();
     unsigned char isCircular = 0;

     // if circular, break circle;
     // and set circulare rejoin flag;
     if (dt->m_next)
     {
	  isCircular = 1;
	  dt->m_next->m_prev = (Dlink *)0;
	  dt->m_next         = (Dlink *)0;
     }

     Dlink *dl = dt->m_prev;
     Dlink *dp = dt;

     while(dl)
     {
	  // remove from list;
	  dl->Unlink();

	  // add to end;
	  dp->m_next = dl;
	  dl->m_prev = dp;
        
	  // move add pointer up;
	  // get next prev element;
	  dp         = dl;
	  dl         = dt->m_prev;
     }

     if (isCircular)
     {
	  dp->m_next = dt;
	  dt->m_prev = dp;
     }

     // return new Head();
     return dt;
}

//**************************************************
// Count the number of elements;
//**************************************************

//**************************************************
unsigned int 
Dlink::Num   (DlinkNumOperation dlNumOp) const
{
     const Dlink *dl;

     switch (dlNumOp)
     {
     case DLINK_NUM_TOTAL:
     {
	  dl      = Head();
	  dlNumOp = DLINK_NUM_AFTER;
	  break;
     }
     case DLINK_NUM_BEFORE:
     {
	  dl = m_prev;
	  break;
     }
     case DLINK_NUM_AFTER:
     {
	  dl = m_next;
	  break;
     }
     default:
     {
	  assert(0);
     }
     }

     const Dlink   *ds    = dl;
     unsigned int  index = 0;

     switch (dlNumOp)
     {
     case DLINK_NUM_BEFORE:
     {
	  while (dl && dl->m_prev != ds) 
	  {
	       dl = dl->m_prev;
	       index++;
	  }
	  if (dl && dl->m_prev == ds)
	  {
	       index++;
	  }
	  break;
     }
     case DLINK_NUM_AFTER:
     default:
     {
	  while (dl && dl->m_next != ds)
	  {
	       dl = dl->m_next;
	       index++;
	  }
	  if (dl && dl->m_next == ds)
	  {
	       index++;
	  }
	  break;
     }
     }
     return index;
}

//**************************************************
//**************************************************

void 
Dlink::Init(void)
{
     m_next = m_prev = (Dlink *)0;
}

//**************************************************
//**************************************************

#ifdef TEST_Dlink

int
main(int argc, char **argv)
{

     Dlink a;
     Dlink b;
     Dlink c;
     Dlink d;

     Dlink *l1;
     Dlink *l2;

     a.Add(&b);
     c.Add(&d);

     l1 = &a;
     l2 = &d;

     unsigned int n;

     n = l1->Num();
     if (n != 2) assert(0);

     n = d.Num();
     if (n != 2) assert(0);

     if (&b != a[1]) assert(0);
     if (&d != d[1]) assert(0);

     a.Join(&d);

     if (a.Num() != 4) assert(0);
     if (d.Num() != 4) assert(0);

     unsigned int i;

     n = 4;
     for (i=0; i < n; i++) 
     {
	  if (a[i] != d[i]) assert(0);
     }

     // make circular;
     d.Join(&a);
     n = 4;

     if (a.Num() != n) assert(0);
     if (d.Num() != n) assert(0);
     if (a[0] != a[n]) assert(0);

     b.Unlink();
     n = 3;

     if (a.Num() != n) assert(0);
     if (d.Num() != n) assert(0);
     if (a[0] != a[n]) assert(0);

     c.Unlink();
     n = 2;

     if (a.Num() != n) assert(0);
     if (d.Num() != n) assert(0);
     if (a[0] != a[n]) assert(0);

     d.Unlink();
     n = 1;

     if (a.Num() != n) assert(0);
     if (d.Num() != n) assert(0);
     if (a[0] != a[n]) assert(0);

     a.Add(&b);
     n = 2;
     if (a.Num() != n) assert(0);
     if (a[0] != a[n]) assert(0);

     // a is circular to itself now;
     // make it uncircular;
     a.Unlink();
     b.Unlink();

     a.Add(&b);
     c.Add(&d);
     a.Join(&d);

     n = 4;

     if (a.Num() != n) assert(0);
     if (d.Num() != n) assert(0);
     if (a[0] == a[n]) assert(0);

     if (&d != a.Reverse()) assert(0);
     if (d[0] != &d) assert(0);
     if (d[1] != &c) assert(0);
     if (d[2] != &b) assert(0);
     if (d[3] != &a) assert(0);
     if (&a != a.Reverse()) assert(0);

     // make circular;
     d.Join(&a);

     n = 4;

     if (a.Num() != n) assert(0);
     if (d.Num() != n) assert(0);
     if (a[0] != a[n]) assert(0);

     // reverse returns new head which as tail
     // tail of a is d in circular buffer

     if (&d != a.Reverse()) assert(0);

     // order is now d->c->b->a->d
     // Head of d is c!
     if (d[0] != &c) assert(0);
     if (d[1] != &b) assert(0);
     if (d[2] != &a) assert(0);
     if (d[3] != &d) assert(0);

     // reverse returns new head which as tail
     // tail of a is b in circular buffer
     if (&b != a.Reverse()) assert(0);

     if (c.Find(&b) != &b) assert(0);
     if (c.Find(&c) != &c) assert(0);
     if (c.Find(&d) != &d) assert(0);

     b.Unlink();
     if (c.Find(&b) != (Dlink *)0) assert(0);

     // make un circular;
     if (d.Split() != &a) assert(0);

     return 0;
}


#endif

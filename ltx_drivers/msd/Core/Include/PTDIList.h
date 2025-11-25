#ifndef __PTDIList_h__
#define __PTDIList_h__

#include "PTDI.h"

class PatternExport PTDIList
{
 public:

     // create;
     PTDIList();

     // copy;
     PTDIList(const PTDIList &ptdiList);

     // load fom binary file;
     PTDIList(istream        *in,
	      MsgList        *ml);

     ~PTDIList();


     const PTDI    *AddPTDI     (const PTDI &ptdi,
				 DlinkAddOperation dlOpp = DLINK_ADD_TO_END);
    
     const PTDI    *GetAtPTDI   (unsigned int index) const;

     bool           SamePTDIList(const PTDIList &pl)  const;

     bool           operator==  (const PTDIList &pl)  const;
     bool           operator!=  (const PTDIList &pl)  const;

 protected:

     const PTDIList &operator=(const PTDIList &ptdiList);

 private:

     void Init() { m_ptdiList = (PTDI *)0; }

     PTDI *m_ptdiList;

};

#endif

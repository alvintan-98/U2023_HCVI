#ifndef EV_FOREMAN_COMM_HXX
#define EV_FOREMAN_COMM_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

	Module: ev_foreman_comm.hxx 

	Created: Ivy Chow   July 14, 1994 

	Purpose: This object is used by an external interface method which
                 wishes to communicate with external software that uses
                 eVt_equip_comm object. 
	Example:

	Performance: 

	Bugs:

	Limitations & Side effects: 

	Coding and Maintenance Information: 

	History:
		

 ***************************************************************************/

#include <ExtIntfMid.hxx>

class eVt_foreman_comm
{
    public:
      eVt_foreman_comm();
      ~eVt_foreman_comm();

      FILE *read_fp;
      FILE *write_fp;

      void InitFP(int id, int equip_id, evm_BaseExtIntfMethod *eim);
      int get_fid();
      int get_hwid();

    private:
      int fid;
      int hwid;
};

/***********  Class Description  ********************************

eVt_foreman_comm:

    This class is used by an external interface method. When ExtIntfInit()
    is called, the method should call RegisterSWIntr(), this routine returns
    fid number - an interrupt line id number. You create an object of this class
    using the fid and hwid (the same hwid you passed into RegisterSWIntr()). 
    Here the hwid number is the equipment id number used in the class 
    eVt_equip_comm. After you have called RegisterSWIntr(), you should call 
    InitFP() to try to make a connection to eVt_equip_comm(). If the equipment
    side software does not exist yet, this call will not block you, it returns 
    right away, but with 0 value of read_fp and write_fp.
    Later when the remote equipment software starts, a mid routine ExtIntfChange()
    is called. Inside this routine, the method should call InitFP() again to get file
    pointers. You should aways check if the read_fp and write_fp are not 0. If the
    connection failed, these two variables are 0.

    Note: Inside InitFP(), two library calls GetIntrReadFP() and 
    GetIntrWriteFP() are used to get file pointers, so the method writer 
    do not need to call these two routines again.

****************************************************************/
#endif

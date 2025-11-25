////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HsioLapisFpga.hxx
//
// Purpose: Contains HSIO Lapis HW setup.
//
// History:
//          2009/11/05 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef  DCV_HSIO_LapisFPGA_HXX
#define DCV_HSIO_LapisFPGA_HXX


#include "Pgid.hxx"               // pin groups

class HsioLapisFpga{
    EV_Pgid m_pg;
public:
    HsioLapisFpga (EV_Pgid pg); 
    virtual ~HsioLapisFpga(void);

    void softReset_o(void);
    void lvdsRXBist_o(void);

	void lvdsBist_i(void);
	void stopLvdsBist_i(void );

	void lvdsBistChk_i(int chData[] );
};

#endif // DCV_HSIO_LapisFpga_HXX

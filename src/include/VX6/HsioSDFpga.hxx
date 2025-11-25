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
// Module: HsioSDFpga.hxx
//
// Purpose: Contains HSIO SD HW setup.
//
// History:
//          2009/11/06 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef  DCV_HSIO_SDFPGA_HXX
#define DCV_HSIO_SDFPGA_HXX


// #include <LTXdiags.hxx>      // For GetIDriverPointer()
#include "Pgid.hxx"					// pin groups

class HsioSDFpga{
    EV_Pgid m_pg; 
public:
    HsioSDFpga (EV_Pgid pg); 
    virtual ~HsioSDFpga(void);

    void lvdsBistClr_o(void);
	void lvdsBistCheck_o( int chData[]);
    int linkStatus_o(EV_Pgid pg );
    void lvdsBist_o(void);
	static boolean lvds90PhaseSetByRsrc_o( EV_Pgid pg, int phase);

    void clearBist_i(void);
	void softReset_i(void);
	void dfLvdsBist_i(void);
	static boolean lvds90PhaseSetByRsrc_i( EV_Pgid pg, int phase);
};

#endif // DCV_HSIO_SDFpga_HXX

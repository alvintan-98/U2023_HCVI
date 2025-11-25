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
// Module: HSIO_Adc_diag.hxx
//
// Purpose: Include file for HsioX ADC Checker.
//
// History:
//          2009/05/01 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(HSIO_ADC_DIAG_HXX)
#define HSIO_ADC_DIAG_HXX

#if !defined(DcvTask_Hxx)
#include "dcvTask.hxx"
#endif

class HsioXAdcCheck : public DcvTask {
	public:
		HsioXAdcCheck(from_dcv_controller* dcvData) : DcvTask(dcvData) {} ;
		virtual ~HsioXAdcCheck(){};
	protected:
		DcvStatus Test() ;
		void setup();
		void cleanup();

};

#endif


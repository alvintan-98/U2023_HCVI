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
// Module: HSIO_Adc_cal.hxx
//
// Purpose: Include file for HsioX ADC Cal.
//
// History:
//          2009/05/01 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(HSIO_ADC_CAL_HXX)
#define HSIO_ADC_CAL_HXX

#if !defined(DcvTask_Hxx)
#include "dcvTask.hxx"
#endif

class HsioXAdcCal : public DcvTask {
	public:
		HsioXAdcCal( from_dcv_controller* dcvData ) : DcvTask( dcvData ) {}; //should not do HW access
		virtual ~HsioXAdcCal(){};
	protected:
		DcvStatus Test() ;
		void setup();
		void cleanup();
};

#endif


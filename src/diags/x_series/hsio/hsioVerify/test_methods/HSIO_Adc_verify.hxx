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
// Module: HSIO_Adc_verify.hxx
//
// Purpose: Include file for HsioX ADC Verify.
//
// History:
//          2009/05/08 Ovi C.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(HSIO_ADC_DIAG_HXX)
#define HSIO_ADC_DIAG_HXX

#if !defined(DcvTask_Hxx)
#include "dcvTask.hxx"
#endif

class HsioXAdcVerify : public DcvTask {
	public:
		HsioXAdcVerify(from_dcv_controller* dcvData) : DcvTask(dcvData){}; //should not do HW access
		virtual ~HsioXAdcVerify(){};
	protected:
		DcvStatus Test() ;
		void setup();
		void cleanup();
};

class HsioXAdcVerifyAlt : public DcvTask {
	public:
		HsioXAdcVerifyAlt(from_dcv_controller* data_from_dcv_controller) : DcvTask(data_from_dcv_controller){}; //should not do HW access
		virtual ~HsioXAdcVerifyAlt(){};
	protected:
		DcvStatus Test() ;
		void setup();
		void cleanup();
};

class HsioXAdcPinGroupVerify : public iterChanDcvTask {
	public:
		HsioXAdcPinGroupVerify(from_dcv_controller* dcvData  ) : iterChanDcvTask(dcvData) {};
		virtual ~HsioXAdcPinGroupVerify(){};
	protected:
		void setup(){} ;						//the dcvTask's members need not be used but they can be
		void cleanup(){};							//for general purpose setup and cleanup
		void setup(	EV_Pgid* pg) ;				//setup common to all pin group
		void iterSetup(EV_Pgid chan) ;			//sets up the chan current iter.
		void iterCleanup(EV_Pgid chan) ;		//cleans up state resulting from current iteration
		DcvStatus iterTest(EV_Pgid chan) ;		//tests the current channel, SMC+ will iterate on this only

};

#endif


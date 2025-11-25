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
// Module: PpmuVoltageCal.hxx
//
// Purpose: Include file for Ppmu Voltage Calibration.
//
// History:
//          2009/11/12 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMUVOLTAGECAL_HXX)
#define PPMUVOLTAGECAL_HXX

#if !defined(DcvTask_Hxx)
#endif

#include "ppmuTestSupportFuncs.hxx"

class PpmuFVCal : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuFVCal( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access
            
            virtual ~PpmuFVCal(){};
	 
         protected:
	    DcvStatus Test();
//             DcvStatus PpmuVoltageForceCal(Opt_struct Opt);
	    void setup();
	    void cleanup();
};

DcvStatus PpmuVoltageForceCal(Opt_struct Opt);

class PpmuMVCal : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuMVCal( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access

            virtual ~PpmuMVCal(){};
	 
         protected:
	    DcvStatus Test() ;
//             DcvStatus PpmuVoltageMeasCal(Opt_struct Opt);
	    void setup();
	    void cleanup();
};

DcvStatus PpmuVoltageMeasCal(Opt_struct Opt);
#endif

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
// Module: PpmuClampCal.hxx
//
// Purpose: Include file for Ppmu Clamp Calibration.
//
// History:
//          2009/12/16 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMUCLAMPCAL_HXX)
#define PPMUCLAMPCAL_HXX

#if !defined(DcvTask_Hxx)
#endif

#include "HsioDCVcalData.hxx"
#include "ppmuTestSupportFuncs.hxx"

class PpmuVoltageClampCal : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuVoltageClampCal( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access
            
            virtual ~PpmuVoltageClampCal(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuVoltageClampCalibration(Opt_struct Opt);


// class PpmuCurrentClampCal : public DcvTask {
//          public:
//             Opt_struct TestOpt;

//             PpmuCurrentClampCal( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
//  	       TestOpt = Opt;
// 	    }; //should not do HW access

//             virtual ~PpmuCurrentClampCal(){};
	 
//          protected:
//             DcvStatus Test();
// 	    void setup();
// 	    void cleanup();
// };

// DcvStatus PpmuCurrentClampCalibration(Opt_struct Opt);

extern void EstimateIClamps (EV_Pgid pgrp);


//--------------------------------------------------------------
class PpmuCurrentClampCal : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuCurrentClampCal( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access
            
            virtual ~PpmuCurrentClampCal(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuCurrentClampCalibration(Opt_struct Opt);
//--------------------------------------------------------------

#endif

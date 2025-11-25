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
// Module: PpmuCurrentCal.hxx
//
// Purpose: Include file for Ppmu Current Calibration.
//
// History:
//          2009/12/16 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMUCURRENTCAL_HXX)
#define PPMUCURRENTCAL_HXX

#include <ppmuCalSupportFuncs.hxx>
#include "diags/x_series/hsio/hsioCal/test_methods/HsioDCVcalData.hxx"

class PpmuFICal : public DcvTask {
         public:
             Opt_struct TestOpt;

            PpmuFICal( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
	       TestOpt = Opt;
	    }; //should not do HW access
            
            virtual ~PpmuFICal(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};
DcvStatus PpmuCurrentForceCal(Opt_struct Opt);


class PpmuMICal : public DcvTask {
         public:
             Opt_struct TestOpt;

            PpmuMICal( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
	       TestOpt = Opt;
	    }; //should not do HW access

            virtual ~PpmuMICal(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuCurrentMeasureCal(Opt_struct Opt);



#endif

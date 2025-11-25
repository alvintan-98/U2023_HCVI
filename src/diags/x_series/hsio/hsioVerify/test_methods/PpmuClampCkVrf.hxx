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
// Module: PpmuClampCkVrf.hxx
//
// Purpose: Include file for Ppmu Clamp Ck/Vrf.
//
// History:
//          2010/03/08 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMUCLAMPCKVRF_HXX)
#define PPMUCLAMPCKVRF_HXX

#if !defined(DcvTask_Hxx)
#endif

#include <ppmuTestSupportFuncs.hxx>

class PpmuVClampCkVrf : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuVClampCkVrf( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access
            
            virtual ~PpmuVClampCkVrf(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuVoltageClampCkVrf(Opt_struct Opt);

//--------------------------------------------------------------
class PpmuIClampCkVrf : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuIClampCkVrf( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access
            
            virtual ~PpmuIClampCkVrf(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuCurrentClampCkVrf(Opt_struct Opt);
//--------------------------------------------------------------

#endif

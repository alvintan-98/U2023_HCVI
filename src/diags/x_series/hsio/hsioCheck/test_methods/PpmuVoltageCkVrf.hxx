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
// Module: PpmuVoltageCkVrf.hxx
//
// Purpose: Include file for Ppmu Voltage Checker/Verify.
//
// History:
//          2010/03/10 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMUVOLTAGECKVRF_HXX)
#define PPMUVOLTAGECKVRF_HXX

#if !defined(DcvTask_Hxx)
#endif

#include "ppmuTestSupportFuncs.hxx"

class PpmuFVCkVrf : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuFVCkVrf( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access
            
            virtual ~PpmuFVCkVrf(){};
	 
         protected:
	    DcvStatus Test();
	    void setup();
	    void cleanup();
};

DcvStatus PpmuVoltageForceCkVrf(Opt_struct Opt);

class PpmuMVCkVrf : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuMVCkVrf( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access

            virtual ~PpmuMVCkVrf(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuVoltageMeasCkVrf(Opt_struct Opt);

class PpmuVcomCkVrf : public DcvTask {
         public:
            Opt_struct TestOpt;

            PpmuVcomCkVrf( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
 	       TestOpt = Opt;
	    }; //should not do HW access

            virtual ~PpmuVcomCkVrf(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuVcomVoltageCkVrf(Opt_struct Opt);
#endif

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
// Module: PpmuCurrentCkVrf.hxx
//
// Purpose: Include file for Ppmu Current Ch/Vrf.
//
// History:
//          2010/03/10 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMUCURRENTCKVRF_HXX)
#define PPMUCURRENTCKVRF_HXX

#include <ppmuTestSupportFuncs.hxx>

class PpmuFICkVrf : public DcvTask {
         public:
             Opt_struct TestOpt;

            PpmuFICkVrf( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
	       TestOpt = Opt;
	    }; //should not do HW access
            
            virtual ~PpmuFICkVrf(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};
DcvStatus PpmuCurrentForceCkVrf(Opt_struct Opt);


class PpmuMICkVrf : public DcvTask {
         public:
             Opt_struct TestOpt;

            PpmuMICkVrf( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
	       TestOpt = Opt;
	    }; //should not do HW access

            virtual ~PpmuMICkVrf(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuCurrentMeasureCkVrf(Opt_struct Opt);


class PpmuCornerVrf : public DcvTask {
         public:
             Opt_struct TestOpt;

            PpmuCornerVrf( from_dcv_controller* dcvData, Opt_struct Opt ) : DcvTask( dcvData ) {
	       TestOpt = Opt;
	    }; //should not do HW access

            virtual ~PpmuCornerVrf(){};
	 
         protected:
	    DcvStatus Test() ;
	    void setup();
	    void cleanup();
};

DcvStatus PpmuCornerVerify(Opt_struct Opt);


#endif

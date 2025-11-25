////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      LSchaefer
// Module:      MPPatternLoaderTestLIB.cpp
//
// Description:
//   EUT for testing that NULL pins are being ignored by the loader.
//
////////////////////////////////////////////////////////////////////////////////


#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "TIPattern.hxx"
#include "UTLErrorHandler.hxx"
#include "unit_test/LtxUtso.h"

#define UNIT_TEST
#include "support_lib/mp_digital/pattern_support/MP_PatternLV.h"

using namespace LTXC;
using namespace std;

const char *PatternNames[] = {
	"InstrLoopAB",
};

int nullPinsPerTest[] = {2};

// ---------------------------------------------------------------------------

TEST(MPPatternLoaderTestEUT)
{
    #define DDR 0
    std::string testName("MPPatternLoaderTestEUT");
    std::cout << "Executing " << testName << " ......" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML pins("AllPins");
    DIGITAL.SetTimeout(2);

    std::vector<int> numNullPins(nullPinsPerTest, nullPinsPerTest+sizeof(nullPinsPerTest) / sizeof(int) );
    for (int i = 0; i <  numNullPins.size(); i++) {
        UTL::Pattern myPat (PatternNames[i]);

        if (myPat != 0) {
           int patid = myPat.GetIdentifier();

           std::vector<int> validPins;
           std::vector<int> sigIdLookup;
           std::vector<int> validScanPins;
           std::vector<int> scanToPatternPins;
           std::map<int, bool> loadResource;
           int largestPgid = 0;

           LTXC::Core::Resource scanRsrcs;
           LTXC::Core::Resource patRsrcs;

           EVO_TIPattern *tipat = EV_CURTP->GetTIPattern(patid);
           if (tipat != NULL) {

               PatternLV *patlv = tipat->GetGenericPatternLVI();
               if (patlv == NULL) 
                   patlv = tipat->GetLoadVariation();
               if (patlv != NULL) {
                   patlv->SetupTranslation(LV_CompleteTranslation);
                   patlv->SetTranslationState(LV_TranslationNeeded);

                   tipat->Translate();   // great instrument specific pattern lv
    
                   UTLPatternSupport utlPat(patid);
                   UTLDigitalSliceIter dsIter = utlPat.GetDigitalSliceIter();
                   dsIter.Begin();
                   for (; !dsIter.End(); ++dsIter) {
                       UTLDigitalSlice digSlice = *dsIter;
                       int dataRatio = digSlice.GetDataRatio();
                       unsigned digType = UTLPatternSupport::GetDigitalTypeId("MP");
                       UTLPatternType patType(MP_PAT, digType, dataRatio);
                       UTLInstrPatVarSupport utlpatlv = utlPat.GetTranslatedPatternVar(digSlice, patType);
                       CHECK(utlpatlv != 0);

                       UTLSrcPatVarSupport utlSrcPat = utlpatlv.GetSourcePatLV();
       
                       MP_PatternLVManager *mpPatLVMgr = MP_PatternLVManager::Instance();
                       MP_PatternLV* mpPatLV = mpPatLVMgr->GetPatternLV(utlpatlv.GetID());
                       if (mpPatLV != NULL) {
                           int namespaceId = utlPat.GetPatternNameSpace().GetID();
            
                           const std::vector<int> &pgidToSigIdLookup = MP::RsrcAllocManager::Instance()->GetPgidToSignalIdVector();
    
                           int mode = DDR;
    
                           int hwType = 70; /*MP_DIGITAL_DRIVER::Get_MP_HWType(); */
                           UTL::PinML pinML = utlpatlv.GetPins();
                           int totalpins = pinML.GetNumPins();
                           if (totalpins >  0) {
                               bool bHasScan = mpPatLV->SetupPins(hwType, digType, utlSrcPat, validPins, validScanPins, sigIdLookup, scanToPatternPins, largestPgid, patRsrcs, scanRsrcs, pgidToSigIdLookup, mode, loadResource);
                       
                               int signalCount = validPins.size();
                               CHECK(signalCount == totalpins-nullPinsPerTest[i]);
                           }
                       }
                   }
               }
           }
       }
    }
}

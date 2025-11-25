////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  RunTimeCache.cpp
// Created: Tuesday January 29, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/29       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <map>
#include <RunTimeData.hxx>
#include <UTLErrorHandler.hxx>
#include <WaferDescriptor.hxx>

#ifndef EVO_SYNCREFERENCE_HXX
#include <EVO_SyncReference.hxx>
#endif

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <UTL_FunctionCall.h>
#include <UTL_UTest.h>
#include <UTL_ModelInterface.h>
#include <UtlDatalogData.h>
#include <UtlDatalogMethod.h>
#include <map>
#include <time.h>
#include <unistd.h>
#include <boost/date_time/gregorian/gregorian.hpp>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <etic/EVe_Sites.hxx>

#include "stgcore/licensing/client/Licensing.h"

#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

static int utl_GlobalMinorId = 0;
static int utl_LastTestId = 0;

// to keep global minor id per utest
typedef std::map<const UTL_UTest *, int> CTestGlobalMinorIdMap;
static CTestGlobalMinorIdMap ctestGlobalMinorIds;

typedef std::map<int, std::pair<std::string, std::string>> TestIDMap;
TestIDMap & UTL_GetGlobalTestIDMap()
{
    static TestIDMap * globalIDMap = new TestIDMap;
    return *globalIDMap;
}

void UTL_ResetMinorId()
{
   utl_GlobalMinorId = 0;
}

void UTL_ResetCTestMinorIds()
{
   ctestGlobalMinorIds.clear();
}

// UTL namespace
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************

   RunTimeCache       RunTime = UTL_VOID;

   // GLOBAL VARIABLE DECLARATION *********************************************

   // CLASS IMPLEMENTATION ****************************************************

    //--------------------------------------------------------------------------
    RunTimeCache::RunTimeCache(const MagicVar & ot)
        : Object(OBJ_RUNTIME,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_RUNTIME );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const RunTimeCache *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_RUNTIME );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   RunTimeCache::~RunTimeCache()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   // This returns presently active FlowNode object at the time of the call.
   FlowNode RunTimeCache::GetActiveFlowNode( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      EVO_FlowNode *node = ev_RunTime.GetEVOFlowNode();
      if (node != NULL)
         return FlowNode(node -> GetDisplayName());
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   // This returns presently active Unison Test object at the time of the call.
   TestGroup RunTimeCache::GetActiveTest( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      EVO_FlowNode *node = ev_RunTime.GetEVOFlowNode();
      if (node != NULL && node->IsTestGroupType())
          return TestGroup(node -> GetDisplayName());
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   // This returns presently active PatternSetup object at the time of the call.
   PatternSetup RunTimeCache::GetActivePatternSetup( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      EVO_PatSetup *setup1 = ev_RunTime.GetPatSetup(0);
      if (setup1 != NULL)
         return PatternSetup(setup1 -> GetFullName());
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   // This returns the title of active test block under active Unison Test object.
   StringS RunTimeCache::GetActiveTestBlockName( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      UUT_Block *block = ev_RunTime.GetActiveTestBlock();
      if (block != NULL) {
         return StringS(block -> GetTitle());
      }

      return "";
   }

   //--------------------------------------------------------------------------
    // This returns the index of active test block under active Unison Test object.
    IntS RunTimeCache::GetActiveTestBlockIndex( void )
    { UTL_TRACE_OBJECTS_NONCONST();
       int index = ev_RunTime.GetTMColumn();
       return (IntS(index));
    }

   //--------------------------------------------------------------------------
   // This returns presently active FunctionCall object at the time of the call.
   FunctionCall RunTimeCache::GetActiveFunctionCall( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_FunctionCall *node = ev_RunTime.GetActiveFunctionCall();
      if (node != NULL) {
         return FunctionCall(node->GetFullName() );
      }

      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   // Gets the active SyncTable with GetSyncRef()
   SyncTable RunTimeCache::GetActiveSyncTable()
   { UTL_TRACE_OBJECTS_NONCONST();
      EVO_SyncReference *node = ev_RunTime.GetSyncRef();
      if (node != NULL) {
         return SyncTable(node->GetFullName() );
      }

      return UTL_VOID;
   }
   
#if defined(WHEN_THESE_ARE_THERE)
   //--------------------------------------------------------------------------
   ObjectML RunTimeCache::GetFailingPatterns( void )
   { UTL_TRACE_OBJECTS_NONCONST();
   }
#endif

   //--------------------------------------------------------------------------
   // This sets enVision and Unison Active sites

   bool RunTimeCache::SetActiveSites(const Sites &sites)
   { UTL_TRACE_OBJECTS_NONCONST();
      int num_sites = sites.GetNumSites();
      if (num_sites > 0) {
         ev_SiteInfo SI(sites);
         set_active_sites(SI);
         if (EV_CURTP -> GetActiveSites().NumberOfSites() > 0)
            return true;
      }
      else {
	  char bnum[16];
	  sprintf(bnum, "%d", num_sites);
	  std::string estr("Invalid Number Of Sites (");
	  estr += bnum;
	  estr += ").";
	  UTL_ReportError( UTL_ERR_INVALID_SITE, estr.c_str(), NULL,
                                 __FILE__, __LINE__ );
      }

      return false;
   }

   bool RunTimeCache::SetActiveSites(const SITE &site)
   { UTL_TRACE_OBJECTS_NONCONST();
      if (utl_Sites::ValidLoadedSite(site)) {
         set_active_sites(ev_SiteNumber(site));
         if (EV_CURTP -> GetActiveSites().NumberOfSites() > 0)
            return true;
      }
      else {
	  char bnum[16];
	  sprintf(bnum, "%d", site);
	  std::string estr("Invalid Site Number (");
	  estr += bnum;
	  estr += ").";
	  UTL_ReportError( UTL_ERR_INVALID_SITE, estr.c_str(), NULL,
                                 __FILE__, __LINE__ );
      }
      return false;
   }

   //--------------------------------------------------------------------------
   // This returns the majorid of active FlowNode in string format
   StringS RunTimeCache::GetMajorIdString( void )
   { UTL_TRACE_OBJECTS_NONCONST();
       // Getting this through FlowNode object access will have some overhead,
       // which I think is acceptable. However doing this way will eliminate
       // code duplication and help future maintenance.
       FlowNode flowNode = GetActiveFlowNode();
       if (flowNode.Valid())
           return flowNode.GetMajorIdString();
        
       return "";
   }

   //--------------------------------------------------------------------------
   // This returns true if the session is running on tester hardware or false if
   // the session is running in simulation mode.
   bool RunTimeCache::ConnectedToTester( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      bool status = false;
      if (tr_sp) 
        status = (tr_sp->hwp_to_hw == TRUE);
      return status;
   }

   //--------------------------------------------------------------------------
   // This returns true if the Reset button was pressed by the user previous to
   // the call but before the reset was realized.
   bool RunTimeCache::ResetPressed( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      bool status = false;
      if (tr_sp)
        status = (tr_sp->reset_flag != EVs_RUN_MODE);
      return status;
   }

   // This returns true if execution is between StartOfTest and EndOfTest
   bool RunTimeCache::DuringTestExecution()
   { UTL_TRACE_OBJECTS_NONCONST();
      return ev_RunTime.GetTestInExecution();
   }

   // ***************************************************************************** 
   IntS RunTimeCache::GetTestID(const IntS &MinorID)
   { UTL_TRACE_OBJECTS_NONCONST();
       if ((MinorID != UTL_VOID) && (MinorID < 0))
          return utl_LastTestId;
       ev_TestId &TID = EV_CURTP -> GetTestIdObj();

       if (MinorID == UTL_VOID) {
          // if running ctest, get the global minor id of the current utest
          if (ev_RunTime.GetActiveSection() >= 0) {
             const UUT_Block *block = ev_RunTime.GetActiveTestBlock();
             if (block) {
                const UTL_UTest *test = block->GetParent();
                if (test) {
                   CTestGlobalMinorIdMap::iterator itr = ctestGlobalMinorIds.find(test);
                   if (itr == ctestGlobalMinorIds.end()) { // add the utest if not found
                      ctestGlobalMinorIds[test] = 1;
                      utl_GlobalMinorId         = 0;
                   }
                   else
                      utl_GlobalMinorId = itr->second++;
                }
             }
          }

          ++utl_GlobalMinorId;
       }
       else
          utl_GlobalMinorId = MinorID;

       TID.SetMinorId(utl_GlobalMinorId);
       utl_LastTestId = TID.GetTestIdInt();

       // in ExtendedValidation Mode, check for TestId duplicate
       if (EV_CURTP->GetExtendedValidationMode()) {
           auto findDuplicate = UTL_GetGlobalTestIDMap().find(utl_LastTestId);
           // TestId has already been encountered, report it
           if (findDuplicate != UTL_GetGlobalTestIDMap().end()) {
               // report duplicate Id
               std::stringstream dupeWarn;
               dupeWarn << std::string("Duplicate TestID in block: ") << std::string((*findDuplicate).second.second) << std::string(" of test: ") << std::string((*findDuplicate).second.first);
               UTL_ReportExtValidationWarning(dupeWarn.str().c_str());
           }
           else
               UTL_GetGlobalTestIDMap().insert(std::pair<int, std::pair<std::string, std::string>>
                                      (utl_LastTestId,
                                       std::make_pair<std::string, std::string>(std::string(GetActiveTest().GetName()),
                                                                                std::string(GetActiveTestBlockName()))));
       }

       return utl_LastTestId;
   }

   FloatS RunTimeCache::GetCurrentTime()
   { UTL_TRACE_OBJECTS_NONCONST();
      return ev_GetTime();
   }

   FloatS RunTimeCache::GetCurrentLocalTime()
   { UTL_TRACE_OBJECTS_NONCONST();
        boost::posix_time::ptime btm = boost::posix_time::microsec_clock::local_time();
        boost::posix_time::ptime time_t_epoch(boost::gregorian::date(1970,1,1));
        boost::posix_time::time_duration td = (btm - time_t_epoch);
        return (double)td.ticks() / td.ticks_per_second();
   }

   //--------------------------------------------------------------------------

   FloatS RunTimeCache::GetOverallTestTime()
   { UTL_TRACE_OBJECTS_NONCONST();
      return EV_CURTP -> evExecuteTime(TRUE);
   }

   //--------------------------------------------------------------------------
   struct EOTCacheStruct {
     EOTCacheStruct() : TransactionCount(-1) {}
     int TransactionCount;
     EndOfTestStruct EOT;
   };

   static bool GetEOTData(EndOfTestStruct &EOT)
   {
      static EOTCacheStruct *ProductionEOTCache = new EOTCacheStruct();
      static EOTCacheStruct *ILQAEOTCache = new EOTCacheStruct();

      EOTCacheStruct * EOTCache = IsILQARunning ? ILQAEOTCache : ProductionEOTCache;


      ev_SiteIterator Iter(EV_CURTP -> GetSelectedSites());
      ev_SiteNumber site = Iter.Start();
      if ((site > ev_MaxSite) || (EOTCache -> TransactionCount != UTLDatalogMethod::GetEOTTransactionCount())) {
         if (site <= ev_MaxSite)
             EOTCache -> TransactionCount = UTLDatalogMethod::GetEOTTransactionCount();
								// need to update the cache
							// initialize variables
         EOTCache -> EOT.SerialNumbers = -1;
         EOTCache -> EOT.HardwareBinNumbers = -1;
         EOTCache -> EOT.SoftwareBinNumbers = -1;
         EOTCache -> EOT.BinNames = "";
         EOTCache -> EOT.PartTexts = "";
         EOTCache -> EOT.TestTimes = 0.0;
         EOTCache -> EOT.XCoord = 0;
         EOTCache -> EOT.YCoord = 0;
         for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
             EOTCache -> EOT.Results[SITE(site)] = UTL_VOID;		// need the BoolS at UTL_VOID but the BoolM valid.

         EOTCache -> EOT.OverallTestTime = EV_CURTP -> evExecuteTime(TRUE);

         EVO_Flow *flow = (EVO_Flow *)EV_CURTP -> GetActiveNewFlow();
							// iterate through sites and get information
         for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            SITE usite = SITE(site);
            EOTCache -> EOT.XCoord[usite] = EV_CURTP -> GetWaferXCoord(site);;
            EOTCache -> EOT.YCoord[usite] = EV_CURTP -> GetWaferYCoord(site);;
            EOTCache -> EOT.SerialNumbers[usite] = EV_CURTP -> GetCurSerial(site);
            EOTCache -> EOT.PartTexts[usite] = EV_CURTP -> GetPartText(site);
            Expr *time_exp = flow -> GetLastExecTimeExpr();
            if (time_exp != NULL)
               EOTCache -> EOT.TestTimes[usite] = time_exp -> GetValue(site);

            const EVO_Bin *BinObj = (flow != NULL) ? flow -> GetBin(site) : NULL;
            if (BinObj != NULL) {
	       EOTCache -> EOT.Results[usite] = (BinObj -> GetBinType() == EVB_PASS) ? true : false;
               EOTCache -> EOT.HardwareBinNumbers[usite] = BinObj -> GetHWBin();
               EOTCache -> EOT.SoftwareBinNumbers[usite] = BinObj -> GetSoftBinNumber();
               EOTCache -> EOT.BinNames[usite] = BinObj -> GetName();
            }
         }
      }
      EOTCache -> EOT.Retest = (EV_CURTP -> GetRunMode() == EV_TP_RETEST) ? true : false;
      EOT = EOTCache -> EOT;
      return (ev_RunTime.GetTestInExecution() == false);
   }

   bool RunTimeCache::GetEndOfTestData(EndOfTestStruct &EOT)
   { UTL_TRACE_OBJECTS_NONCONST();
      return GetEOTData(EOT);
   }

   bool RunTimeCache::GetBinInfo(BinInfoArrayStruct &BinInfo, BinCountStruct &Passes, BinCountStruct &Fails)
   { UTL_TRACE_OBJECTS_NONCONST();
      BaseSymbol *obj_list[16384];
      memset( obj_list, 0, sizeof( obj_list ));
      int NBins =  EV_GetObjectPtrList (obj_list, 16384, EV_BIN);
      int count = 0;
      int FinalCount = 0;

      // NULLBINs are not editable and we don't want to log them.
      int numBins = NBins;
      for (int bin = 0; bin < numBins; bin ++) {
         EVO_Bin *BinPtr = (EVO_Bin *)obj_list[bin];
         if (BinPtr == NULL || !BinPtr->GetEditable())
            --NBins;
      }
         					// initialize variables
      BinInfo.NumBins = NBins;
      BinInfo.BinName.Resize(NBins, SV_CONTENT_LOSE);
      BinInfo.Description.Resize(NBins, "");
      BinInfo.SWBinNumber.Resize(NBins, -1);
      BinInfo.HWBinNumber.Resize(NBins, -1);
      BinInfo.MaxCount.Resize(NBins, 0);
      BinInfo.OverFlowBin.Resize(NBins, false);
      BinInfo.Count.Resize(NBins, 0);
      BinInfo.SiteCount.Resize(NBins, 0);
      BinInfo.FinalCount.Resize(NBins, 0);
      BinInfo.FinalSiteCount.Resize(NBins, 0);
      Passes.Count = 0;
      Passes.SiteCount = 0;
      Passes.FinalCount = 0;
      Passes.FinalSiteCount = 0;
      Fails.Count = 0;
      Fails.SiteCount = 0;
      Fails.FinalCount = 0;
      Fails.FinalSiteCount = 0;

      // The final total bin counts are updated when a Final summary is requested.
      // In the bin struct need to add totalCounts to FinalTotalCounts if the 
      // FinalTotalCounts haven't been updated.
      boolean add_partial_counts = (EV_CURTP->GetUpdateFinal() ? false : true);						// stuff the variables
      int bin = -1;
      for (int idx = 0; idx < numBins; ++idx) {
         EVO_Bin *BinPtr = (EVO_Bin *)obj_list[idx];
         // NULLBINs are not editable and we don't want to log them.
         if (BinPtr == NULL || !BinPtr->GetEditable())
            continue;

         BinInfo.BinName[++bin] = BinPtr -> GetName();
         bool IsPassBin = (BinPtr -> GetBinType() == EVB_PASS) ? true : false;
         BinInfo.Description[bin] = (IsPassBin) ? "PASS" : "FAIL";
         BinInfo.SWBinNumber[bin] = BinPtr -> GetSoftBinNumber();
         BinInfo.HWBinNumber[bin] = BinPtr -> GetHWBin();
         BinInfo.MaxCount[bin] = BinPtr -> GetMaxCount();
         BinInfo.OverFlowBin[bin] = (BinPtr -> GetOverFlow()) ? true : false;
         int count = BinPtr -> GetCount();
         BinInfo.Count[bin] = count;
         if (IsPassBin) Passes.Count += count; else Fails.Count += count;
         count = BinPtr -> GetFinalCount(FALSE);
         BinInfo.FinalCount[bin] = (add_partial_counts ? (BinInfo.Count[bin] + count) : count);
         if (IsPassBin) Passes.FinalCount += BinInfo.FinalCount[bin]; else Fails.FinalCount += BinInfo.FinalCount[bin];
         ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
         for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            SITE usite = SITE(site);
            count = BinPtr -> GetPerSiteCount(site);
            BinInfo.SiteCount[usite][bin] = count;
            if (IsPassBin) Passes.SiteCount[usite] += count; else Fails.SiteCount[usite] += count;
            count = BinPtr -> GetFinalCount(FALSE, site);
            BinInfo.FinalSiteCount[usite][bin] = (add_partial_counts ? ( BinInfo.SiteCount[usite][bin] + count) : count);
            if (IsPassBin) Passes.FinalSiteCount[usite] += BinInfo.FinalSiteCount[usite][bin]; else Fails.FinalSiteCount[usite] += BinInfo.FinalSiteCount[usite][bin];
         }
      }
      return (ev_RunTime.GetTestInExecution() == false);
   }
    

    struct HWBinStruct
    {
        HWBinStruct() : pass(true),name(""),count(0), siteCount(), finalCount(0),finalSiteCount() {}

        bool pass;
        StringS name;
        unsigned count;
        UnsignedM siteCount;
        unsigned finalCount;
        UnsignedM finalSiteCount;
    };

    StringS GetExprStr(const Expr * expr)
    {
        StringS retVal(UTL_VOID);
        if (expr)
        {
            const char* val = expr->GetValue(NATURAL_FORMAT);
            if (val) // Return UTL_VOID when the name is empty
                retVal = val;
        }
        return retVal;
    }

    bool RunTimeCache::GetBinInfo(HWBinInfoArrayStruct &BinInfo)
    {
        BaseSymbol *obj_list[16384];
        memset( obj_list, 0, sizeof( obj_list ));
        int NSWBins =  EV_GetObjectPtrList (obj_list, 16384, EV_BIN);
        // initialize variables

        typedef std::map<int, HWBinStruct> map_type;
        map_type binMap;

        // The final total bin counts are updated when a Final summary is requested.
        // In the bin struct need to add totalCounts to FinalTotalCounts if the 
        // FinalTotalCounts haven't been updated.
        boolean add_partial_counts = (EV_CURTP->GetUpdateFinal() ? false : true);    // stuff the variables
        for ( int bin = 0; bin < NSWBins; bin ++ )
        {
            EVO_Bin *BinPtr = (EVO_Bin *)obj_list[bin];

            // NULLBINs are not editable and we don't want to log them.
            if (BinPtr == NULL || !BinPtr->GetEditable())
              continue;

            int hwbin = BinPtr -> GetHWBin();
            HWBinStruct & binStruct = binMap[hwbin];

            if (binStruct.name.Length() == 0)
                binStruct.name = GetExprStr(EVO_TestProgData::GetHWBinNameExpr(hwbin));

            binStruct.pass &= (BinPtr -> GetBinType() == EVB_PASS) ? true : false;

            unsigned count = BinPtr -> GetCount();
            binStruct.count += count;

            unsigned finalCount = BinPtr -> GetFinalCount(FALSE);
            
            if (add_partial_counts)
                finalCount += count;

            binStruct.finalCount += finalCount;

            ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
            for ( ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next() )
            {
                SITE usite = SITE(site);

                unsigned siteCount = BinPtr -> GetPerSiteCount(site);
                binStruct.siteCount[usite] += siteCount;

                unsigned finalSiteCount = BinPtr -> GetFinalCount(FALSE, site);
                if (add_partial_counts)
                    finalSiteCount += siteCount;

                binStruct.finalSiteCount[usite] += finalSiteCount;
            }
        }
        size_t NHWBins = binMap.size();
        BinInfo.NumBins = NHWBins;
        BinInfo.BinName.Resize(NHWBins, SV_CONTENT_LOSE);
        BinInfo.Description.Resize(NHWBins, "");
        BinInfo.BinNumber.Resize(NHWBins, -1);
        BinInfo.Count.Resize(NHWBins, 0);
        BinInfo.SiteCount.Resize(NHWBins, 0);
        BinInfo.FinalCount.Resize(NHWBins, 0);
        BinInfo.FinalSiteCount.Resize(NHWBins, 0);

        map_type::iterator it = binMap.begin(), end = binMap.end();
        for(int indx = 0;it != end; ++it, ++indx)
        {
            BinInfo.BinName[indx] = it->second.name;
            BinInfo.Description[indx] = it->second.pass ? "PASS" : "FAIL";
            BinInfo.BinNumber[indx] = it->first;
            BinInfo.Count[indx] = it->second.count;
            BinInfo.SiteCount.SetValue(indx, it->second.siteCount);
            BinInfo.FinalCount[indx] = it->second.finalCount;
            BinInfo.FinalSiteCount.SetValue(indx, it->second.finalSiteCount);
        }

        return(ev_RunTime.GetTestInExecution() == false);
    }

   bool RunTimeCache::GetWaferInfo(WaferInfoStruct &Info)
   { UTL_TRACE_OBJECTS_NONCONST();
       EVO_WaferDescriptor *WD = (EVO_WaferDescriptor *) EV_CURTP -> GetActiveWaferMap();
       if (WD != NULL) {
          Info.DeviceName = EV_CURTP -> GetDevice();
          Info.LotID = EV_CURTP -> GetLotId();
          Info.WaferID = EV_CURTP -> GetWaferId();
          Info.NumDie = WD -> NumberOfDie();
          Expr *ee = WD -> GetDieXExpr();
          Info.NumXPoints = ((ee != NULL) && (ee -> GetIntValue() != TR_NO_INT)) ? ee -> GetIntValue() : 0;
          ee = WD -> GetDieYExpr();
          Info.NumYPoints = ((ee != NULL) && (ee -> GetIntValue() != TR_NO_INT)) ? ee -> GetIntValue() : 0;
          Info.NumTested = WD -> GetNumTested();
          Info.Comment = WD -> GetComment();
          Info.SubstrateType = WD -> GetSubstrateType();
          if (WD -> IsWaferSubstrate()) {
              Info.NumXDie = UTL_VOID;
              Info.NumYDie = UTL_VOID;
          }
          else {
              ee = WD -> GetNumXDieExpr();
              Info.NumXDie = ((ee != NULL) && (ee -> GetIntValue() != TR_NO_INT)) ? ee -> GetIntValue() : 0;
              ee = WD -> GetNumYDieExpr();
              Info.NumYDie = ((ee != NULL) && (ee -> GetIntValue() != TR_NO_INT)) ? ee -> GetIntValue() : 0;
          }

          int npoints = WD -> GetNumPoints();
          EVW_WaferPoint *PArr = WD -> GetPoints();
          if (PArr == NULL)
             npoints = 0;
          Info.Points.NumPoints = npoints;
          Info.Points.XCoord.Resize(npoints, -1);
          Info.Points.YCoord.Resize(npoints, -1);
          Info.Points.SWBinNumber.Resize(npoints, -1);
          Info.Points.HWBinNumber.Resize(npoints, -1);
          Info.Points.SerialNumber.Resize(npoints, -1);
          Info.Points.Stat.Resize(npoints, UTL::TM_NOTEST);
          Info.Points.SiteNumber.Resize(npoints, 0);
          int npass = 0, nfail = 0, nretest = 0;
          for (int ii = 0; ii < npoints; ii++) {
             Info.Points.XCoord[ii] = PArr[ii]. GetXCoord();
             Info.Points.YCoord[ii] = PArr[ii]. GetYCoord();
             Info.Points.SWBinNumber[ii] = PArr[ii]. GetSWBin();
             Info.Points.HWBinNumber[ii] = PArr[ii]. GetHWBin();
             Info.Points.SerialNumber[ii] = PArr[ii]. GetSerialN();
             ev_wfr_TestState st = PArr[ii]. GetState();
             if (st == EV_WaferPass) {
                Info.Points.Stat[ii] = UTL::TM_PASS;
                npass++;
             }
             else if (st == EV_WaferFail) {
                Info.Points.Stat[ii] = UTL::TM_FAIL;
                nfail++;
             }
             if (PArr[ii]. GetRetestFlag())
                nretest++;
             Info.Points.SiteNumber[ii] = (int)PArr[ii]. GetSite();
          }
          Info.NumPasses = npass;
          Info.NumFails = nfail;
          Info.NumRetested = nretest;
          Info.TestYield = (Info.NumTested > 0) ? (double(npass) / double(Info.NumTested)) * 100.0 : 0.0;
	  Info.TestYield.SetUnits("%");
          Info.NormalizedYield = (Info.NumDie > 0) ? (double(npass) / double(Info.NumDie)) * 100.0 : 0.0;
	  Info.NormalizedYield.SetUnits("%");
          return true;
       }
      return false;
   }

   StringS1D RunTimeCache::GetActiveTestBlockTagNames(const StringS &argName)
   { UTL_TRACE_OBJECTS_NONCONST();
       StringS1D retVal(UTL_VOID);
       UUT_Block *blk = ev_RunTime.GetActiveTestBlock();
       if (blk != NULL)
       {
            int index = blk->GetArgIndex((const char *)argName);
            if ( index < 0 )
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter.", NULL,
                                 __FILE__, __LINE__ );
                return retVal;
            }

            int size = blk->GetArgArrayLen(index);
            if ( size >= 0 )
            {
                retVal.Resize(size,SV_CONTENT_LOSE);
                for ( int it = 0; it < size; ++it )
                {
                    retVal[it] = blk->GetArrayOfGroupTagName(index,it);
                }
            }
       }

       return retVal;
   }


   bool RunTimeCache::GetTSRInformation(TSRInfoStruct &TSRInfo)
   { UTL_TRACE_OBJECTS_NONCONST();
      if (UTLTsrDatabase::GetTSR().GetTSREnable()) {
         UTLTsrDatabase::GetTSR().StuffData(TSRInfo);
         return true;
      }
      return false;
   }

   bool RunTimeCache::GetTSREnable()
   { UTL_TRACE_OBJECTS_NONCONST();
	return UTLTsrDatabase::GetTSR().GetTSREnable();
   }

   void RunTimeCache::SetTSREnable(bool Enable, bool UseDefault)
   { UTL_TRACE_OBJECTS_NONCONST();
  	UTLTsrDatabase::GetTSR().SetUserEnable(Enable, UseDefault);
   }

   bool RunTimeCache::TestForLicenseFeature(const StringS &Feature, const UnsignedS & NumLicenses)
   { UTL_TRACE_OBJECTS_NONCONST();
      auto count = GetCheckedOutLicenses(Feature);
      return (count >= NumLicenses);
   }

   int RunTimeCache::GetNumberOfLicensedBoards(const StringS &Feature)
   { UTL_TRACE_OBJECTS_NONCONST();
      return 0;
   }


    // Will return the total number of licenses checked out for
    // specified feature.
    UnsignedS RunTimeCache::GetCheckedOutLicenses(const StringS &Feature)
    {
        return stgcore::Licensing::NumberOfKeysCheckedOut(static_cast<const char *>(Feature));
    }

    // Test and get a license with no capability to do administration
    // on the checkout. This is provided as a simple interface that will
    // both test and checkout as needed. The checkout will be released
    // at unload of the test program. Will return the number of licenses
    // checked out or will return zero indicating the license(s) were not
    // available.
    UnsignedS RunTimeCache::TestAndCheckoutLicense(const StringS &Feature, const UnsignedS & NumLicenses)
    {
        if (stgcore::Licensing::TestAndCheckout(static_cast<const char *>(Feature), NumLicenses))
            return stgcore::Licensing::NumberOfKeysCheckedOut(static_cast<const char *>(Feature));
        return 0;
    }

    // Will test if the feature and amount is checked out and if not will
    // will checkout the feature and return a value (called a CheckoutId) 
    // representing the allocation that can be used in the methods below.
    // If the allocation is not successful this will return UTL_VOID.
    StringS RunTimeCache::CheckoutLicense(const StringS &Feature, const UnsignedS & NumLicenses)
    {
        auto checkout = stgcore::Licensing::CheckoutSWLic(static_cast<const char *>(Feature), NumLicenses);
        if (!checkout)
            return UTL_VOID;
        return checkout.value.c_str();
    }

    // Will modify a previous checkout without losing the already checked
    // out licenses that need to remain unless the server has had
    // changes made that reduce the total available licenses.
    BoolS RunTimeCache::ModifyCheckout(const StringS & CheckoutId, const UnsignedS & NewNumLicenses)
    {
        if (CheckoutId == UTL_VOID)
            return false;
        return stgcore::Licensing::ModifyCheckout(std::string(static_cast<const char *>(CheckoutId)), NewNumLicenses);
    }

    // Will release a previous checkout.
    BoolS RunTimeCache::ReleaseLicense(const StringS & CheckoutId)
    {
        if (CheckoutId == UTL_VOID)
            return false;
        return stgcore::Licensing::ReleaseCheckout(std::string(static_cast<const char *>(CheckoutId)));
    }

    // Will return the Feature and number of license of a previous
    // checkout.
    RunTimeCache::LicenseInfoStruct RunTimeCache::GetLicenseInfo(const StringS & CheckoutId)
    {
        RunTimeCache::LicenseInfoStruct ret {};
        if (CheckoutId == UTL_VOID)
        {
            ret.Feature = UTL_VOID;
            ret.LicenseNum = UTL_VOID;
            return ret;
        }
        auto pair = stgcore::Licensing::GetCheckoutInfo(std::string(static_cast<const char *>(CheckoutId)));
        ret.Feature = pair.first.c_str();
        ret.LicenseNum = pair.second;
        return ret;
    }



   static std::vector<ArrayOfBasicVar> StorageData;
   static std::map<std::string, int> KeyLookup;

   ArrayOfBasicVar &RunTimeCache::GetStorageData()
   { UTL_TRACE_OBJECTS_NONCONST();
      if (StorageData.size() < 1)
	StorageData.resize(1);
      return StorageData[0];
   }

   int RunTimeCache::GetDataIndexFromKey(const StringS &Key)
   { UTL_TRACE_OBJECTS_NONCONST();
      const char *key = (const char *)Key;
      if ((key != NULL) && (strlen(key) > 0)) {
         std::map<std::string, int>::iterator it1 = KeyLookup.find(key);
         if (it1 != KeyLookup.end())
             return (*it1).second;
      }
      return -1;
   }

   ArrayOfBasicVar &RunTimeCache::GetStorageData(const StringS &Key)
   { UTL_TRACE_OBJECTS_NONCONST();
      const char *key = (const char *)Key;
      if ((key != NULL) && (strlen(key) > 0)) {
         std::map<std::string, int>::iterator it1 = KeyLookup.find(key);
         int loc = -1;
         if (it1 == KeyLookup.end()) {
            loc = StorageData.size();
            if (loc == 0)
               loc = 1;			// index zero reserved for Global data
            StorageData.resize(loc+1);
            KeyLookup[key] = loc;
         }
         else
            loc = (*it1).second;
         return StorageData[loc];
      }
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "RunTime.GetStorageData(Key) - Invalid key string.", NULL, __FILE__, __LINE__ );
      return GetStorageData();			// need somthing to keep the compiler happy
   }

   bool RunTimeCache::IsPrivateContext()
   {
      return !stgcore::PrivacyWrappers::IsDisplayAccessAllowedInContext();
   }


   void RunTimeCache::EnableDerivedPrivacyUpdate() 
   { 
       EV_CURTP->UserEnableDerivedPrivacyUpdate();
   }

   void RunTimeCache::DisableDerivedPrivacyUpdate()
   {
       EV_CURTP->UserDisableDerivedPrivacyUpdate();
   }

   RunTimeCache::ScopedDisableDerivedPrivacyUpdate::ScopedDisableDerivedPrivacyUpdate(bool updateOnDestruction)
   {
        this->updateOnDestruction = updateOnDestruction;
        callEnableOnDestruction = EV_CURTP->UserDerivedPrivacyUpdateEnabled();
        DisableDerivedPrivacyUpdate();
   }

   RunTimeCache::ScopedDisableDerivedPrivacyUpdate::~ScopedDisableDerivedPrivacyUpdate()
   {
        if (callEnableOnDestruction)
            EnableDerivedPrivacyUpdate();
        if (updateOnDestruction)
            EV_CURTP->UpdateDerivedPrivacy();
   }

   bool RunTimeCache::Breakpoint(const char *name, const char *text)
   {
      return EV_CURTP->GetBreakpointCore()->Break(name, text);
   }

   bool RunTimeCache::BreakpointActive(const char *name)
   {
      return EV_CURTP->GetBreakpointCore()->Test(name);
   }

   void RunTimeCache::RegisterBreakpoint(const char *name)
   {
      EV_CURTP->GetBreakpointCore()->RegisterBreakpoint(name);
      EV_CURTP->GetBreakpoints()->AddNewBreakpoint(name, false);
   }

   bool RunTimeCache::LimitStructActive(const LimitStruct &limit)
   { UTL_TRACE_OBJECTS_NONCONST();
      if (!limit.Valid()) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter limit.",
                         NULL, __FILE__, __LINE__);
         return false;
      }

      UUT_Block *block = ev_RunTime.GetActiveTestBlock();
      if (!block)
        return false;

      UTL_UTest *utest = block->GetParent();
      if (utest)
        utest->RegisterTestNumber(block->GetBlockNumber(), limit.GetTestNumber(), 
               (utl_LimitStruct *)utl_ObjectAccessor::instance().GetHdr(limit).LO.Ptr);

      return limit.Activated();
   }

   ExecutionModeS RunTimeCache::GetCurrentExecutionMode()
   { UTL_TRACE_OBJECTS_NONCONST();
      if (Is100PCQARunning)
         return QA_EXECUTION;
      if (IsILQARunning)
         return ILQA_EXECUTION;
      return NORMAL_EXECUTION;
   }

   //--------------------------------------------------------------------------
   void RunTimeCache::RegisterCharacterizationResult(const char* ResultName, bool Enable)
   { UTL_TRACE_OBJECTS_NONCONST();
       UUT_Block *block = ev_RunTime.GetActiveTestBlock();
       if (block != NULL) {
	   block->RegisterCharacterizationResultEnable(ResultName, Enable);
       }
   }

   //--------------------------------------------------------------------------
   bool RunTimeCache::GetCharacterizationResultEnable(const char* ResultName)
   { UTL_TRACE_OBJECTS_NONCONST();
       bool result = false;
       if (UTLDatalogMethod::CHARACTERIZATION_OFF != UTLDatalogMethod::GetCharacterizationMode()) {
	   UUT_Block *block = ev_RunTime.GetActiveTestBlock();
	   if (block != NULL) {
	       result = block->GetCharacterizationResultEnable(ResultName);
	   }
       }
       return result;
   }

} // namespace UTL
//==============================================================================


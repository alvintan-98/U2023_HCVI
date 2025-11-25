//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Don Organ
// Module: TestSpace_TRIL.cxx
// Created:Aug 27, 1993
// Description:
// - split out from TestSpace.cxx as part of the StagedBuild project.
//

#include <Plot.hxx>
#include <TestProg.hxx>

boolean EVO_TestSpaceExpr::
ReadyForStorage() const
{
   double value = DataGen.GetValue(EV_CURTP->GetDisplayableSite());
   return boolean((value != TR_NO_FLOAT)
                  && (value != BAD_FLOAT_NUMBER));
}

#if PHASE_EXEC_LIB  
#include <RunTimeData.hxx>
#include <etic/EVe_Sites.hxx>
#include <EV_RuntimeParamCheck.hxx>
#endif

boolean EVO_TestSpace::
SetupDataHolder(const EVO_Coord &max)
// Note that this is called *BEFORE* ExecPrep, and sets up all information
// forthe data holder (i.e. the number of elements and the type of each
// element).
{
   TR_DEBUG2(PLOT,BIT_6,FALSE,
             "ENTER EVO_TestSpace::SetupDataHolder(dim_info=%s),this=%s",
             max.Print(),Id());

   EV_ASSERT0(max.GetIntVolume() > 0,
              "Not enough elements to set up!!!");

   boolean rval = TRUE;
   DataHolder.ZapDataSpaces();
   TestSpaceStatus.ResetBit(EVP_TestSpaceStatus::Executable);
   for (int data_space = 0;
        rval && (data_space < NumTestSpaceExprs);
        data_space++)
   {
      Expr &expr	   = GetDataGen(data_space);
      ExprType plot_type = expr.GetType();
      GetTestSpaceExprPtr(data_space)->ResetBit(EVP_DataGenStatus::Writable);
      EVO_Plot* parent = (EVO_Plot*)Parent.dref();
      
      if (TestSpaceStatus.IsBitSet(EVP_TestSpaceStatus::UsePatCntOnFail))
         plot_type.SetType(EXPR_INTEGER);
      else if (TestSpaceStatus.IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls))
         plot_type.SetType(EXPR_BOOLEAN);
      else if ((parent->GetPlotMode() == EVO_Plot::BINARY_PLOT)
               || (parent->GetPlotMode() == EVO_Plot::BINARY_WITH_EDGE_DETECT)
               || (TR_DEBUG(PLOT, BIT_31, FALSE)))
      {
          plot_type.SetType(EXPR_INTEGER);
      }

      if (expr.GetFundementalType() == EXPR_NONE)
         // Need to set the type of the data gen expression
         // without fixing it to a specific type.
         // HELP: is there a better way than this?
      {
         ExprType& etype = expr.GetExprType(); 
         etype	    = plot_type;
      }
	
      if (GetTestSpaceExprPtr(data_space)->ReadyForStorage() ||
          TestSpaceStatus.IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls))
         // Either the data gen expression needs to be valid, or
         // we use the last test rtls exec. In either one of
         // those conditions, it is safe to continue executing
         // the plot.
      {
         TR_DEBUG3(PLOT,BIT_7,FALSE,
                   "\tSetting up data space %d with type=%s,dim=%s",
                   data_space,plot_type.PrintType(), max.Print());
         if ((DataHolder.ChangeDataSpaceType(plot_type, data_space) &&
              DataHolder.ChangeDataSpaceMaxPoint(max, data_space)))
         {
            GetTestSpaceExprPtr(data_space)->SetBit(EVP_DataGenStatus::Writable);
         }
         else
         {
            if (!tr_error_handler (YES_NO, PLOT, TR,
                                   "BAD_DATA_GEN", 0, __FILE__, __LINE__,
                                   EV_NS(expr.GetString()), EV_NS(plot_type.PrintType())))
            {
               rval = FALSE;
            }
         }
      }
      else
         rval = FALSE;
   }
   if (rval)
      TestSpaceStatus.SetBit(EVP_TestSpaceStatus::Executable);
   TR_DEBUG3(PLOT,BIT_6,FALSE,
             "EXIT  EVO_TestSpace::SetupDataHolder(max=%s)=%d,this=%s",
             max.Print(),rval,Id());
   return rval;
}

#if PHASE_EXEC_LIB  
void EVO_TestSpace::
PreloadExecute()
{
   EVO_Test *test = GetTest();
   if (test != NULL)
   {
      EntryMcl.UnReduce();
      ExitMcl.UnReduce();

      test->ExecEntryObjects();
      EntryMcl.Execute();

      test->Plot (TestMethods);

      test->ExecExitObjects();
      ExitMcl.Execute();
   }
}

boolean EVO_TestSpace::
ExecPrep()
{
   boolean rval = TRUE;
   // Check to make sure that you are at a valid context */
//    FlowNode *fn      = ev_RunTime.GetFlowNode();
   EVO_FlowNode* nfn = ev_RunTime.GetEVOFlowNode(); 
   if (nfn == NULL)
      // Not at a valid context (i.e. a breakpoint
   {
      EV_WARNING0(0,"Can't execute a plot unless at a breakpoint");
      rval = FALSE;
   }
   else
   {
      if (TestSpaceStatus.IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls))
      {
         rval = EVO_Plot::LastTestValid();
         if (rval)
         {
            EV_CURTP->GetPTRanges().AddParent(EntryMcl);
            nfn->GetEntryMcl().AddParent(EntryMcl);
            nfn->GetExitMcl().AddParent(ExitMcl);
            EV_Mcl *SetupMcl = NULL;
            if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0) {
               SetupMcl = ev_RunTime.GetDigitalMcl ();          /* Digital context (PSeq, PatSetup, Msd) */
               if (SetupMcl != NULL)
                  SetupMcl -> AddParent (EntryMcl);
            } // if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0)
            SetupMcl = ev_RunTime.GetColumnSetupMcl ();         /* Column or Block Levels */
            if (SetupMcl != NULL)
                SetupMcl -> AddParent (EntryMcl);
         }
         else
            EV_WARNING0(0,"Can't execute last rtls, not a test rtls");
      }
      else
         // Means that we're executing a test object
      {
         EVO_Test *test = GetTest();
         if (test) {
            EV_CURTP->GetPTRanges().AddParent(EntryMcl);
            test->GetEntryMcl().AddParent(EntryMcl);
            test->GetExitMcl().AddParent(ExitMcl);
            if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0) {
               EV_Mcl *SetupMcl = ev_RunTime.GetDigitalMcl ();  /* Digital context (PSeq, PatSetup, Msd) */
               if (SetupMcl != NULL)
                  SetupMcl -> AddParent (EntryMcl);
            } // if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0)
         }
         else
         {
            EV_WARNING0(0, "NULL Test group object, no test to execute");
         }
      }
   }
   return rval;
}

void EVO_TestSpace::
ExecCleanUp()
{
//    FlowNode *fn = ev_RunTime.GetFlowNode();
   EVO_FlowNode* nfn = ev_RunTime.GetEVOFlowNode(); // remove old flow way 3-27-95 VG
   EV_ASSERT0(nfn != NULL, "Illegal context during plot cleanup, the flownode is not valid.");
   if (TestSpaceStatus.IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls))
   {
      EV_CURTP->GetPTRanges().DelParent(EntryMcl);
      nfn->GetEntryMcl().DelParent(EntryMcl);
      nfn->GetExitMcl().DelParent(ExitMcl);
      EV_Mcl *SetupMcl = NULL;
      if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0) {
         SetupMcl = ev_RunTime.GetDigitalMcl ();
         if (SetupMcl != NULL)
            SetupMcl -> DelParent (EntryMcl);
      } // if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0)
      SetupMcl = ev_RunTime.GetColumnSetupMcl ();
      if (SetupMcl != NULL)
          SetupMcl -> DelParent (EntryMcl);
   }
   else
   {
      EVO_Test* test = GetTest();
      if (test != NULL)
      {
         EV_CURTP->GetPTRanges().DelParent(EntryMcl);
         test->GetEntryMcl().DelParent(EntryMcl);
         test->GetExitMcl().DelParent(ExitMcl);
         if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0) {
            EV_Mcl *SetupMcl = ev_RunTime.GetDigitalMcl ();
            if (SetupMcl != NULL)
               SetupMcl -> DelParent (EntryMcl);
         } // if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0)
      }
   }
}

boolean EVO_TestSpace::
Execute(const EVO_Coord &coord, int AxisPost)
{
   TR_DEBUG2(PLOT, BIT_6, FALSE, "ENTER EVO_TestSpace::Execute(), this = %08x,%s",
             this,Id());

   boolean rval = FALSE;
   if (TestSpaceStatus.IsBitSet(EVP_TestSpaceStatus::Executable))
   {
      // first execute the test object
      EntryMcl.Execute();
      // by now this is reduced if it should be
      
      boolean paramCheck = EV_RuntimeParamCheck::GetCheckFail();

      boolean last_test_rtls_result = FALSE;
      int fail_pat_cnt	      = 0;

      if (TestSpaceStatus.IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls) == FALSE)
      {
         EVO_Test *test = GetTest();
         if (test != NULL)
         {
            EV_RuntimeParamCheck::SetCheckFail(false); // init to no fails
            EV_RuntimeParamCheck::SetCheckFlag(false); // suppress errors
            test->Plot (TestMethods);
            if (EV_RuntimeParamCheck::GetCheckFail())
	       paramCheck = TRUE;
            EV_RuntimeParamCheck::SetCheckFlag(true);

            // The test method might disable the active sites on a failing
            // condition, so reset it here to make sure that the next time
            // through everything is OK.
            force_active_sites(EV_CURTP->GetDisplayableSite());
            ev_RunTime.SetActiveSite(EV_CURTP->GetDisplayableSite());
         }
      }
      else
      {
         EVP_PlotStatus status = ((EVO_Plot*)Parent.dref())->GetStatus();
         if (status.IsBitSet(EVP_PlotStatus::SinglePointExec))
         {
            last_test_rtls_result = EVO_Plot::ExecLastTestComplete();
            EVO_Plot::DatalogLastTest();
            // Maybe do some datalogging here, but only if we're in single
            // point execution mode. This is here only to support rtls
            // execution (not etic). For etics, ExecLastTestComplete should
            // do the datalogging as necessary.
         }
         else
         {
            last_test_rtls_result = EVO_Plot::ExecLastTest();
         }
      }

      // This needs to happen after the above tests!!!!
      if (TestSpaceStatus.IsBitSet(EVP_TestSpaceStatus::UsePatCntOnFail))
         fail_pat_cnt = EVO_Plot::LastTestCount();

      ExitMcl.Execute();
      // by now this is reduced if it should be

      // now generate the data and store it in its
      // corresponding data area 
      int num_data_spaces = GetNumDataSpaces();
      int PointRes = TR_NO_INT;
      for (int data_space = 0; data_space < num_data_spaces; data_space++)
      {
         SetCheckParam( data_space, coord, paramCheck );
        
         EVO_TestSpaceExpr *texp = GetTestSpaceExprPtr(data_space);
         if (texp->IsBitSet(EVP_DataGenStatus::Writable))
         {
            if (TestSpaceStatus.IsBitSet (EVP_TestSpaceStatus::UseLastTestRtls))
            {
               if (TestSpaceStatus.IsBitSet
                   (EVP_TestSpaceStatus::UsePatCntOnFail))
               {
                  if (last_test_rtls_result == ev_False) {
                     DataHolder.SetValue(fail_pat_cnt, coord,data_space);
		     if (PointRes == TR_NO_INT)
			PointRes = fail_pat_cnt;
		  }
                  else {
                     DataHolder.SetValue(INT_MAX,coord,data_space);
		     if (PointRes == TR_NO_INT)
			PointRes = fail_pat_cnt;
		  }
               }
               else
               {
                  TR_DEBUG3(PLOT,BIT_7,FALSE,
                            "\tStoring %d at %s,%d",
                            last_test_rtls_result,
                            coord.Print(),data_space);
                  DataHolder.SetValue(last_test_rtls_result,
                                      coord,data_space);
		  if (PointRes == TR_NO_INT)
		     PointRes = last_test_rtls_result;
               }
            }
            else
            {
               ev_SiteNumber site = EV_CURTP->GetDisplayableSite();
	       double PointValue;
               Expr &ee = GetDataGen(data_space);
               switch(ee.GetFundementalType())
               {
                  case EXPR_REAL:
                  case EXPR_ANY_REAL:
                  case EXPR_RATIO:
                  case EXPR_FS_RATIO:
                  case EXPR_EXP_RATIO:
                  case EXPR_DB:
                  case EXPR_DB_UNKNOWN_REFERENCE:
                  case EXPR_PIN:
                  case EXPR_ENUM:
                  case EXPR_INTEGER:
                  TR_DEBUG4(PLOT,BIT_7,FALSE,
                            "\tStoring %s=%g at %s,%d",
                            ee.GetValue(NATURAL_FORMAT,site),
                            ee.GetValue(site),
                            coord.Print(),
                            data_space);
		  PointValue = ee.GetValue(site);
                  DataHolder.SetValue(PointValue,
                                      coord,data_space);
		  if (PointRes == TR_NO_INT)
		     PointRes = (int) PointValue;
                  break;
                  case EXPR_BOOLEAN:
                  {
                     TR_DEBUG4(PLOT,BIT_7,FALSE,"\tStoring %s=%d at %s,%d",
                               ee.GetValue(NATURAL_FORMAT,site),
                               (boolean)ee.GetValue(site),
                               coord.Print(),
                               data_space);
                     TR_DEBUG4(PLOT,BIT_7,FALSE,
                               "\tStoring %s=%d at %s,%d",
                               ee.GetValue(NATURAL_FORMAT,site),
                               (int)ee.GetValue(site),
                               coord.Print(),
                               data_space);
                     boolean val	= (boolean)ee.GetValue(site); 
                     if (TestSpaceStatus.IsBitSet
                         (EVP_TestSpaceStatus::UsePatCntOnFail))
                     {
                        if (val == ev_False)
                        {
                           DataHolder.SetValue(fail_pat_cnt, coord,data_space);
		  	   if (PointRes == TR_NO_INT)
		     	      PointRes = fail_pat_cnt;
                        }
                        else
                           DataHolder.SetValue(INT_MAX,coord,data_space);
                     }
                     else
			{
                           DataHolder.SetValue(val,coord,data_space);
		  	   if (PointRes == TR_NO_INT)
		     	      PointRes = val;
			}
                  }
                  break;
                  default:
                  tr_assert(0);
               }
            }
         }
      }
      if ((AxisPost) && (((EVO_Plot*)Parent.dref())->SinglePointExec() == FALSE) && (PointRes != TR_NO_INT))
      {
	 ev_RunTime.SetVariancePointResult(PointRes);
         ((EVO_Plot*)Parent.dref())->ExecutePostProcess();
      }

      rval = TRUE;
   }
   TR_DEBUG2(PLOT, BIT_6, FALSE,
             "EXIT  EVO_TestSpace::Execute()=%s, this = %s",
             BooleanName(rval),Id());
   return rval;
}
#endif

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

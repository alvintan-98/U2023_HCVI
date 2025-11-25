////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1997 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: ev_bft_array.cxx
// Created: Oct 15, 1997
// Description:
//             Class to represent an array of ev_bft objects.
//
// History:
//           10/15/97   -mpb- Moved the ev_bft_array code to this file from ev_bft.cxx
//           2006/05/15 -mpb- SPR 107958 - Added code for concurrent test support.
//           2007/12/14 -mpb- SPR 117649 - Added write to PEDHIDEL for PECHS cards.
//
////////////////////////////////////////////////////////////////////////////////////
#if !defined(PRIMITIVES_H)
#endif

#if !defined(TESTER_STRUCT_H)
#endif

#if !defined(__EV_BFT_H__)
#include <ev_bft.h>
#endif


#if !defined(FIFO_H)
#endif

#if !defined(PACKET_H)
#endif

#if defined(TPA)
#if !defined(TPA_CONTEXT_H)
#include <tpa_context.h>
#endif

#if !defined(STANDARD_CAL_H)
#endif

#if !defined(EV_STORED_STATE_H)
#include <ev_stored_state.h>
#endif

#if !defined(__HWP_H__)
#endif
#endif  //if defined(TPA)

#if !defined(TPA_H)
#endif

/*************************************************************************/
/**									**/
/**	The Operations below are only needed by the TPA to manage	**/
/**	data in the BFT. 						**/
/**									**/
/*************************************************************************/
#if defined(TPA)

ev_bft_array::
~ev_bft_array()
{
   TR_DEBUG1(EV_CAL_DEBUG, BIT_11, 0, 
             "~ev_bft_array(): Size = %d",List.size());

   /* get the address of the array of bft pointers */ 

   for(int cnt = (List.size() - 1); cnt >= 0; cnt--)
   {
      ev_bft_Norm *ptr = (ev_bft_Norm *) List[cnt];
      if (ptr != NULL) /* something there */
      {
         delete ptr;
      }
   }
}


/***** ev_bft_array::AllocateCal *****/
/* Allocate a BFT specified by CalID */
void ev_bft_array::
AllocateCal(int CalID, EVc_BFT_Type type)
{
   if (List[CalID] == 0)
   {	/* if not already there */
      ev_bft *ptr;
      if (type == EVc_BFT_COMP)
         ptr = new ev_bft_Comp;
      else
         ptr = new ev_bft_Norm;
      ptr->calID(CalID);
      ptr->initArrayPtr(*this);
//      ev_bft_Norm *ptr = new ev_bft_Norm(CalID);  /* create a bft */

      TR_DEBUG2(EV_CAL_DEBUG, BIT_11, 0,
                "ev_bft_array::AllocateCal(CalID = %d, object = %08x) ",
                CalID, ptr);
      List[CalID] = ptr;	/* store the value in the list */
   }
}
	

/***** ev_bft_array::DeallocateCal *****/
/* Deallocate a BFT specified by CalID */
void ev_bft_array::
DeallocateCal(int CalID)
{
//   EV_ASSERT0(CalID != STD_CAL_ID, "ev_bft_array::DeallocateCal-- Trying to Deallocate 0!");
   if (List[CalID] != 0)
   {	/* if already there */
      ev_bft *ptr = (ev_bft *) List[CalID];

      TR_DEBUG2(EV_CAL_DEBUG, BIT_11, 0,
                "ev_bft_array::DeallocateCal(CalID = %d, object = %08x) ",
                CalID, ptr);
      delete ptr;	/* delete it */
   }
}


/***** ev_bft_array::SetCal *****/
/* Allocate a new BFT (if needed),
   set the current BFT pointer (cxt->CurrentFocusCal) to the given CalID,
   call MakeReady to update the tester hardware
   and return the CalID */
int ev_bft_array::
SetCal(int CalID, boolean ForceRTD, int32 FlowNodeHandle)
{
   TR_DEBUG1(EV_CAL_DEBUG, BIT_9, 0, "ev_bft_array::SetCal(CalID = %d)",CalID);

   AllocateCal(CalID);	/* allocate if not already there */

   if (!IsFinished(CalID))
   {
      EV_WARNING1(CalID == 0,
                  "Trying to use an unfinished calibration table (%d). Reset to standard calibration", 
                  CalID);
      CalID = 0;
   }
   EV_ASSERT0(cxt != NULL, "ev_bft_array::SetCal() No context yet !");

   cxt->CurrentFocusCal = (ev_bft *) List[CalID];	/* set the current cal pointer */

   TR_DEBUG2(EV_CAL_DEBUG, BIT_9, 0,
             "ev_bft_array::SetCal(CalID = %d) setting Current_Cal to 0x%08x",
             CalID, cxt->CurrentFocusCal);

   if (InStoredStateMode)         /* if we are recoreding Stored States */
   {
      EV_ASSERT0(Current_SS_Open != NULL,"ev_bft_array::SetCal() No Stored States");
      Current_SS_Open->SetCal(CalID);
   }
   else
   {
      ev_scal.LoadHWCal (CalID);
      ev_conf.UpdateRTD (ForceRTD, FlowNodeHandle);
      LastCalTabID = CalID;
   }

   return(CalID);
}
	
/*****  ev_bft_array::Finished *****/
/* If the BFT specified by CalID is null, allocate it,
   mark the specified BFT as being finished and ready for use */
void ev_bft_array::
Finished(int CalID)
{
   TR_DEBUG1(EV_CAL_DEBUG, BIT_6, 0, "ev_bft_array::Finished(%d)", CalID);

   ev_bft_Norm *ptr = (ev_bft_Norm *) List[CalID];


//2006/05/16 -mpb-  I don't think the proper behavior here is to allocate a BFT.
//                  That being said, this behavior is counted on in the constructor
//                  for the tp_rec_t class.
//                  I was going to add this assert but it always happens because the
//                  tp_rec_t constructor blindly calls ev_bft_array::Finished(0) to
//                  create a standard cal object.  I suppose one a better way to do
//                  this would be to assert for any CalID > 0, i.e. non-standard cal.
//   EV_ASSERT1(ptr!=(ev_bft *) NULL,"ev_bft_array::Finished() CalID %d no yet created", CalID);

   if (ptr == (ev_bft_Norm *) NULL)   /* BFT empty?  Allocate it! */
      AllocateCal(CalID);

   ptr = (ev_bft_Norm *) List[CalID];

   //This will set the 'finished' flag in the BFT and mark all Composite
   //BFTs that use this BFT as 'dirty'
   ptr->Finished();

   if (CalID > 0)
      MakeReadyFocus(CalID);
}

/***** ev_bft_array::IsFinished *****/
/*  If the BFT specified by CalID is null, return FALSE,
    otherwise return the status of the specified BFT */
boolean ev_bft_array::
IsFinished(int CalID)
{
   TR_DEBUG1(EV_CAL_DEBUG, BIT_6, 0, "ev_bft_array::IsFinished(%d)", CalID);

   ev_bft_Norm *ptr = (ev_bft_Norm *) List[CalID];

   if (ptr == (ev_bft_Norm *) NULL)    /* an empty bft */
      return(FALSE);	/* not even there yet */

   return(ptr->isFinished());
}

/* To be re-defined for DS later if needed*/
void ev_bft_array::
Adjust(int CalID, reg_names reg, ev_cal_type offset)
{
   TR_DEBUG2(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_array::Adjust(%d, %g)", CalID, offset);

   ev_bft_Norm *ptr = (ev_bft_Norm *) List[CalID];

   EV_ASSERT1(ptr != (ev_bft_Norm *) NULL,"ev_bft_array::Adjust() CalID %d no yet created", CalID);

   ptr->Adjust(reg, offset);
}

/* Get an offset from the BFT */

/***** ev_bft_array::Stuff *****/
/* Stuff an offset into the specified BFT using the bft::Stuff function. */

/* 'CalID' = ID of the BFT
   'mkrnum' is which marker (1-4)
   'event' is which event type
   'pinnum' is which pin
   'inval' is the offset value to be stuffed */
void ev_bft_array::
Stuff(int CalID, int32 pinnum, int32 mkrnum, int32 event, ev_cal_type inval)
{
   if (EV_IsTpaTesterPin(pinnum))
   {
      int real_instance = pinnum - (physical_tpa_number * PinsPerTPA);
      TR_DEBUG5(EV_CAL_DEBUG, BIT_8, 0,
                "ev_bft_array::Stuff(Cal ID %d,  Channel %d,  Marker %d,  Event #%d,  Data Value %g)",
                CalID, pinnum, mkrnum, event, inval);

      ev_bft_Norm *ptr = (ev_bft_Norm *) List[CalID];

//      EV_ASSERT0(CalID != STD_CAL_ID,"ev_bft_array::Stuff... Stuffing to CalID = 0");

      if (ptr == (ev_bft_Norm *) NULL)
      {   /* an empty bft */
         AllocateCal(CalID);
      }

      ptr = (ev_bft_Norm *) List[CalID];
      ptr->Stuff(pinnum, mkrnum, event, inval);
      if(mkrnum == EVc_BFT_PinRTD)
          ev_conf.ResetIfMatch (CalID);
   }
}



/*****  ev_bft_array::MakeReadyFocus *****/
// New function!  This is basically a copy of the MakeReady function in the Standard
// Cal side of the world.  It is used to update the tester Rise / Fall calibration
// registers on the FARM boards after cal tables have been switched.  The only
// difference is that this routine doesn't update the A/B registers as this
// value should remain constant regardless of the Rise / Fall values.
// -mpb- 8/23/95
//
// Changed to generate a StoredState for each loaded site instead of being
// executed as part of the SetCal method. .MED.

void ev_bft_array::
MakeReadyFocus(int CalID)
{
  // add code here for DeltaNT
    ev_bft_Norm *ptr = (ev_bft_Norm *) List[CalID];
//    EV_ASSERT0(CalID != STD_CAL_ID,"ev_bft_array::MakeReadyFocus -- CalID = 0!");

    if (CalID != 0)  //Don't do MakeReadyFocus on StandardCal!
    {
       ptr = (ev_bft_Norm *) List[CalID];
    
       TR_DEBUG1(TIMING_CAL, BIT_25, FALSE, "ev_bft_array::MakeReadyFocus for CalID %d!", CalID);

	EV_Pgid pgid = cxt -> init_dcl_pins;
	if (EV_IsPin (pgid) || EV_IsGroup (pgid))
        {
           ev_SiteInfo SavedSites = cxt -> ActiveSites;
           EV_HWCalHolder &HWCal = ev_scal.GetHWCalHolder ();
           ev_SiteIterator Iter (cxt -> LoadedSites);
           //union ev_union_itc_t itc;
           //itc.word = 0;

           for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
           {
              cxt -> ActiveSites.SetSite (site);
              if (HWCal.Open (CalID))
              {
                 evTestCh TestPin;
                 int Pin;
                 int32 pincnt = 0;
                 TPAPinIterator PinLoop (pgid);
                 while ((Pin = PinLoop.Next ()) != TR_NULL_PIN)
                 {
                    TPASinglePinIterator SLoop (Pin);
                    while ((TestPin = SLoop.Next ()) != TR_NULL_PIN)
                    {
//                       TPASinglePinIterator SLoop (Pin);
                       int t_pin = TestPin.Get ();
                       int testval = 0;  //ptr->Get (FAT1, t_pin, MIN_OFFSET);
                       if (testval != TR_NO_INT)
                       {
                          TR_DEBUG1(TIMING_CAL, BIT_25, FALSE, "Updating new cal values for tester channel %3d", t_pin);

                          writeDiffDriveCal(ptr, t_pin);
                          int32 write_data;
                          /* Do RTD & FPS*/
//                          write_data = 36;
                          tr_float_t RTD_dat = ptr->GetRTD(t_pin);
//			  evWrite (FAPRTD, (evTestCh)t_pin, RTD_dat, 0);
                          if (t_pin < 16)
                             TR_DEBUG3(TIMING_CAL, BIT_25, FALSE, "Channel %3d  RTD = %fnS, FPS = 0x%X", t_pin, RTD_dat * 1e9, write_data);

//                          firstpin = FALSE;
                          pincnt++;
                       }  //If RTD is not TR_NO_INT
                    }  //Pin/Site Loop
                 }  //while pin != NULL
                 HWCal.Close ();
              }  //if HWCal.Open
           }  //Site iterator
           cxt -> ActiveSites.SetSite (SavedSites);
       	}  //If valid pin
    } // If CalID != 0
}

int ev_bft_array::
Size() const
{
    return List.size();
}

//void ev_bft_array::
//buildCompBFT(int calID, int *bftList, int num_cal_ids)
void ev_bft_array::
CreateCompositeBFT(int32 calID, tr_int_array bftList, tr_send_block_size num_cal_ids)
{
   TR_DEBUG2(EV_CAL_DEBUG, BIT_6, 0, "ev_bft_array::CreateCompositeBFT(%d) -  num_cal_ids = %d\n", calID, num_cal_ids);
   ev_bft *ptrComp, *ptrNorm ;
   int cnt, pinNum;

   //If a composite BFT doesn't exist - create one!
   if (List[calID] == 0)
   {
      AllocateCal(calID, EVc_BFT_COMP);
      ptrComp = (ev_bft *)List[calID];
   }
   else
      ptrComp = (ev_bft *)List[calID];

   //Loop through list of BFTs
   for (cnt = 0; cnt < num_cal_ids; cnt++)
   {
      ptrNorm = (ev_bft *)List[bftList[cnt]];
      int normID = ptrNorm->calID();
      ptrComp->registerUser(normID);
      TR_DEBUG2(EV_CAL_DEBUG, BIT_6, 0, "ev_bft_array::CreateCompositeBFT(%d) -  processing calId %d", calID, normID);
      ptrNorm->addUser(calID);  //Register composite BFT with normal BFT
      for (pinNum = 0; pinNum < MAX_TESTER_PINS; pinNum++)
      {
         //If target BFT has valid values for this pin
         if (ptrNorm->Get(pinNum, 0, 0) != TR_NO_FLOAT)
         {
            //Is this pin not already used? OR it is used AND is this pin a 'declared' pin?
            if ((ptrComp->Get(pinNum, 0, 0) == TR_NO_FLOAT) ||
                ((ptrComp->Get(pinNum, 0, 0) != TR_NO_FLOAT) && (ptrNorm->isDeclPin(pinNum) > 0)))
            {
               TR_DEBUG3(EV_CAL_DEBUG, BIT_6, 0, "ev_bft_array::CreateCompositeBFT(%d) -  Adding pin %d from calId %d", calID, pinNum, normID);
               ptrComp->Set_BFT_Ptr(pinNum, normID);  //Add BFT reference for pinNum
            }
         }
      }
   }
   Finished(calID);
}

#endif  //if defined(TPA)

////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by LTX,                 //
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
// Author: ??
// Module: ev_bft.cxx
// Created: ??/??, 1989
// Description:
//             TimeCal class methods for calibration of vernier DACS on the FARMNT boards
//             in the DeltaNT tester.
//
// History:
//            8/12/95 -mpb- Added code for DS BFTs.
//            6-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
//            4/02/99 -mpb- Added code to deal with new BFT members for VBP.
//             000301 -mpb- LTXun09633 - Update ev_bfg::Stuff for VX500.
//             000410 -mpb- LTXun09633 - More VX500 updates.  Removed D50 code.
//             060524 -mpb- SPR 107958 - Update for concurrent test project.
//
////////////////////////////////////////////////////////////////////////////////////


#if !defined(PRIMITIVES_H)
#include <primitives.h>
#endif

#if !defined(TESTER_STRUCT_H)
#include <tester_struct.h>
#endif

#if !defined(__EV_BFT_H__)
#include <ev_bft.h>
#endif

#include <register_names.h>

#if !defined(FIFO_H)
#include <fifo.h>
#endif

#if !defined(PACKET_H)
#include <packet.h>
#endif

#if defined(TPA)

#if !defined(TPA_CONTEXT_H)
#include <tpa_context.h>
#endif

#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif

#if !defined(EV_STORED_STATE_H)
#include <ev_stored_state.h>
#endif

#if !defined(__HWP_H__)
#include <hwp.h>
#endif

#endif

#if !defined(TPA_H)
#include <tpa.h>
#endif

//static ev_cal_type SingleEntryReturn = TR_NO_FLOAT;

void ev_bft_Norm::
DebugDump(FILE *fp, int indent)
{
   if (indent)  ;  //Shut up compiler
	fprintf(fp,"BFT -- CalId = %4d -- ", calID());
	fprintf(fp,"Cal Factors are %s for use\n", EV_NS((isFinished() ? "READY" : "NOT READY")));
	fprintf(fp,"   Min Compare Value = %s \n", EV_NS(feng( MinCompare_Value, 10)));
	fprintf(fp,"   Min Drive Value = %s \n", EV_NS(feng( MinDriver_Value, 10)));
}


/*************************************************************************/
/**									**/
/**	The Operations below are only needed by the TPA to manage	**/
/**	data in the BFT. 						**/
/**									**/
/*************************************************************************/

#if defined(TPA)

/**************************************************************************/
/**************************************************************************/
/**************************** Begin ev_bft code ***************************/
/**************************************************************************/
/**************************************************************************/

ev_bft_Norm::ev_bft_Norm(int Id):  // NOTE:  Default Id is 0 - see ev_bft.h
   ev_bft(Id), //, EVc_BFT_NORM),  //Initialize base class
   MinDriver_Value(TR_NO_FLOAT),
   userList(0, EV_BFT_DEF_BLK, 0),
   maxUsers(0)
{ 
   TR_DEBUG0(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Norm: Constructor");

   int32 ppin, brdnum;
   int32 max_markers = EVc_MAX_TG_DRIVE_MARKERS + EVc_MAX_TG_COMP_MARKERS;

   //Init board-level information
   for (brdnum = 0; brdnum < EVc_MAX_GROUPS; brdnum++)
      ev_bft_farmnt[brdnum] = NULL;

   for (brdnum = 0; brdnum < EVc_MAX_TSINTS; brdnum++)
      ev_bft_tsint[brdnum] = NULL;
   
    for (ppin = 0; ppin < MAX_TESTER_PINS; ppin++)
    {
       for (int32 mkrnum = 0; mkrnum < max_markers; mkrnum++)
          ev_bft_NT[ppin][mkrnum] = NULL;  // Initialize the whole array to NULLs
       ev_bft_misc[ppin] = NULL;
    }  //Pin Loop
}

ev_bft_Norm::~ev_bft_Norm()
{
    TR_DEBUG0(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Norm: Destructor");

    ev_cal_type *tmpptr;
    EVt_BFT_misc *miscptr;
    EVt_BFT_FarmNT *farmptr;
    EVt_BFT_Tsint *tsintptr;
    int32 max_markers = EVc_MAX_TG_DRIVE_MARKERS + EVc_MAX_TG_COMP_MARKERS;
    int32 brdnum;

    for (brdnum = 0; brdnum < EVc_MAX_GROUPS; brdnum++)
    {
       farmptr = ev_bft_farmnt[brdnum];
       if (farmptr != NULL)
       {
          delete farmptr;
          ev_bft_farmnt[brdnum] = NULL;
       }
    }

    for (brdnum = 0; brdnum < EVc_MAX_TSINTS; brdnum++)
    {
       tsintptr = ev_bft_tsint[brdnum];
       if (tsintptr != NULL)
       {
          delete tsintptr;
          ev_bft_tsint[brdnum] = NULL;
       }
    }

    for (int32 ppin = 0; ppin < MAX_TESTER_PINS; ppin++)
    {
       for (int32 mkrnum = 0; mkrnum < max_markers; mkrnum ++)
       {
          tmpptr = ev_bft_NT[ppin][mkrnum];
          if (tmpptr != NULL)  //Is the location allocated?
          {
             delete tmpptr;                   //Delete the memory
             ev_bft_NT[ppin][mkrnum] = NULL;  //NULL the pointer
          }
       }  //Marker Loop

       miscptr = ev_bft_misc[ppin];
       if (miscptr != NULL)
       {
          delete miscptr;
          ev_bft_misc[ppin] = NULL;
       }
    }
}  //ev_bft_Norm::~ev_bft_Norm()

/*****  ev_bft:Get *****/
/* Get an offset from the BFT */

/* 'mkrnum' is which marker (1-4)
   'event' is which event type
   'pinnum' is which pin */
ev_cal_type ev_bft_Norm::
Get(int pinnum, int mkrnum, int event)
{
   TR_DEBUG3(EV_CAL_DEBUG, BIT_4, 0, "ev_bft_Norm::Get(Channel %d, Marker %d, Event %d)", pinnum, mkrnum, event);

   float *tmpptr = ev_bft_NT[pinnum][mkrnum];

   if (tmpptr == NULL)
      return (TR_NO_FLOAT);
   else
      return (tmpptr[event]);
}

tr_float_t ev_bft_Norm::
GetRTD(int pinnum)
{
   EVt_BFT_misc *tmpptr = ((pinnum >= 0) && (pinnum < MAX_TESTER_PINS_ARRAYSIZE)) ? ev_bft_misc[pinnum] : NULL;

   if (tmpptr == NULL)
      return TR_NO_FLOAT;
   else
      return (tmpptr->PinRTD);
}

int ev_bft_Norm::
GetFPS(int pinnum)
{
   EVt_BFT_misc *tmpptr = ev_bft_misc[pinnum];

   if (tmpptr == NULL)
      return (0);
   else
      return (tmpptr->FPS_Tgenx);
}

/***** ev_bft::Stuff *****/
// Stuff an offset into the BFT, allocate the memory if needed
//   'mkrnum' is which marker (1-4)
//   'event' is which event type
//   'pinnum' is which pin
//   'inval' is the offset value to be stuffed
//
void ev_bft_Norm::
Stuff(int32 pinnum, int32 mkrnum, int32 event, ev_cal_type inval)
{
   if (mkrnum < EVc_BFT_MaxMkr)
   {
      TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Norm::Stuff(Channel %3d, Marker %d, Event %d = %g)", pinnum, mkrnum, event, inval);
      float *tmpptr = ev_bft_NT[pinnum][mkrnum];
      int mode_size = EVc_TG_MODE_SIZES[mkrnum];  //Get correct size for mode offset array

      tr_assert ((event >= 0) && (event < mode_size));

      if (tmpptr == NULL)
      {
         //If this pin hasn't been allocated yet, do it!
         ev_bft_NT[pinnum][mkrnum] = new float[mode_size];  //Allocate new mode offset array
         tmpptr = ev_bft_NT[pinnum][mkrnum];                //Re-assign pointer to new memory block
         for (int mdcnt = 0; mdcnt < mode_size; mdcnt++)      //Init all values
            tmpptr[mdcnt] = TR_NO_FLOAT;
      }

      tmpptr[event] = inval;
   }
   else
   {
      switch (mkrnum)
      {
         case EVc_BFT_PS_Tgenx:
         case EVc_BFT_PS_Sync:
#if 0
         case EVc_BFT_MkrDAC:
         case EVc_BFT_MkrDAC2:					// vx125 Ando
         case EVc_BFT_EdgeDAC:
         case EVc_BFT_WFCal:
         case EVc_BFT_WFVern:
         case EVc_BFT_PSDeskewNorm:
         case EVc_BFT_PSDeskewSync:
#endif
         case EVc_BFT_PinRTD:
         case EVc_BFT_FPS_Tgenx:
         {
            int int_val = int(inval);
            TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Norm::Stuff(Channel %3d, Marker %d, Event %d = %d)", pinnum, mkrnum, event, int_val);
            EVt_BFT_misc *tmpptr = ev_bft_misc[pinnum];

            if (tmpptr == NULL)  //Allocate and initialize new struct
            {
               //If this pin hasn't been allocated yet, do it!
               ev_bft_misc[pinnum] = new EVt_BFT_misc;
               tmpptr = ev_bft_misc[pinnum];                //Re-assign pointer to new memory block

#if 0
               int daccnt;
               for (daccnt = 0; daccnt < EVc_MAX_MARKER_DAC; daccnt++)
               {
                  switch (daccnt)
                  {
                     case EVc_MARKER_SPAN_CT1:
                     case EVc_MARKER_SPAN_CT2:
                     tmpptr->MarkerDACs[daccnt] = nom_MARKER_COMP_SPAN;
                     break;
                     default:
                     tmpptr->MarkerDACs[daccnt] = nom_MARKER_DRIVE_SPAN;
                     break;
                  }
               }
               if  (mkrnum == EVc_BFT_MkrDAC2){					// vx125 Ando
               for (daccnt = 0; daccnt < EVc_MAX_MARKER_DAC; daccnt++)		// vx125 Ando
               {								// vx125 Ando
                  switch (daccnt)						// vx125 Ando
                  {								// vx125 Ando
                     case EVc_MARKER_SPAN_CT1:					// vx125 Ando
                     case EVc_MARKER_SPAN_CT2:					// vx125 Ando
                     tmpptr->MarkerDACs2[daccnt] = nom_MARKER_COMP_SPAN;	// vx125 Ando	
                     break;							// vx125 Ando
                     default:							// vx125 Ando
                     tmpptr->MarkerDACs2[daccnt] = nom_MARKER_DRIVE_SPAN;	// vx125 Ando	
                     break;							// vx125 Ando
                  }								// vx125 Ando
               }								// vx125 Ando
               }								// vx125 Ando

               for (daccnt = 0; daccnt < EVc_MAX_EDGE_DAC; daccnt++)
               {
                  switch (daccnt)
                  {
                     case EVc_EDGE_DELAY_HILO:
                     case EVc_EDGE_DELAY_ONOFF:
                     tmpptr->EdgeDACs[daccnt] = nom_EDGE_DRIVE_SPAN;
                     break;
                     case EVc_EDGE_WIDTH_HILO:
                     case EVc_EDGE_WIDTH_ONOFF:
                     tmpptr->EdgeDACs[daccnt] = nom_EDGE_DRIVE_SPAN;
                     break;
//#if 0
                     case EVc_EDGE_DELAY_HRESP:
                     case EVc_EDGE_DELAY_LRESP:
                     tmpptr->EdgeDACs[daccnt] = nom_EDGE_COMP_SPAN;
                     break;
                     case EVc_EDGE_WIDTH_HRESP:
                     case EVc_EDGE_WIDTH_LRESP:
                     tmpptr->EdgeDACs[daccnt] = nom_EDGE_COMP_WIDTH;
                     break;
//#endif
                  }
               }
               tmpptr->PSDeskewNorm = 0;
               tmpptr->PSDeskewSync = 0;
#endif
               tmpptr->PS_Tgenx = 0;
               tmpptr->PS_Sync = 0;
               tmpptr->PinRTD = 46e-9;
               tmpptr->FPS_Tgenx = 0;
#if 0
               tmpptr->FPSCAP_Tgen8e = 0;		// VX125 by Ando
#endif
            }

            switch (mkrnum)
            {
#if 0
               case EVc_BFT_MkrDAC:
               tr_assert (event < EVc_MAX_MARKER_DAC);
               tmpptr->MarkerDACs[event] = int_val;
               break;
               case EVc_BFT_MkrDAC2:					// vx125 Ando
               tr_assert (event < EVc_MAX_MARKER_DAC);			// vx125 Ando
               tmpptr->MarkerDACs2[event] = int_val;			// vx125 Ando
               break;							// vx125 Ando
               case EVc_BFT_EdgeDAC:
               tr_assert (event < EVc_MAX_EDGE_DAC);
               tmpptr->EdgeDACs[event] = int_val;
               break;
               case EVc_BFT_PSDeskewNorm:
               tmpptr->PSDeskewNorm = int_val;
               break;
               case EVc_BFT_PSDeskewSync:
               tmpptr->PSDeskewSync = int_val;
               break;
#endif
               case EVc_BFT_PS_Tgenx:
               tmpptr->PS_Tgenx = int_val;
               break;
               case EVc_BFT_PS_Sync:
               tmpptr->PS_Sync = int_val;
               break;
               case EVc_BFT_PinRTD:
               tmpptr->PinRTD = inval;
               break;
               case EVc_BFT_FPS_Tgenx:
               tmpptr->FPS_Tgenx = int_val;
               break;
#if 0
               case EVc_BFT_FPSCAP_Tgen8e:			// Ando
               tmpptr->FPSCAP_Tgen8e = int_val;			// Ando
               break;						// Ando
#endif
            }  //switch mkrnum
         }  //Case per-pin data
         break;
         case EVc_BFT_SCGENPS_Farmnt:
         case EVc_BFT_FPS_Farmnt:
#if 0
         case EVc_BFT_EPS_Farmnt:
#endif
         {
            int int_val = int(inval);
            int basechan = pinnum / 16;
            TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Norm::Stuff(Channel %3d, Type %d, Event %d = %d)", pinnum, mkrnum, event, int_val);
            EVt_BFT_FarmNT *tmpptr = ev_bft_farmnt[basechan];

            if (tmpptr == NULL)  //Allocate and initialize new struct
            {
               ev_bft_farmnt[basechan] = new EVt_BFT_FarmNT;
               tmpptr = ev_bft_farmnt[basechan];                //Re-assign pointer to new memory block
            }
         }
         break;
         case EVc_BFT_SCGENPS_Tsint:
         case EVC_BFT_FPS_Tsint:
         {
            int int_val = int(inval);
            int basechan = pinnum / 256;
            TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Norm::Stuff(Channel %3d, Type %d, Event %d = %d)", pinnum, mkrnum, event, int_val);
            EVt_BFT_Tsint *tmpptr = ev_bft_tsint[basechan];

            if (tmpptr == NULL)  //Allocate and initialize new struct
            {
               ev_bft_tsint[basechan] = new EVt_BFT_Tsint;
               tmpptr = ev_bft_tsint[basechan];                //Re-assign pointer to new memory block
            }
         }
         break;
      }  //switch (mkrnum)
   }  //If not marker-related info
}  //ev_bft::Stuff


void ev_bft_Norm::
Adjust(reg_names reg, ev_cal_type offset)
{
   TR_DEBUG2(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Norm::Adjust(%s, %g)", reg_info[reg].name, offset);
}
void ev_bft_Norm::
addUser(int compID)
{
   int idCnt = 0;
   do
   {
      if (userList[idCnt] == compID)
      {
         TR_DEBUG1(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Norm::addUser -- Already registerd this cal ID (%d)\n", calID());
         break;  //We've already registerd this calID
      }

      //We've found a uninitialzed spot - use it
      if (userList[idCnt] == 0)
      {
         TR_DEBUG3(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Norm::addUser -- setting userList[%d] to %d for cal table ID #%d\n", idCnt, compID, calID());
         userList[idCnt] = compID;
         maxUsers++;
         break;
      }

      idCnt++;
   } while (idCnt <= maxUsers);
}


//Remove Composite BFT from list of users
void ev_bft_Norm::
removeUser(int compID)
{
   int idCnt = 0;
   do
   {
      if (userList[idCnt] == compID)
      {
         TR_DEBUG1(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Norm::removeUser -- removing usage of cal ID %d\n", compID);
         userList[idCnt] = 0;
//         maxUsers--;
         break;
      }

      idCnt++;
   } while (idCnt <= maxUsers);
}
//Mark all Composite BFTs that use this BFT as dirty
void ev_bft_Norm::
markUsersDirty()
{
   int idCnt = 0;
   do
   {
      if (userList[idCnt] != 0)
      {
         ev_bft *ptr = (ev_bft *)arrayPtr->GetBFT(userList[idCnt]);
         TR_DEBUG1(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Norm::markUsersDirty -- Marking composite BFT ID #%d dirty\n", ptr->calID());
         ptr->SetDirty(1);
      }

      idCnt++;
   } while (idCnt < maxUsers);
}

void ev_bft_Norm::  //Mark BFT finished and mark all users dirty
Finished()
{
   setFinished(TRUE);
   markUsersDirty();
}

int ev_bft_Norm::
isDeclPin(int pinNum)
{  //Is this a 'declared' pin?
   EVt_BFT_misc *miscptr = ev_bft_misc[pinNum];

   if (miscptr != NULL)
      return(miscptr->declPin);
   else
      return(-1);
}


/**************************************************************************/
/**************************************************************************/
/************************* Begin ev_bft_Comp code *************************/
/**************************************************************************/
/**************************************************************************/

ev_bft_Comp::ev_bft_Comp(int Id):  // NOTE:  Default Id is 0 - see ev_bft.h
   ev_bft(Id), //EVc_BFT_COMP),  //Initialize base class
   usedList(0, EV_BFT_DEF_BLK, 0),
   maxUsers(0)
{ 
   TR_DEBUG0(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Comp: Constructor");

   int32 ppin;

   valPtrs = new int[PINS_PER_TPA];
   for (ppin = 0; ppin < MAX_TESTER_PINS; ppin++)
      valPtrs[ppin] = -1;
}

ev_bft_Comp::~ev_bft_Comp()
{
   TR_DEBUG0(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Comp: Destructor");

   removeUsers();
   delete [] valPtrs;

}  //ev_bft::~ev_bft_Comp()


float ev_bft_Comp::
Get(int pinNum, int mkrNum, int event)
{
   if (valPtrs[pinNum] == -1)
      return(TR_NO_FLOAT);

   ev_bft *ptr = (ev_bft *)arrayPtr->GetBFT(valPtrs[pinNum]);
   return(ptr->Get(pinNum, mkrNum, event));
}


void ev_bft_Comp::
registerUser(int calid)
{
   int idCnt = 0;
   do
   {
      if (usedList[idCnt] == calid)
      {
         TR_DEBUG2(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Comp::registerUser -- Cal ID %d Already registerd this cal ID(%d)\n", calid, calID());
         break;  //We've already registerd this calid
      }

      //We've found a uninitialzed spot - use it
      if (usedList[idCnt] == 0)
      {
         TR_DEBUG3(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Comp::registerUser -- setting usedList[%d] to %d for composite cal table ID #%d\n", idCnt, calid, calID());
         usedList[idCnt] = calid;
         maxUsers++;
         break;
      }

      idCnt++;
   } while (idCnt <= maxUsers);
}


void ev_bft_Comp::
removeUsers()
{
   int idCnt = 0;
   do
   {
      int calid = usedList[idCnt];
      if (calid != 0)
      {
         ev_bft *ptr = (ev_bft *)arrayPtr->GetBFT(calid);
         TR_DEBUG2(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Comp::removeUsers -- Removing COMPOSITE BFT ID #%d from NORM BFT ID %d\n", calID(), ptr->calID());
         ptr->removeUser(calID());
      }
      idCnt++;
   } while (idCnt < maxUsers);
}

void ev_bft_Comp::
Set_BFT_Ptr(int pinNum, int calid)
{
   if (valPtrs[pinNum] == -1)
   {
      valPtrs[pinNum] = calid;
      TR_DEBUG3(EV_CAL_DEBUG, BIT_16, 0, "ev_bft_Comp::Set_BFT_Ptr -- Set COMPOSITE BFT ID #%d pin number %d to NORM BFT ID %d\n", calID(), pinNum, calid);
   }
   else
   {
      //Need to check if the pin in this BFT is a declared pin
      //If so, assign it, if not ignore it.
   }
}

void ev_bft_Comp::  //Mark BFT finished
Finished()
{
   setFinished(TRUE);
}

#endif /* TPA */

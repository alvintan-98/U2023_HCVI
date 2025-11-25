//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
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
// Module: ev_bft_VX4.cxx
// Created: March 7, 2002
// Description:
//             Class implementation for ev_bft.
//
// History:
//            020307  -mpb- LTXun20090 - Created VX4 specific version from ev_bft.cxx
//            040629  -mpb- SPR 88741  - Add compare reclock.
//            060524  -mpb- SPR 107958 - Update for concurrent test project.
//            071214  -mpb- SPR 117649 - Added code for differential drive cal.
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
#endif

#if !defined(STANDARD_CAL_H)
#endif

#if !defined(EV_STORED_STATE_H)
#endif

#if !defined(__HWP_H__)
#endif

#endif

#if !defined(TPA_H)
#endif

//static ev_cal_type SingleEntryReturn = TR_NO_FLOAT;


/*************************************************************************/
/**									**/
/**	The Operations below are only needed by the TPA to manage	**/
/**	data in the BFT. 						**/
/**									**/
/*************************************************************************/

#if defined(TPA)

/**************************************************************************/
/**************************************************************************/
/************************* Begin ev_bft_Norm code *************************/
/**************************************************************************/
/**************************************************************************/

ev_bft_Norm::ev_bft_Norm(int Id):  // NOTE:  Default Id is 0 - see ev_bft.h
   ev_bft(Id), //EVc_BFT_NORM),  //Initialize base class
   MinDriver_Value(TR_NO_FLOAT),
   userList(0, EV_BFT_DEF_BLK, 0),
   maxUsers(0)
{ 
   TR_DEBUG1(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Norm: Constructor(%d)", Id);

   int32 ppin, mkrnum;
   int32 max_markers = EVc_MAX_TG_DRIVE_MARKERS + EVc_MAX_TG_COMP_MARKERS;

    for (ppin = 0; ppin < MAX_TESTER_PINS; ppin++)
    {
       for (mkrnum = 0; mkrnum < max_markers; mkrnum++)
       {
          ev_bft_NT[ppin][mkrnum] = NULL;  // Initialize the whole array to NULLs
       }
       ev_bft_misc[ppin] = NULL;
    }  //Pin Loop
}

ev_bft_Norm::~ev_bft_Norm()
{
    TR_DEBUG0(EV_CAL_DEBUG, BIT_11, 0, "ev_bft: Destructor");

    ev_cal_type *tmpptr;
    EVt_BFT_misc *miscptr;
    int32 max_markers = EVc_MAX_TG_DRIVE_MARKERS + EVc_MAX_TG_COMP_MARKERS;
    int32 ppin, mkrnum;

    for (ppin = 0; ppin < MAX_TESTER_PINS; ppin++)
    {
       for (mkrnum = 0; mkrnum < max_markers; mkrnum ++)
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
}  //ev_bft::~ev_bft()

/*****  ev_bft:Get *****/
/* Get an offset from the BFT */

/* 'mkrnum' is which marker (1-4)
   'event' is which event type
   'pinnum' is which pin */
ev_cal_type ev_bft_Norm::
Get(int pinnum, int mkrnum, int event)
{
   TR_DEBUG3(EV_CAL_DEBUG, BIT_4, 0, "ev_bft::Get(Channel %d, Marker %d, Event %d)", pinnum, mkrnum, event);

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


int32 ev_bft_Norm::
GetDiffDriveRF_Cal(int pinnum)
{
   EVt_BFT_misc *tmpptr = ev_bft_misc[pinnum];

   if (tmpptr == NULL)
      return TR_NO_INT;
   else
      return (tmpptr->DiffDriveRF_Cal);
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
      TR_DEBUG5(EV_CAL_DEBUG, BIT_5, 0, "ev_bft::Stuff(CalID %d, Channel %3d, Marker %d, Event %d = %g)", calID(), pinnum, mkrnum, event, inval);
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
   else if (mkrnum < EVc_BFT_Max)
   {
      EVt_BFT_misc *tmpptr = ev_bft_misc[pinnum];
      if (tmpptr == NULL)  //Allocate and initialize new struct
      {
         //If this pin hasn't been allocated yet, do it!
         ev_bft_misc[pinnum] = new EVt_BFT_misc;
         tmpptr = ev_bft_misc[pinnum];                //Re-assign pointer to new memory block

//This is for VX4 only
         tmpptr->PS_Tgenx = 0;
         int cnt;
         for (cnt = 0; cnt < EVc_NUM_SS_CLK_VALS; cnt++)
         {
            tmpptr->SS_InternalClkOff[cnt] = 0;
            tmpptr->SS_ExternalClkOff[cnt] = 0;
         }

         tmpptr->PinRTD = 46e-9;
         tmpptr->declPin = FALSE;

//This is for FX only
         tmpptr->DiffDriveRF_Cal = -1;
      }

//These are accessor functions are currently for VX4 only data
      if (mkrnum > EVc_BFT_SS_Start)
      {
         TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft::Stuff(Channel %3d, Marker %d, Event %d = %g)", pinnum, mkrnum, event, inval);
         switch (mkrnum)
         {
            case EVc_BFT_SS_IntClkOff_DDRH:
            tmpptr->SS_InternalClkOff[0] = inval;
            break;
            case EVc_BFT_SS_IntClkOff_DDRL:
            tmpptr->SS_InternalClkOff[1] = inval;
            break;
            case EVc_BFT_SS_IntClkOff_SDR:
            tmpptr->SS_InternalClkOff[2] = inval;
            break;
            case EVc_BFT_SS_ExtClkOff_DDRH:
            tmpptr->SS_ExternalClkOff[0] = inval;
            break;
            case EVc_BFT_SS_ExtClkOff_DDRL:
            tmpptr->SS_ExternalClkOff[1] = inval;
            break;
            case EVc_BFT_SS_ExtClkOff_SDR:
            tmpptr->SS_ExternalClkOff[2] = inval;
            break;
            case EVc_BFT_CompReclkRawMax:
            tmpptr->CompReclockRawMax = inval;
            break;
            case EVc_BFT_CompReclkOff:
            tmpptr->CompReclockOffset = inval;
            break;
            case EVc_BFT_DriveReclkOff:
            tmpptr->DriveReclockOffset = inval;
            break;
         }  //switch mkrnum
      }  //Case per-pin S/S data
      else
      {
         switch (mkrnum)
         {
//This is for VX4 only
            case EVc_BFT_PS_TGEN:
            {
               int int_val = int(inval);
               TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft::Stuff(Channel %3d, Marker %d, Event %d = %d)", pinnum, mkrnum, event, int_val);
               tmpptr->PS_Tgenx = int_val;
            }
            break;
            case EVc_BFT_PinRTD:
            TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft::Stuff(Channel %3d, Marker %d, Event %d = %g)", pinnum, mkrnum, event, inval);
            tmpptr->PinRTD = inval;
            break;
            case EVc_BFT_DeclPin:
            {
               int int_val = int(inval);
               TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft::Stuff(Channel %3d, Marker %d, Event %d = %d)", pinnum, mkrnum, event, int_val);
               tmpptr->declPin = int_val;
            }
            break;
            case EVc_BFT_DiffDriveRF_Cal:
            {
               int int_val = int(inval);
               TR_DEBUG4(EV_CAL_DEBUG, BIT_11, 0, "ev_bft::Stuff(Channel %3d, Marker %d, Event %d = 0x%X)", pinnum, mkrnum, event, int_val);
               tmpptr->DiffDriveRF_Cal = int_val;
            }
            break;
         }  //switch mkrnum
      }  //if (mkrnum != EVc_BFT_CompReclkBrd)
   }  //If not marker-related info
}  //ev_bft::Stuff


void ev_bft_Norm::
Adjust(reg_names reg, ev_cal_type offset)
{
   TR_DEBUG2(EV_CAL_DEBUG, BIT_16, 0, "ev_bft::Adjust(%s, %g)", reg_info[reg].name, offset);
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

boolean ev_bft_Norm::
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
   TR_DEBUG1(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_Comp: Constructor(%d)", Id);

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

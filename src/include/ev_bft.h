/*
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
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
// Author: Don Organ
// Module: ev_bft.h
// Created: Jul 07, 1993
// Description:
//         Class header file for Big 'Focus' Table.
// History:
//           6/30/95 -mpb- Modified for DS focus cal.
//           7/15/97 -mpb- Removed MM and D100 code.
//           4/02/99 -mpb- Added new BFT members for VBP.
//           000414  -mpb- LTXun09633 - Removed D50 code.
//           000418  -mpb- LTXun09633 - Removed unused functions, segragate VX250 members.
//           020311  -mpb- LTXun20090 - Created ev_bft class for VX4.
//           040629  -mpb- SPR 88741 - Add compare reclock.
//           060510  -mpb- SPR 107958 - Update ev_bft class for concurrent test.
//
////////////////////////////////////////////////////////////////////////////////////
*/

#if !defined(__EV_BFT_H__)
#define __EV_BFT_H__

#if !defined(__D_ARRAY_H__)
#include <d_array.h>
#endif

#if !defined(__EV_CAL__H__)
#include <ev_cal.h>  /* for ev_cal_type */
#endif

#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif

#if !defined(TESTER_CONFIG_H)
#include <tester_config.h>  /* for DNT hardware dimensions */
#endif

#include <register_names.h>  /* NOTE: This file lives in the build */

#include <vector>

#define EV_BFT_DEF_BLK	64	/* allocate 64 bft entries at a time */
#define DEFLT_CAL_ID	-1
#define STD_CAL_ID	0
			
typedef enum
{
   EVc_BFT_NORM,
   EVc_BFT_COMP
} EVc_BFT_Type;

/* Forward declarations */
class ev_bft_array;
/*class ev_bft_Comp; */

/* Base class for BFT */
class ev_bft
{
  private:
   int CalID; /* number assigned to this BFT - this is currently only set in the constructor */
   EVc_BFT_Type bftType;  /* Type of BFT */
   boolean bftDirty;      /* Dirty flag for BFT */
   boolean bftFinished;   /* Finished flag for BFT */

  protected:
   ev_bft_array *arrayPtr;  /* Pointer to array of BFTs */

   ev_bft(int Id = 0) : /*, EVc_BFT_Type type = EVc_BFT_NORM) : */
      CalID(Id),
/*      bftType(type), */
      bftDirty(FALSE)
      { }

  public:
   virtual ~ev_bft() { };

   void initArrayPtr(ev_bft_array &inArray) { arrayPtr = &inArray; }

   void calID(int inval) { CalID = inval; }
   int calID() { return(CalID); }
   /* This is kept for backwards compatability */
   int GetCalID() { return(CalID); }

   int Dirty() { return(bftDirty); }
   void SetDirty(boolean inVal) { bftDirty = inVal; }

#if 0
   EVc_BFT_Type GetType() { return(bftType); }
   void SetType(EVc_BFT_Type intype) { bftType = intype; }

   int GetCalID() { return CalID; }
#endif

   /* common to both classes */
   virtual float Get(int pinNum, int mkrNum, int event) = 0;
   virtual void Stuff(int mkrnum, int event, int pinnum, float inval)
      { }

   /* ev_bft_Norm functions */
   virtual void addUser(int calid)    { }  /* Add Composite BFT to list of Norm BFT users */
   virtual void removeUser(int calid) { }  /* Remove Composite BFT from list of Norm BFT users */
   virtual boolean isDeclPin(int pinnum)  { return -1; }    /* Is this a 'declared' pin? */
   virtual tr_float_t GetRTD(int pinnum) { return TR_NO_FLOAT; }
   virtual int32 GetDiffDriveRF_Cal(int pinnum) { return 0; };

   virtual void Finished() { };
   virtual boolean isFinished() { return(bftFinished); }
   virtual void setFinished(int inval) { bftFinished = inval; }

   virtual void Adjust(reg_names reg, ev_cal_type offset) { }
   virtual void StuffMinDriver(ev_cal_type offset) { }

   /* ev_bft_Comp functions */
   virtual void registerUser(int calid) { };  /* Register Composite BFT with a ev_bft_Norm */
   virtual void removeUsers() { };                      /* Remove Composite BFT from all Norm BFTs that use it */
   virtual void Set_BFT_Ptr(int pinnum, int calid) { };
};

/*
  class ev_bft_Norm

  This is the original ev_bft class that has been renamed to ev_bft_Norm
  and made a derived class of the new ev_bft class.
*/
class ev_bft_Norm : public ev_bft
{
  private:
   /* set of BFT entries that makes up a BFT */

   typedef struct 
   {
       /* Per Pin Information */
      tr_float_t PinRTD; /* FASETUP Bits 0 - 5 */
      boolean declPin;    /* is this a 'declared' pin? */

/* The following is used for VX4 only */
      int PS_Tgenx;      /* FATSPTR Bits 8 - 12 */

      tr_float_t SS_InternalClkOff[EVc_NUM_SS_CLK_VALS];
      tr_float_t SS_ExternalClkOff[EVc_NUM_SS_CLK_VALS];
      tr_float_t CompReclockRawMax;
      tr_float_t CompReclockOffset;
      tr_float_t DriveReclockOffset;

      int32 DiffDriveRF_Cal;
   } EVt_BFT_misc;


/*   EV_StandardTiming BFT_NT; */

   ev_cal_type *ev_bft_NT[MAX_TESTER_PINS_ARRAYSIZE][EVc_MAX_TG_DRIVE_MARKERS + EVc_MAX_TG_COMP_MARKERS];
   EVt_BFT_misc *ev_bft_misc[MAX_TESTER_PINS_ARRAYSIZE];
   ev_cal_type	MinDriver_Value;

   d_array  userList;   /* list of composite BFTs that use this BFT */
   int maxUsers;

  public:
    ev_bft_Norm(int Id = 0);
    ~ev_bft_Norm();


    /************************************************************************/
    /*   These operation are only used in the TPA for BFT creation and use  */
    /************************************************************************/
#if defined(TPA)

    void addUser(int calID);      /* Add Composite BFT to list of users */
    void removeUser(int calID);   /* Remove Composite BFT from list of users */
    void markUsersDirty();        /* Mark all Composite BFTs that use this BFT as dirty */

    void Finished();       /* Mark BFT finished and mark all users dirty */

    boolean isDeclPin(int pinNum);  /* Is this a 'declared' pin? */

/***** ev_bft_Norm::Stuff *****/
/* Stuff an offset into the BFT */
    void Stuff(int mkrnum, int event, int pinnum, float inval);
/* 'mkrnum' is which marker
   'event' is which event type
   'pinnum' is which pin
   'inval' is the offset value to be stuffed */

/*****  ev_bft_Norm:Get *****/
/* Get an offset from the BFT */
    ev_cal_type Get(int pinnum, int mkrnum, int event);
/* 'pinnum' is which pin
   'mkrnum' is which marker (1-4)
   'event' is which event type */

    tr_float_t GetRTD(int pinnum);  /* Get Per-pin RTD value */

    int32 GetDiffDriveRF_Cal(int pinnum);


    void StuffMinDriver(ev_cal_type offset)
    {
        MinDriver_Value = offset;
    }

/* add the offset value to all offsets in the BFT for the register reg */
/* NOTE: This is currently just an empty function - remove?  -mpb- 2006/05/15 */
    void Adjust(reg_names reg, ev_cal_type offset);

#endif /* TPA */

};  /* class ev_bft */

/*
  class ev_bft_Comp

  This is a new class that is dervied from the new ev_bft class.
  it is used to point to, on a per-pin basis, which cal table each
  pin is to use
*/
class ev_bft_Comp : public ev_bft
{
  private:
   int *valPtrs;       /* Pointers to BFTs by cal ID.  Used to reference data */
   d_array usedList;   /* list of BFTs that this BFT uses */
   int maxUsers;

  public:
    ev_bft_Comp(int Id = 0);
    ~ev_bft_Comp();

#if defined(TPA)
/*****  ev_bft:Get *****/
/*
  Get an offset from the BFT
  This function will return the offset value for the desired
  pin/marker/event specified.
*/
    ev_cal_type Get(int pinnum, int mkrnum, int event);
/*
  'pinnum' is which pin
  'mkrnum' is which marker (1-4)
  'event' is which event type
*/

    /*
      ev_bft_Composite::Set_BFT_Ptr -- Set valPtrs on a per-pin basis to
      the specified ev_bft_Norm
    */
    void Set_BFT_Ptr(int pinNum, int calID);
    void registerUser(int calID);  /* Register this BFT with a ev_bft_Norm */
    void removeUsers();            /* Remove this BFT from all BFTs that use it */
    void Finished();               /* Mark BFT finished */

#endif
};

/********************************************************************************/
/*                                 ev_bft_array class                           */
/********************************************************************************/
#if defined(TPA)

class ev_bft_array
{
   struct ListType : public std::vector<ev_bft*>
   {
      template<class ... T>
      ListType(T&&... args)
         : std::vector<ev_bft*>(std::forward<T>(args)...)
      {}
      ev_bft * &operator[](size_t idx)
      {
         if (idx >= size())
            resize(idx+1);
         return std::vector<ev_bft*>::operator[](idx);
      }
   };
   ListType  List;  /* list of bft entry pointers */

   static int32 LastCalTabID;
   /* This is to keep track of last cal table used. */
   /* This will be used to see if the cal table has changed from the previous node. */
   /* If it has changed, the cal registers on the tester need to be reloaded */

  public:
   ev_bft_array(int size = 0) :
      List(size, static_cast<ev_bft*>(0))
      {
         TR_DEBUG2(EV_CAL_DEBUG, BIT_11, 0, "ev_bft_array(size = %d) blk = %d", size, EV_BFT_DEF_BLK);
         /* bft_list is a pointer to the array in list */
      }

   /* delete all the bft's in the List */
   ~ev_bft_array();

/***** ev_bft_array::AllocateCal *****/
/* Allocate a BFT specified by CalID */
   void AllocateCal(int CalID = STD_CAL_ID, EVc_BFT_Type type = EVc_BFT_NORM);  /* default to standard cal */

/***** ev_bft_array::DeallocateCal *****/
/* Deallocate a BFT specified by CalID */
   void DeallocateCal(int CalID = STD_CAL_ID);  /* default to standard cal */

/***** ev_bft_array::SetCal *****/
/* Allocate a new BFT (if needed),
   set the current BFT pointer (cxt->CurrentFocusCal) to the given CalID,
   call MakeReady to update the tester hardware
   and return the CalID */
   int SetCal(int CalID = STD_CAL_ID, boolean ForceRTD = TRUE, int32 FlowNodeHandle = -1);  /* default to standard cal */

/***** ev_bft_array::Stuff *****/
/* Stuff an offset into the specified BFT using the bft::Stuff function. */

/* 'CalID' = ID of the BFT
   'mkrnum' is which marker (1-4)
   'event' is which event type
   'pinnum' is which pin
   'inval' is the offset value to be stuffed */
   void Stuff(int CalID, int32 pinnum, int32 mkrnum, int32 event, ev_cal_type inval);


/*****  ev_bft_array::Adjust ***** Add offset to all cal values for register reg, in the BFT */
/* 'CalID' = ID of the BFT
   'reg' is the name of the register - must be a valid register name
   'offset is the value to add
   NOTE: This calls ev_bft::Adjust */
   void Adjust(int CallID, reg_names reg, ev_cal_type offset);


/***** ev_bft_array::IsFinished *****/
/*  If the BFT specified by CalID is null, return FALSE,
    otherwise return the status of the specified BFT */
   boolean IsFinished(int CalID);

/*****  ev_bft_array::Finished *****/
/* If the BFT specified by CalID is null, allocate it,
   then mark then BFT as being finished and ready for use */
   void Finished(int CalID); /* mark a BFT as finished */

/***** ev_bft_array::GetBFT *****/
   ev_bft *GetBFT(int CalID) { return((ev_bft *) List[CalID]); }

/***** ev_bft_array::MakeReadyFocus *****/
   void MakeReadyFocus(int CalID);  /* Load tester cal registers*/

/******* ev_bft_array::Size ********/
/* Return the size of List */
   int Size() const;

/******* ev_bft_array::CreateComposite ********/
/* Create a composote BFT */
   void CreateCompositeBFT(int32 calID, tr_int_array cal_ids, tr_send_block_size num_cal_ids);

/******* ev_bft_array::writeDiffDriveCal ********/
/* Write the cal value for PECHS differential drive to the hardware */
   void writeDiffDriveCal(ev_bft_Norm *bftPtr, int32 t_pin);
};


#endif /* TPA */

#endif 	/* !__EV_BFT_H__ */

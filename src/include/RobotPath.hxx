////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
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
// Author: Peter Reiter
// Module: RobotPath.hxx
// Created: June 17, 2002
// Description:
//         Timing calibration data class definition.
//
// History:
//            020617  -par- Created.
//            070111  -mpb- SPR 112072 - Add new adapter map for FX2 robot.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(ROBOTPATH_HXX)
#define ROBOTPATH_HXX

#include <evc_Pgid.hxx>
#include <ATVA.hxx>

#if !defined(TESTER_STRUCT_H)
#include <tester_struct.h>
#endif

static const int NUM_ROUTE_SEEDS = 4;
static const int route_seeds[NUM_ROUTE_SEEDS] = { 0, 512, 256, 768 };
static const int route_seed_indices[NUM_ROUTE_SEEDS] = { 0, 2, 1, 3 }; 

struct robot_pin_info {
      int32 robotChanInfo;
      int32 testerChanInfo;
      boolean enabled;
};

//
// This class defines a mapping between tester channels and DUT channels
// The DUT channels match the HFi mapping of DUT channels.
class Adapter_Map
{
   public:
      Adapter_Map() {};
      ~Adapter_Map() {};
      virtual int get_dut_channel (int tester_channel, int slotNum = -1) = 0;
      virtual int get_tester_channel (int dut_channel, int slotNum = -1) = 0;
//      virtual int get_HS_tester_channel (int dut_channel) = 0;
      virtual void setPinEnable(int32 dutPin) = 0;
      virtual robot_pin_info *getRobotSlotInfo(int slotNum) = 0;
};

class EX_HF_Adapter_Map : public Adapter_Map
{
   private:
      // The index is the tester channel/16,
      // The value is the DUT channel it comes out on
      int EX_HF_Channel_Table[32];
      
   public:
      ~EX_HF_Adapter_Map() {};
      int get_dut_channel (int tester_channel, int slotNum = -1) { return (EX_HF_Channel_Table[tester_channel/16] + (tester_channel % 16)); }
      int get_tester_channel (int dut_channel, int slotNum = -1) {
         for (int board_idx = 0; board_idx < sizeof(EX_HF_Channel_Table)/sizeof(int); board_idx++)
            if (EX_HF_Channel_Table[board_idx] == (dut_channel - (dut_channel % 16)))
               return ((board_idx * 16) + (dut_channel % 16));
         return -1;
      }
//      int get_HS_tester_channel (int dut_channel) { return -1; }
      robot_pin_info *getRobotSlotInfo(int slotNum) { return NULL; }
      void setPinEnable(int32 dutPin) { if (dutPin); }

      EX_HF_Adapter_Map() {
      /* Tester Chan */                /* DUT Chan */
         /*   0 */  EX_HF_Channel_Table[ 0] =  224;
         /*  16 */  EX_HF_Channel_Table[ 1] =  464;
         /*  32 */  EX_HF_Channel_Table[ 2] =  480;
         /*  48 */  EX_HF_Channel_Table[ 3] =  208;
         /*  64 */  EX_HF_Channel_Table[ 4] =  240;
         /*  80 */  EX_HF_Channel_Table[ 5] =  448;
         /*  96 */  EX_HF_Channel_Table[ 6] =  496;
         /* 112 */  EX_HF_Channel_Table[ 7] =  192;
         /* 128 */  EX_HF_Channel_Table[ 8] =   96;
         /* 144 */  EX_HF_Channel_Table[ 9] =  336;
         /* 160 */  EX_HF_Channel_Table[10] =  352;
         /* 176 */  EX_HF_Channel_Table[11] =   80;
         /* 192 */  EX_HF_Channel_Table[12] =  112;
         /* 208 */  EX_HF_Channel_Table[13] =  320;
         /* 224 */  EX_HF_Channel_Table[14] =  368;
         /* 240 */  EX_HF_Channel_Table[15] =   64;
         /* 256 */  EX_HF_Channel_Table[16] =   32;
         /* 272 */  EX_HF_Channel_Table[17] =  272;
         /* 288 */  EX_HF_Channel_Table[18] =  288;
         /* 304 */  EX_HF_Channel_Table[19] =   16;
         /* 320 */  EX_HF_Channel_Table[20] =   48;
         /* 336 */  EX_HF_Channel_Table[21] =  256;
         /* 352 */  EX_HF_Channel_Table[22] =  304;
         /* 368 */  EX_HF_Channel_Table[23] =    0;
         /* 384 */  EX_HF_Channel_Table[24] =  160;
         /* 400 */  EX_HF_Channel_Table[25] =  400;
         /* 416 */  EX_HF_Channel_Table[26] =  416;
         /* 432 */  EX_HF_Channel_Table[27] =  144;
         /* 448 */  EX_HF_Channel_Table[28] =  176;
         /* 464 */  EX_HF_Channel_Table[29] =  384;
         /* 480 */  EX_HF_Channel_Table[30] =  432;
         /* 496 */  EX_HF_Channel_Table[31] =  128;
      };
};

class FX_TVER_Map : public Adapter_Map
{
   private:
      // The index is the tester channel/16,
      // The value is the DUT channel it comes out on
      int FX_TVER_Channel_Table[32];
      
   public:
      ~FX_TVER_Map() {};
      int get_dut_channel (int tester_channel, int slotNum = -1) { return (FX_TVER_Channel_Table[tester_channel/16] + (tester_channel % 16)); }
      int get_tester_channel (int dut_channel, int slotNum = -1) {
         for (int board_idx = 0; board_idx < sizeof(FX_TVER_Channel_Table)/sizeof(int); board_idx++)
            if (FX_TVER_Channel_Table[board_idx] == (dut_channel - (dut_channel % 16)))
               return ((board_idx * 16) + (dut_channel % 16));
         return -1;
      }
//      int get_HS_tester_channel (int dut_channel) { return -1; }
      robot_pin_info *getRobotSlotInfo(int slotNum) { return NULL; }
      void setPinEnable(int32 dutPin) { if (dutPin); }

      FX_TVER_Map() {
      /* Tester Chan */                /* DUT Chan */
         /*   0 */  FX_TVER_Channel_Table[ 0] =  608;
         /*  16 */  FX_TVER_Channel_Table[ 1] =  336;
         /*  32 */  FX_TVER_Channel_Table[ 2] =  864;
         /*  48 */  FX_TVER_Channel_Table[ 3] =   80;
         /*  64 */  FX_TVER_Channel_Table[ 4] =  624;
         /*  80 */  FX_TVER_Channel_Table[ 5] =  320;
         /*  96 */  FX_TVER_Channel_Table[ 6] =  880;
         /* 112 */  FX_TVER_Channel_Table[ 7] =   64;

         /* 128 */  FX_TVER_Channel_Table[ 8] =  736;
         /* 144 */  FX_TVER_Channel_Table[ 9] =  464;
         /* 160 */  FX_TVER_Channel_Table[10] =  992;
         /* 176 */  FX_TVER_Channel_Table[11] =  208;
         /* 192 */  FX_TVER_Channel_Table[12] =  752;
         /* 208 */  FX_TVER_Channel_Table[13] =  448;
         /* 224 */  FX_TVER_Channel_Table[14] = 1008;
         /* 240 */  FX_TVER_Channel_Table[15] =  192; 

         /* 256 */  FX_TVER_Channel_Table[16] =  672;
         /* 272 */  FX_TVER_Channel_Table[17] =  400;
         /* 288 */  FX_TVER_Channel_Table[18] =  928;
         /* 304 */  FX_TVER_Channel_Table[19] =  144;
         /* 320 */  FX_TVER_Channel_Table[20] =  688;
         /* 336 */  FX_TVER_Channel_Table[21] =  384;
         /* 352 */  FX_TVER_Channel_Table[22] =  944;
         /* 368 */  FX_TVER_Channel_Table[23] =  128;

         /* 384 */  FX_TVER_Channel_Table[24] =  544;
         /* 400 */  FX_TVER_Channel_Table[25] =  272;
         /* 416 */  FX_TVER_Channel_Table[26] =  800;
         /* 432 */  FX_TVER_Channel_Table[27] =   16;
         /* 448 */  FX_TVER_Channel_Table[28] =  560;
         /* 464 */  FX_TVER_Channel_Table[29] =  256;
         /* 480 */  FX_TVER_Channel_Table[30] =  816;
         /* 496 */  FX_TVER_Channel_Table[31] =    0;
     };
};


class FX2_TVER_Map : public Adapter_Map
{
   private:
      // The index is the tester channel/16,
      // The value is the DUT channel it comes out on
      int FX_TVER_Channel_Table[64];
      int HSFX_Base_Channel_Table[64];
      int Robot_Slot_To_FX_Channel[64];
      
      robot_pin_info robotPinInfo[64][20];

   public:
      ~FX2_TVER_Map() {};

      robot_pin_info *getRobotSlotInfo(int slotNum)
      {
         if (slotNum < 64)
            return(robotPinInfo[slotNum]);
         else
         {
            printf("Hey! illegal slot number of %d found!\n", slotNum);
            return(NULL);
         }
      }

      int get_dut_channel (int tester_channel, int slotNum = -1)
      {
/*
         int32 dutChan
         if (ev_ts->UserConfig.FX_BoardChan_Map[tester_channel] == EVb_PECHS)
            dutChan = FX_TVER_Channel_Table[tester_channel/16] + (0x8000 + (0x1000 * tester_channel % 4));
         else
            dutChan = FX_TVER_Channel_Table[tester_channel/16] + (tester_channel % 16); 
        
         if (ev_ts->UserConfig.FX_BoardChan_Map[tester_channel] == EVb_PECHS)

         return(dutChan);
*/

//         return (FX_TVER_Channel_Table[tester_channel/16] + (tester_channel % 16));
         int32 botSlot, slotCnt, minCnt, maxCnt;
         int startSlot = (slotNum == -1) ? 0 : slotNum; 
         int stopSlot = (slotNum == -1) ? 64 : slotNum;
         if (ev_ts->UserConfig.FX_BoardChan_Map[tester_channel] == EVb_PECHS)
         {
            minCnt = 0;
            maxCnt = 4;
         }
         else 
         {
            minCnt = 4;
            maxCnt = 20;
         }

         for (botSlot = startSlot; botSlot < stopSlot; botSlot++)
         {
            for (slotCnt = minCnt; slotCnt < maxCnt; slotCnt++)
               if (robotPinInfo[botSlot][slotCnt].testerChanInfo == tester_channel)
                  return (robotPinInfo[botSlot][slotCnt].robotChanInfo);
         }
      }

      int get_tester_channel (int dut_channel, int slotNum = -1)
      {
//         for (int board_idx = 0; board_idx < sizeof(FX_TVER_Channel_Table)/sizeof(int); board_idx++)
//            if (FX_TVER_Channel_Table[board_idx] == (dut_channel - (dut_channel % 16)))
//               return ((board_idx * 16) + (dut_channel % 16));
         int botSlot, slotCnt;
         int startSlot = (slotNum == -1) ? 0 : slotNum; 
         int stopSlot = (slotNum == -1) ? 64 : slotNum + 1;
         for (botSlot = startSlot; botSlot < stopSlot; botSlot++)
         {
            for (slotCnt = 0; slotCnt < 20; slotCnt++)
               if (robotPinInfo[botSlot][slotCnt].robotChanInfo == dut_channel)
                  return (robotPinInfo[botSlot][slotCnt].testerChanInfo);
         }
         return -1;
      }

      int isPinEnabled(int tester_channel, int slotNum = -1)
      {
         int32 botSlot, slotCnt, minCnt, maxCnt;
         int startSlot = (slotNum == -1) ? 0 : slotNum; 
         int stopSlot = (slotNum == -1) ? 64 : slotNum;
         if (ev_ts->UserConfig.FX_BoardChan_Map[tester_channel] == EVb_PECHS)
         {
            minCnt = 0;
            maxCnt = 4;
         }
         else 
         {
            minCnt = 4;
            maxCnt = 20;
         }

         for (botSlot = startSlot; botSlot < stopSlot; botSlot++)
         {
            for (slotCnt = minCnt; slotCnt < maxCnt; slotCnt++)
               if (robotPinInfo[botSlot][slotCnt].testerChanInfo == tester_channel)
                  return (robotPinInfo[botSlot][slotCnt].enabled);
         }
      }

      void setPinEnable(int32 dutPin)
      {
         int32 botSlot, slotCnt;
         //find matching dutPin 
         for (botSlot = 0; botSlot < 64; botSlot++)
         {
            for (slotCnt = 0; slotCnt < 20; slotCnt++)
               if (robotPinInfo[botSlot][slotCnt].robotChanInfo == dutPin)
               {
                  robotPinInfo[botSlot][slotCnt].enabled = TRUE;
                  break;
               }
         }
      }

      FX2_TVER_Map() {
//printf("Using FX2_TVER_Map object\n");
/*
  This this is getting very confusing I figured I'd better write this down
  where it can be referenced whilst looking at the code -mpb- 2007/08/23

  The idea int the FX_TVER_Channel_Table array is that the array is populated
  in FX tester channel order.  Each entry in the array is assigned to the actual
  robot theta slot number via the corresponding  HFi tester channel number.  This
  because the robot firmware still thinks of the slot assignment in terms of HFi
  tester channels.

  Remember:  The HFi is a 1024 pin tester and the testhead slot assignments were
  staggered and went like this:

  Slot 0 = 0
  Slot 1 = 512
  Slot 2 = 256
  Slot 3 = 768
etc.
 
Since the FX1 tester skips back and forth with it's tester channel
assignents within the card cage the FX pin to robot slot looks a bit
odd.  Also, every other slot is for the HD pins, i.e. the base pin + 512
so this further complicates things.  Not only that, when we reach the
half-way point in the cage the way that the order of the FX/HD pins is
routed to the robot slots reverses.

This is from the robot's slot 0 perspective (looking down on the head):

                      |          |          |          |          |          |          |          |
Robot Slot    0    1  |  2    3  |  4    5  |  6    7  |  8    9  |  10   11 |  12   13 |  14   15 |
HFi Base Pin  0   512 | 256  768 |  16  528 | 784  272 |  32  544 | 288  800 |  48  560 | 304  816 |
FX Base Pin  112  624 |  80  592 |  48  560 |  16  528 | 512   0  | 544   32 | 576   64 | 608   96 |
FX Slot         21    |    20    |    19    |    18    |    16    |    15    |    14    |    13    |
HS Base Pin   12   8  |  4    0  |  28   24 |  20   16 |  44   40 |  36   32 |  60   56 |  52   48 |
HS FX   Pin  124  120 | 116  112 |  92   88 |  84   80 |  76   72 |  68   64 | 108  104 | 100   96 |

FX Slot         21    |    20    |    19    |    18    |    16    |    15    |    14    |    13    |
FX Base Pin     112   |    80    |    48    |    16    |    0     |    32    |    64    |    96    |
HS Pins        0-15   |  16-31   |   N/A    |   N/A    |   N/A    |   N/A    |  32-47   |  48-63   |

*/

                                            //HFi        Robot  HS         FX
      /* Tester Chan */                     //DUT Chan   Slot   Pin      = Channel
         /*   0 */  FX_TVER_Channel_Table[ 0] =  544;  //9      40 -  43 =  72 -  75
         /*  16 */  FX_TVER_Channel_Table[ 1] =  272;  //6      20 -  23 =  84 -  87
         /*  32 */  FX_TVER_Channel_Table[ 2] =  800;  //11     32 -  35 =  64 -  67
         /*  48 */  FX_TVER_Channel_Table[ 3] =   16;  //4      28 -  31 =  92 -  95
         /*  64 */  FX_TVER_Channel_Table[ 4] =  560;  //13     56 -  59 = 104 - 107
         /*  80 */  FX_TVER_Channel_Table[ 5] =  256;  //2       4 -  7  = 116 - 119
         /*  96 */  FX_TVER_Channel_Table[ 6] =  816;  //15     48 -  51 =  96 -  99
         /* 112 */  FX_TVER_Channel_Table[ 7] =    0;  //0      12 -  15 = 124 - 127
                                                 
         /* 128 */  FX_TVER_Channel_Table[ 8] =  672;  //41    168 - 171   328 - 331
         /* 144 */  FX_TVER_Channel_Table[ 9] =  400;  //38    148 - 151   340 - 343
         /* 160 */  FX_TVER_Channel_Table[10] =  928;  //43    160 - 163   320 - 323
         /* 176 */  FX_TVER_Channel_Table[11] =  144;  //36    156 - 159   348 - 351
         /* 192 */  FX_TVER_Channel_Table[12] =  688;  //45    184 - 187   360 - 363
         /* 208 */  FX_TVER_Channel_Table[13] =  384;  //34    132 - 135   372 - 375
         /* 224 */  FX_TVER_Channel_Table[14] =  944;  //47    176 - 179   352 - 355
         /* 240 */  FX_TVER_Channel_Table[15] =  128;  //32    140 - 143   380 - 383

         /* 256 */  FX_TVER_Channel_Table[16] =  608;  //25    104 - 107   200 - 203
         /* 272 */  FX_TVER_Channel_Table[17] =  336;  //22     84 -  87   212 - 215
         /* 288 */  FX_TVER_Channel_Table[18] =  864;  //27     96 -  99   192 - 195
         /* 304 */  FX_TVER_Channel_Table[19] =   80;  //20     92 -  95   220 - 223
         /* 320 */  FX_TVER_Channel_Table[20] =  624;  //29    120 - 123   232 - 235
         /* 336 */  FX_TVER_Channel_Table[21] =  320;  //18     68 -  71   244 - 247
         /* 352 */  FX_TVER_Channel_Table[22] =  880;  //31    112 - 115   224 - 227
         /* 368 */  FX_TVER_Channel_Table[23] =   64;  //16     76 -  79   252 - 255
                                                 
         /* 384 */  FX_TVER_Channel_Table[24] =  736;  //57    232 - 235   456 - 459
         /* 400 */  FX_TVER_Channel_Table[25] =  464;  //54    212 - 215   468 - 471
         /* 416 */  FX_TVER_Channel_Table[26] =  992;  //59    224 - 227   448 - 451
         /* 432 */  FX_TVER_Channel_Table[27] =  208;  //52    220 - 223   476 - 479
         /* 448 */  FX_TVER_Channel_Table[28] =  752;  //61    248 - 251   488 - 491
         /* 464 */  FX_TVER_Channel_Table[29] =  448;  //50    196 - 199   500 - 503
         /* 480 */  FX_TVER_Channel_Table[30] = 1008;  //63    240 - 243   480 - 483
         /* 496 */  FX_TVER_Channel_Table[31] =  192;  //48    204 - 207   508 - 511

         /* 512 */  FX_TVER_Channel_Table[32] =   32;  //8      44 -  47    76 -  79
         /* 528 */  FX_TVER_Channel_Table[33] =  784;  //7      16 -  19    80 -  83
         /* 544 */  FX_TVER_Channel_Table[34] =  288;  //10     36 -  39    68 -  71
         /* 560 */  FX_TVER_Channel_Table[35] =  528;  //5      24 -  27    88 -  91
         /* 576 */  FX_TVER_Channel_Table[36] =   48;  //12     60 -  63   108 - 111
         /* 592 */  FX_TVER_Channel_Table[37] =  768;  //3       0 -   3   112 - 115
         /* 608 */  FX_TVER_Channel_Table[38] =  304;  //14     52 -  55   100 - 103
         /* 624 */  FX_TVER_Channel_Table[39] =  512;  //1       8 -  11   120 - 123

         /* 640 */  FX_TVER_Channel_Table[40] =  160;  //40    172 - 175   332 - 335
         /* 656 */  FX_TVER_Channel_Table[41] =  912;  //39    144 - 147   336 - 339
         /* 672 */  FX_TVER_Channel_Table[42] =  416;  //42    164 - 167   324 - 327
         /* 688 */  FX_TVER_Channel_Table[43] =  656;  //37    152 - 155   344 - 347
         /* 704 */  FX_TVER_Channel_Table[44] =  176;  //44    188 - 191   364 - 367
         /* 720 */  FX_TVER_Channel_Table[45] =  896;  //35    128 - 131   368 - 371
         /* 736 */  FX_TVER_Channel_Table[46] =  432;  //46    180 - 183   356 - 359
         /* 752 */  FX_TVER_Channel_Table[47] =  640;  //33    136 - 139   376 - 379

         /* 768 */  FX_TVER_Channel_Table[48] =   96;  //24    108 - 111   204 - 207
         /* 784 */  FX_TVER_Channel_Table[49] =  848;  //23     80 -  83   208 - 211
         /* 800 */  FX_TVER_Channel_Table[50] =  352;  //26    100 - 103   196 - 199
         /* 816 */  FX_TVER_Channel_Table[51] =  592;  //21     88 -  91   216 - 219
         /* 832 */  FX_TVER_Channel_Table[52] =  112;  //28    124 - 127   236 - 239
         /* 848 */  FX_TVER_Channel_Table[53] =  832;  //19     64 -  67   240 - 243
         /* 864 */  FX_TVER_Channel_Table[54] =  368;  //30    116 - 119   228 - 231
         /* 880 */  FX_TVER_Channel_Table[55] =  576;  //17     72 -  75   248 - 251

         /* 896 */  FX_TVER_Channel_Table[56] =  224;  //56    236 - 239   460 - 463
         /* 912 */  FX_TVER_Channel_Table[57] =  976;  //55    208 - 211   464 - 467
         /* 928 */  FX_TVER_Channel_Table[58] =  480;  //58    228 - 231   452 - 455
         /* 944 */  FX_TVER_Channel_Table[59] =  720;  //53    216 - 219   472 - 475
         /* 960 */  FX_TVER_Channel_Table[60] =  240;  //60    252 - 255   492 - 495
         /* 976 */  FX_TVER_Channel_Table[61] =  960;  //51    192 - 195   496 - 499
         /* 992 */  FX_TVER_Channel_Table[62] =  496;  //62    244 - 247   484 - 487
        /* 1008 */  FX_TVER_Channel_Table[63] =  704;  //49    200 - 203   504 - 507

      // This list sorted by Robot Slot
                                    //FX/HS     Robot  HS         FX
                 //                 Base Chan   Slot   Pin        Channel
         HSFX_Base_Channel_Table[ 0] =  124;  //0      12 -  15   124 - 127
         HSFX_Base_Channel_Table[ 1] =  120;  //1       8 -  11   120 - 123
         HSFX_Base_Channel_Table[ 2] =  116;  //2       4 -  7    116 - 119
         HSFX_Base_Channel_Table[ 3] =  112;  //3       0 -  3    112 - 115
         HSFX_Base_Channel_Table[ 4] =   92;  //4      28 -  31    92 -  95
         HSFX_Base_Channel_Table[ 5] =   88;  //5      24 -  27    88 -  91
         HSFX_Base_Channel_Table[ 6] =   84;  //6      20 -  23    84 -  87
         HSFX_Base_Channel_Table[ 7] =   80;  //7      16 -  19    80 -  83

         HSFX_Base_Channel_Table[ 8] =   76;  //8      44 -  47    76 -  79
         HSFX_Base_Channel_Table[ 9] =   72;  //9      40 -  43    72 -  75
         HSFX_Base_Channel_Table[10] =   68;  //10     36 -  39    68 -  71
         HSFX_Base_Channel_Table[11] =   64;  //11     32 -  35    64 -  67
         HSFX_Base_Channel_Table[12] =  108;  //12     60 -  63   108 - 111
         HSFX_Base_Channel_Table[13] =  104;  //13     56 -  59   104 - 107
         HSFX_Base_Channel_Table[14] =  100;  //14     52 -  55   100 - 103
         HSFX_Base_Channel_Table[15] =   96;  //15     48 -  51    96 -  99

         HSFX_Base_Channel_Table[16] =  380;  //16    140 - 143   380 - 383
         HSFX_Base_Channel_Table[17] =  376;  //17    136 - 139   376 - 379
         HSFX_Base_Channel_Table[18] =  372;  //18    132 - 135   372 - 375
         HSFX_Base_Channel_Table[19] =  368;  //19    128 - 131   368 - 371
         HSFX_Base_Channel_Table[20] =  348;  //20    156 - 159   348 - 351
         HSFX_Base_Channel_Table[21] =  344;  //21    152 - 155   344 - 347
         HSFX_Base_Channel_Table[22] =  340;  //22    148 - 151   340 - 343
         HSFX_Base_Channel_Table[23] =  336;  //23    144 - 147   336 - 339

         HSFX_Base_Channel_Table[24] =  332;  //24    172 - 175   332 - 335
         HSFX_Base_Channel_Table[25] =  328;  //25    168 - 171   328 - 331
         HSFX_Base_Channel_Table[26] =  324;  //26    164 - 167   324 - 327
         HSFX_Base_Channel_Table[27] =  320;  //27    160 - 163   320 - 323
         HSFX_Base_Channel_Table[28] =  364;  //28    188 - 191   364 - 367
         HSFX_Base_Channel_Table[29] =  360;  //29    184 - 187   360 - 363
         HSFX_Base_Channel_Table[30] =  356;  //30    180 - 183   356 - 359
         HSFX_Base_Channel_Table[31] =  352;  //31    176 - 179   352 - 355

         HSFX_Base_Channel_Table[32] =  252;  //32     76 -  79   252 - 255
         HSFX_Base_Channel_Table[33] =  248;  //33     72 -  75   248 - 251
         HSFX_Base_Channel_Table[34] =  244;  //34     68 -  71   244 - 247
         HSFX_Base_Channel_Table[35] =  240;  //35     64 -  67   240 - 243
         HSFX_Base_Channel_Table[36] =  220;  //36     92 -  95   220 - 223
         HSFX_Base_Channel_Table[37] =  216;  //37     88 -  91   216 - 219
         HSFX_Base_Channel_Table[38] =  212;  //38     84 -  87   212 - 215
         HSFX_Base_Channel_Table[39] =  208;  //39     80 -  83   208 - 211

         HSFX_Base_Channel_Table[40] =  204;  //40    108 - 111   204 - 207
         HSFX_Base_Channel_Table[41] =  200;  //41    104 - 107   200 - 203
         HSFX_Base_Channel_Table[42] =  196;  //42    100 - 103   196 - 199
         HSFX_Base_Channel_Table[43] =  192;  //43     96 -  99   192 - 195
         HSFX_Base_Channel_Table[44] =  236;  //44    124 - 127   236 - 239
         HSFX_Base_Channel_Table[45] =  232;  //45    120 - 123   232 - 235
         HSFX_Base_Channel_Table[46] =  228;  //46    116 - 119   228 - 231
         HSFX_Base_Channel_Table[47] =  224;  //47    112 - 115   224 - 227

         HSFX_Base_Channel_Table[48] =  508;  //48    204 - 207   508 - 511
         HSFX_Base_Channel_Table[49] =  504;  //49    200 - 203   504 - 507
         HSFX_Base_Channel_Table[50] =  500;  //50    196 - 199   500 - 503
         HSFX_Base_Channel_Table[51] =  496;  //51    192 - 195   496 - 499
         HSFX_Base_Channel_Table[52] =  476;  //52    220 - 223   476 - 479
         HSFX_Base_Channel_Table[53] =  472;  //53    216 - 219   472 - 475
         HSFX_Base_Channel_Table[54] =  468;  //54    212 - 215   468 - 471
         HSFX_Base_Channel_Table[55] =  464;  //55    208 - 211   464 - 467

         HSFX_Base_Channel_Table[56] =  460;  //56    236 - 239   460 - 463
         HSFX_Base_Channel_Table[57] =  456;  //57    232 - 235   456 - 459
         HSFX_Base_Channel_Table[58] =  452;  //58    228 - 231   452 - 455
         HSFX_Base_Channel_Table[59] =  448;  //59    224 - 227   448 - 451
         HSFX_Base_Channel_Table[60] =  492;  //60    252 - 255   492 - 495
         HSFX_Base_Channel_Table[61] =  488;  //61    248 - 251   488 - 491
         HSFX_Base_Channel_Table[62] =  484;  //62    244 - 247   484 - 487
         HSFX_Base_Channel_Table[63] =  480;  //63    240 - 243   480 - 483

         /* Robot Slot To FX Channel Matrix */
         Robot_Slot_To_FX_Channel[ 0] =  112;
         Robot_Slot_To_FX_Channel[ 1] =  624;
         Robot_Slot_To_FX_Channel[ 2] =   80;
         Robot_Slot_To_FX_Channel[ 3] =  592;
         Robot_Slot_To_FX_Channel[ 4] =   48;
         Robot_Slot_To_FX_Channel[ 5] =  560;
         Robot_Slot_To_FX_Channel[ 6] =   16;
         Robot_Slot_To_FX_Channel[ 7] =  528;

         Robot_Slot_To_FX_Channel[ 8] =  512;
         Robot_Slot_To_FX_Channel[ 9] =    0;
         Robot_Slot_To_FX_Channel[10] =  544;
         Robot_Slot_To_FX_Channel[11] =   32;
         Robot_Slot_To_FX_Channel[12] =  576;
         Robot_Slot_To_FX_Channel[13] =   64;
         Robot_Slot_To_FX_Channel[14] =  608;
         Robot_Slot_To_FX_Channel[15] =   96;

         Robot_Slot_To_FX_Channel[16] =  368;
         Robot_Slot_To_FX_Channel[17] =  880;
         Robot_Slot_To_FX_Channel[18] =  336;
         Robot_Slot_To_FX_Channel[19] =  848;
         Robot_Slot_To_FX_Channel[20] =  304;
         Robot_Slot_To_FX_Channel[21] =  816;
         Robot_Slot_To_FX_Channel[22] =  272;
         Robot_Slot_To_FX_Channel[23] =  784;

         Robot_Slot_To_FX_Channel[24] =  768;
         Robot_Slot_To_FX_Channel[25] =  256;
         Robot_Slot_To_FX_Channel[26] =  800;
         Robot_Slot_To_FX_Channel[27] =  288;
         Robot_Slot_To_FX_Channel[28] =  832;
         Robot_Slot_To_FX_Channel[29] =  320;
         Robot_Slot_To_FX_Channel[30] =  864;
         Robot_Slot_To_FX_Channel[31] =  352;

         Robot_Slot_To_FX_Channel[32] =  240;
         Robot_Slot_To_FX_Channel[33] =  752;
         Robot_Slot_To_FX_Channel[34] =  208;
         Robot_Slot_To_FX_Channel[35] =  720;
         Robot_Slot_To_FX_Channel[36] =  176;
         Robot_Slot_To_FX_Channel[37] =  688;
         Robot_Slot_To_FX_Channel[38] =  144;
         Robot_Slot_To_FX_Channel[39] =  656;

         Robot_Slot_To_FX_Channel[40] =  640;
         Robot_Slot_To_FX_Channel[41] =  128;
         Robot_Slot_To_FX_Channel[42] =  672;
         Robot_Slot_To_FX_Channel[43] =  160;
         Robot_Slot_To_FX_Channel[44] =  704;
         Robot_Slot_To_FX_Channel[45] =  192;
         Robot_Slot_To_FX_Channel[46] =  736;
         Robot_Slot_To_FX_Channel[47] =  224;

         Robot_Slot_To_FX_Channel[48] =  496;
         Robot_Slot_To_FX_Channel[49] =  1008;
         Robot_Slot_To_FX_Channel[50] =  464;
         Robot_Slot_To_FX_Channel[51] =  976;
         Robot_Slot_To_FX_Channel[52] =  432;
         Robot_Slot_To_FX_Channel[53] =  944;
         Robot_Slot_To_FX_Channel[54] =  400;
         Robot_Slot_To_FX_Channel[55] =  912;

         Robot_Slot_To_FX_Channel[56] =  896;
         Robot_Slot_To_FX_Channel[57] =  384;
         Robot_Slot_To_FX_Channel[58] =  928;
         Robot_Slot_To_FX_Channel[59] =  416;
         Robot_Slot_To_FX_Channel[60] =  960;
         Robot_Slot_To_FX_Channel[61] =  448;
         Robot_Slot_To_FX_Channel[62] =  992;
         Robot_Slot_To_FX_Channel[63] =  480;

/* ==================================================== */

         int32 botSlot, slotCnt;
         for (botSlot = 0; botSlot < 64; botSlot++)
         {
            int32 thetaBase = (botSlot % NUM_ROUTE_SEEDS); // seed to use
            int32 baseRobotPin = route_seeds[thetaBase] + ((botSlot >> 2) * 16);
            int32 baseFX_Pin = Robot_Slot_To_FX_Channel[botSlot];
            int32 baseHS_Pin = HSFX_Base_Channel_Table[botSlot];
            for (slotCnt = 0; slotCnt < 20; slotCnt++)
            {
//printf("Slot %d, location %d\n", botSlot, slotCnt);
               if (slotCnt < 4)
               {
                  robotPinInfo[botSlot][slotCnt].robotChanInfo = baseRobotPin + 0x8000 + (0x1000 * slotCnt);
                  robotPinInfo[botSlot][slotCnt].testerChanInfo = baseHS_Pin + slotCnt;
//printf("  robotChanInfo (HS)  = 0x%X\n", robotPinInfo[botSlot][slotCnt].robotChanInfo);
//printf("  testerChanInfo (HS) = 0x%X\n", robotPinInfo[botSlot][slotCnt].testerChanInfo);
               }
               else
               {
                  int32 slotRel = slotCnt - 4;
                  robotPinInfo[botSlot][slotCnt].robotChanInfo = baseRobotPin + slotRel;
                  robotPinInfo[botSlot][slotCnt].testerChanInfo = baseFX_Pin + slotRel;
//printf("  robotChanInfo (FX)  = 0x%X\n", robotPinInfo[botSlot][slotCnt].robotChanInfo);
//printf("  testerChanInfo (FX) = 0x%X\n", robotPinInfo[botSlot][slotCnt].testerChanInfo);
               }
               robotPinInfo[botSlot][slotCnt].enabled = FALSE;
            }  //Slot pin loop
         }  //Slot loop
      }  //FX2_TVER_Map
};


class RobotPath {
    evc_Pgid pins;
    int channel_xref[ROBOT_CHANNELS]; // tester chan domain
    int chanctr;
    int iterator;
    Adapter_Map *adapter_map;

public:
    RobotPath() : chanctr(0), iterator(0) {};
    RobotPath(evc_Pgid Pins, Adapter_Map *map = NULL) : chanctr(0), iterator(0), adapter_map(map) { SetPins(Pins); };
//    void SetPins (evc_Pgid Pins);

    void InitIteration() { iterator = 0; };
    int GetFirstPin() { return channel_xref[0]; };
    int GetNextPin() { return ((iterator < chanctr) ? channel_xref[iterator++] : -1); };
    int GetNextPin(int &tester_pin, int &robot_pin) {
       tester_pin = (iterator < chanctr) ? channel_xref[iterator++] : -1; // tester chan
       robot_pin = (adapter_map) ? adapter_map->get_dut_channel(tester_pin) : tester_pin; // robot chan
       return (tester_pin);
    };
    int GetPinCount() { return (chanctr); };

inline void
SetPins (evc_Pgid Test_pins) 
{
    pins = Test_pins;
   // initialize the channel_xref array so that the robot will follow an S path.
   chanctr = 0;

   int32 thetanum, thetamod, thetadiv;
   int32 dutChan, startpin, stoppin;  // robot channel domain
   int increment;
   boolean hsPinFound = FALSE;

   EV_Pgid pin; // tester pin domain
   int  ii = 0, jj = 0, slot = 0, seed = 0, pinTC = 0, pin_index = 0, route_seed_index = 0;
   boolean slot_enable[ROBOT_CHANNELS/PINS_PER_PE]; // robot channel domain
   boolean inv_order = FALSE;

   for(ii = 0; ii < ROBOT_CHANNELS; ii++)
      channel_xref[ii] = -1;

   for(ii = 0; ii < (ROBOT_CHANNELS/PINS_PER_PE); ii++)
      slot_enable[ii] = FALSE;
   
   //Loop through all 64 possible theta axis, calculate the pins in each theta setting,
   //and write them into the channel_xref array.  To make the "S" pattern, all EVEN theta
   //setting will count up from the minimum value and all ODD theta setting will count
   //down from the maximum value.  The route_seeds array is used as a starting point for
   //each of the four 256 pin groups.  The theta number mod 4 is used to determine which
   //route_seeds to use.  The theta number div 4 is multiplied by 16 and added to the
   //appropriate route_seeds to get the proper starting pin.

   for( pin_index = 0; pin_index < Test_pins.NumPins(); pin_index++ ) {  //find pins and slots involved
      pin = Test_pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum(); // pin channel

      if (pinTC < 0 || pinTC > ROBOT_CHANNELS) 
         continue; // skip illegal pins


      int dut_pin = (adapter_map) ? adapter_map->get_dut_channel(pinTC) : pinTC; // get robot channel
      if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] == EVb_PECHS)
      {
         adapter_map->setPinEnable(dut_pin); // enable robot channel
//printf("RobotPath::SetPins - enable HS pin %d (dut_pin 0x%X)\n", pinTC, dut_pin);  //offsetPin);
         hsPinFound = TRUE;
      }
      else
      {
         adapter_map->setPinEnable(dut_pin); // enable robot channel
//printf("RobotPath::SetPins - enable pin %d (dut_pin 0x%X)\n", pinTC, dut_pin);
      }

      route_seed_index = route_seed_indices[(dut_pin & 0x7FF) / 256];
      slot = ((((dut_pin & 0x7FF) % 256)/PINS_PER_PE) * NUM_ROUTE_SEEDS) + route_seed_index;
      slot_enable[slot] = TRUE;  // enable robot board slot
   }

   // Now loop through all slots (thetanum) and if the slot is used we then
   // stuff the channel_xref array with the pin numbers in the appropriate order.
   // 64 slots in 1024 pin tester(ROBOT_CHANNELS/PINS_PER_PE)
   for (thetanum = 0; thetanum < (ROBOT_CHANNELS/PINS_PER_PE); thetanum++) 
   {
      if (!slot_enable[thetanum])
         continue;

      thetamod = (thetanum % NUM_ROUTE_SEEDS); // seed to use
      thetadiv = thetanum / NUM_ROUTE_SEEDS;   // which one of the four sets of slots
      robot_pin_info *slotInfo = adapter_map->getRobotSlotInfo(thetanum);

      if (!hsPinFound)
      {
         //if no HS pins found then do the olde serpentine pattern.
         if (inv_order)
         {
            startpin = 19;  //stoppin + 15;
            stoppin = 4;    //route_seeds[thetamod] + (thetadiv * 16);
            increment = -1;
            inv_order = FALSE;
         } else {
            startpin = 4;  //route_seeds[thetamod] + (thetadiv * 16);
            stoppin = 19;  //startpin + 15;
            increment = 1;
            inv_order = TRUE;
         }
      }
      else
      {
         startpin = 0;
         stoppin = 19;
         increment = 1;
         inv_order = FALSE;
      }

      // iterate over channels in robot board slot
      if (slotInfo != NULL)
      {
         int sltCnt;
         for (sltCnt = startpin; ((sltCnt <= stoppin) && (increment == 1)) ||
                 ((sltCnt >= stoppin) && (increment == -1)); sltCnt += increment)
         {
            if (slotInfo[sltCnt].enabled) // see if robot channel is enabled
            {  // get tester channel from robot channel
//printf("RobotPath::SetPins - channel_xref %4d = %4d (dutchan = 0x%X, (%4d))\n",
//                      chanctr, slotInfo[sltCnt].testerChanInfo, slotInfo[sltCnt].robotChanInfo, slotInfo[sltCnt].robotChanInfo & 0x7FF);
               channel_xref[chanctr++] = slotInfo[sltCnt].testerChanInfo; // add tester channel to list
            }
         }
      }
   }  //end for(theta_num)
//printf("RobotPath::SetPINS - found a total of %d pins\n", chanctr);
}  //SetPins

};

//static
//ostream &operator<< (ostream &out, RobotPath &robotPath) 
//{
//   robotPath.InitIteration ();
//   int pin_idx;
//   while (((pin_idx = robotPath.GetNextPin()) != -1)) {
//      out << pin_idx << ", ";
//   }
//   out << endl;
//   return out;
//}


#endif

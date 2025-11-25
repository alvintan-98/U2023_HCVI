/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIDecodeDieID.cpp                 ***/
/***                    Description: TIDecodeDieID source file       ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <TIFuseFarmSupport.h>
#include "TITypes.hxx"
#include "TWPDL.h"
#include "TWPDLexterns.h"

#define DieID_DEBUG 0  
char TIDecodeDieIDErrStr[BIGBUFSIZE] = "";

enum dieid_tech { C05 = 0,
		  C035 = 1,
		  C027_R1p21 = 2,
		  C027_R1p33 = 3,
		  C021 = 4,
		  C021_LBEBITS = 5,
		  C021_MAKEBITS = 6,
		  C021_ALLBITS = 7,
		  C021_GS60 = 8,
		  C014 = 9,
		  UPP = 10
}; // enum dieid_tech
enum ChkSumBits { No_LBE_MAKE = 0,
		  LBEBITS = 1,
		  MAKEBITS = 2,
		  ALLBITS = 3
}; // enum ChkSumBits
enum BitOrder { LSB_XCoord = 0,
		MSB_XCoord = 1
}; // enum BitOrder


TMResultM TIDecodeDieID(IntS1D UsrDieIDOrder, StringS UsrFabCode, EnumS<dieid_tech> Technology, EnumS<ChkSumBits>
ChkSumInc, EnumS<BitOrder> FirstBitOrder, StringM DieIDStr, IntS FabSite, BoolS Datalog, BoolS TWDatalog, 
IntM& DEVX, IntM& DEVY, IntM& DEVWAF, StringM& DEVLOT, StringM& DEVFAB, StringM& DEVFABBE, StringM& DEVDESREV,
StringM& DEVWAFID, StringM& DEVSUCCESS, StringM& DEVTESTCODE, StringM& DEVMEMREPAIR, StringM& DEVRESERVED,
StringM& DEVRESERVED2, StringM& DEVRESERVED3, StringM& DEVRESERVED4, StringM& DEVCB, StringM& DEVMISC, StringM&
DEVREG)
{
    
  if (Technology == UTL_VOID) {
       sprintf(TIDecodeDieIDErrStr, "TIDecodeDieID::ERROR - Received invalid Technology\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, TIDecodeDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (TM_PARAM_FAIL);     
  }
  
  if (ChkSumInc == UTL_VOID) {
       sprintf(TIDecodeDieIDErrStr, "TIDecodeDieID::ERROR - Received invalid ChkSumInc\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, TIDecodeDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (TM_PARAM_FAIL);     
  }
  
  if (FirstBitOrder == UTL_VOID) {
       sprintf(TIDecodeDieIDErrStr, "TIDecodeDieID::ERROR - Received invalid FirstBitOrder\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, TIDecodeDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (TM_PARAM_FAIL);     
  }
  
  if (FabSite == UTL_VOID) {
       sprintf(TIDecodeDieIDErrStr, "TIDecodeDieID::ERROR - Received invalid FabSite\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, TIDecodeDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (TM_PARAM_FAIL);     
  }

     /***************************************************************************************************
  *      C035 DieID Register Format:  Q63-Q0                                                           *
  *                                                                                                    *
  *                         C05 DieID Spec                C035 DieID Spec               UPP            *
  *      Name               Q    # bits   Values         Q   # bits Values        Q   # bits Values    *
  *      -------------     ----- ----- ------------    ----- ----- ------------ ----- ----- ---------- *
  *      X-Coordinate        7:0     8 0-255            7:0     8  0-255         7:0     8  0-255      *
  *      Y-Coordinate       15:8     8 0-255           15:8     8  0-255        15:8     8  0-255      *
  *      Wafer Number       21:16    6 0-63            21:16    6  0-63         21:16    6  0-63       *
  *      Lot Number         45:22   24 0-16777215      45:22   24  0-16777215   45:22   24  0-16777215 *
  *      FabFE              48:46    3 0-7             48:46    3  0-7          55,48:46 4  0-15       *
  *      DesignRev         N/A:N/A   0                 52:49    4  0-15         52:49    4  0-15       *
  *      Test Code          52:51    2 0-3             53:53    1  0-1          53:53    1  0-1        *
  *      Mem_Repaired       55:53    3 0-7             54:54    1  0-1          54:54    1  0-1        *
  *      Reserved1          50:49    2 0-3             55:55    1  0-1           N/A                   *
  *      checksum           63:56    8 0-255           63:56    8  0-255        63:56    8  0-255      *
  *****************************************************************************************************/

   /************************************************************************************************************************
  *     C027, C021 & C014 DieID Register Format:  Q127-Q0                                                                  *
  *                                                                                                                        *
  *                        C027 DieID Spec R1.21            C027 DieID Spec R1.33                C021 & C014               *
  *     Name               Q      # bits  Values             Q      # bits  Values           Q     # bits  Values          *
  *     -------------     -----    ----- ----------        -----    ----- ----------         ----- ------- ----------      *
  *     X-Coordinate      11:0        12 0-4095            11:0        12 0-4095            11:0        12 0-4095          *
  *     Y-Coordinate      23:12       12 0-4095            23:12       12 0-4095            23:12       12 0-4095          *
  *     Wafer Number      31:24        8 0-255             29:24        6 0-63              29:24        6 0-63            *
  *     Lot Number        55:32       24 0-16777215        55:32       24 0-16777215        55:32       24 0-16777215      *
  *     FabFE             59:56        4 0-15              59:56        4 0-15              60:56        5 0-31            *
  *     FabBE            N/A:N/A                           69:66        4 0-15              63:61        3 0-7             *
  *     DesignRev         63:60        4 0-15              64:60        5 0-31             100:96        5 0-31            *
  *     Test Code         64           1 0-1              N/A:N/A                          N/A:N/A                         *
  *     Mem_Repaired      65           1 0-1               65           1 0-1                101         1 0-1             *
  *     Reserved1        112:66       47 0-1073741823      31:30        2 0-3               31:30        2 0-3             *
  *     Reserved2        N/A:N/A                          112:72       41 0-2199023255552   95:64       32 0-4294967295    *
  *     Reserved3        N/A:N/A                           70           1 0-1              112:102      11 0-2047          *
  *     Reserved4        N/A:N/A                           71           1 0-1              N/A:N/A                         *
  *     Checksum         126:113      14 0-16383          126:113      14 0-16383          126:113      14 0-16383         *
  *     Not Used         127:127       1 0-1              127:127       1 0-1              127:127       1 0-1             *
  *************************************************************************************************************************/

  // DieID Definition per C05 DieID Definition (Technology = 0)
  int CHECKSUMWIDTH =   8;
  int XEnd          =   7;  int XStart        =   0;
  int YEnd          =  15;  int YStart        =   8;
  int WAFEREnd      =  21;  int WAFERStart    =  16;
  int LOTEnd        =  45;  int LOTStart      =  22;
  int FABFEEnd      =  48;  int FABFEStart    =  46;
  int FABBEEnd      =  -1;  int FABBEStart    =  -1;
  int DESREVEnd     =  -1;  int DESREVStart   =  -1;
  int TSTCODEEnd    =  52;  int TSTCODEStart  =  51;
  int MEMRPEnd      =  55;  int MEMRPStart    =  53;
  int RESERV1End    =  50;  int RESERV1Start  =  49;
  int RESERV2End    =  -1;  int RESERV2Start  =  -1;
  int RESERV3End    =  -1;  int RESERV3Start  =  -1;
  int RESERV4End    =  -1;  int RESERV4Start  =  -1;
  int CKSUMEnd      =  63;  int CKSUMStart    =  56;
  int UNUSEDEnd     =  -1;  int UNUSEDStart   =  -1;

  // DieID Definition per C035 DieID Definition (Technology = 1) & all Technologies for UPP devices
  if ((Technology == 1) || (Technology == 10)) {
     DESREVEnd     =  52;  DESREVStart   =  49;
     TSTCODEEnd    =  53;  TSTCODEStart  =  53;
     MEMRPEnd      =  54;  MEMRPStart    =  54;
     RESERV1End    =  55;  RESERV1Start  =  55;
  }

  // DieID Definition per C027 DieID Definition Rev. 1.21 (Technology = 2)
  if (Technology == 2) {
     CHECKSUMWIDTH =  14;
     XEnd          =  11;  XStart        =   0;
     YEnd          =  23;  YStart        =  12;
     WAFEREnd      =  31;  WAFERStart    =  24;
     LOTEnd        =  55;  LOTStart      =  32;
     FABFEEnd      =  59;  FABFEStart    =  56;
     DESREVEnd     =  63;  DESREVStart   =  60;
     TSTCODEEnd    =  64;  TSTCODEStart  =  64;
     MEMRPEnd      =  65;  MEMRPStart    =  65;
     RESERV1End    = 112;  RESERV1Start  =  66;
     CKSUMEnd      = 126;  CKSUMStart    = 113;
     UNUSEDEnd     = 127;  UNUSEDStart   = 127;
  }

  // DieID Definition per C027 DieID Definition Rev. 1.33 (Technology = 3)
  if (Technology == 3) {
     CHECKSUMWIDTH =  14;
     XEnd          =  11;  XStart        =   0;
     YEnd          =  23;  YStart        =  12;
     WAFEREnd      =  29;  WAFERStart    =  24;
     LOTEnd        =  55;  LOTStart      =  32;
     FABFEEnd      =  59;  FABFEStart    =  56;
     FABBEEnd      =  69;  FABBEStart    =  66;
     DESREVEnd     =  64;  DESREVStart   =  60;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
     MEMRPEnd      =  65;  MEMRPStart    =  65;
     RESERV1End    =  31;  RESERV1Start  =  30;
     RESERV2End    = 112;  RESERV2Start  =  72;
     RESERV3End    =  70;  RESERV3Start  =  70;
     RESERV4End    =  71;  RESERV4Start  =  71;
     CKSUMEnd      = 126;  CKSUMStart    = 113;
     UNUSEDEnd     = 127;  UNUSEDStart   = 127;
  }
  
  // DieID Definition for C021 & C014 (Technology = 4,5,6,7,8,9)
  if ((Technology >= 4) && (Technology <= 9)) {
     CHECKSUMWIDTH =  14;
     XEnd          =  11;  XStart        =   0;
     YEnd          =  23;  YStart        =  12;
     WAFEREnd      =  29;  WAFERStart    =  24;
     LOTEnd        =  55;  LOTStart      =  32;
     FABFEEnd      =  60;  FABFEStart    =  56;
     FABBEEnd      =  63;  FABBEStart    =  61;
     DESREVEnd     = 100;  DESREVStart   =  96;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
     MEMRPEnd      = 101;  MEMRPStart    = 101;
     RESERV1End    =  31;  RESERV1Start  =  30;
     RESERV2End    =  95;  RESERV2Start  =  64;
     RESERV3End    = 112;  RESERV3Start  = 102;
     CKSUMEnd      = 126;  CKSUMStart    = 113;
     UNUSEDEnd     = 127;  UNUSEDStart   = 127;
  }
  
  TMResultM MF_result = TM_PASS;
  Sites EnabledSites = ActiveSites;
  Sites present_sites = ActiveSites;
  SiteIter site_iter = EnabledSites.Begin();
  SITE EVs_site;
  StringM DEVRESERVEDTW;     
  StringM DEVRESERVED2TW;
  StringM DEVRESERVED3TW;
  StringM DEVRESERVED4TW;
  StringM DEVCBTW;
  StringM DEVREGTW;
  int strlen;
  int Maxbit;
  char FlipDieIDStr[BUFSIZE] = "";
  

  
  if ((Technology == 0) || (Technology == 1) || (Technology == 10)) Maxbit = 64;
  else Maxbit = 128;

  if (DieIDStr == UTL_VOID)  {
     sprintf(TIDecodeDieIDErrStr, "TIDecodeDieID::ERROR - Received invalid DieIDStr.\n\t"
  				  "  Please enter a valid string with %d bits of 0|1 characters.\n",
  				   Maxbit);
     ERR.ReportError(ERR_INVALID_PARAMETER, TIDecodeDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
     return(TM_PARAM_FAIL);
  }

  if (UsrDieIDOrder != UTL_VOID) {
      if(UsrDieIDOrder.GetSize() > Maxbit) {
  	 sprintf(TIDecodeDieIDErrStr, "TIDecodeDieID::ERROR - User dieID array has more than %d. \n"
  	                 "It should be exactly %d cells. \n", Maxbit, Maxbit );
         ERR.ReportError(ERR_INVALID_PARAMETER, TIDecodeDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
         return(TM_PARAM_FAIL);
      }   
      else if (UsrDieIDOrder.GetSize() < Maxbit) {
         sprintf(TIDecodeDieIDErrStr, "TIDecodeDieID::ERROR - User dieID array has less than %d. \n"
                         "It should be exactly %d cells. \n", Maxbit, Maxbit );
         ERR.ReportError(ERR_INVALID_PARAMETER, TIDecodeDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
         return(TM_PARAM_FAIL);
      }
  }

  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  { 
    EVs_site = site_iter.GetValue();
    strlen = DieIDStr[EVs_site].Length();
    
    if ((DieIDStr[EVs_site] == "") || (strlen != Maxbit)
         || (strspn(DieIDStr[EVs_site],"01") != strlen) )  {
       sprintf(TIDecodeDieIDErrStr, "TIDecodeDieID::ERROR - DieIDStr contains %d characters:\n\t%s\n"
                                    "  Please enter a valid string with %d bits of 0|1 characters.\n",
                                     strlen, (const char*)DieIDStr[EVs_site], Maxbit);
       ERR.ReportError(ERR_INVALID_PARAMETER, TIDecodeDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return(TM_PARAM_FAIL);
    }

    DEVX[EVs_site] = -1;
    DEVY[EVs_site] = -1;
    DEVWAF[EVs_site] = -1;
    DEVLOT[EVs_site] = "-1";
    DEVFAB[EVs_site] = "-1";
    DEVFABBE[EVs_site] = "-1";
    DEVDESREV[EVs_site] = "-1";
    DEVTESTCODE[EVs_site] = "-1";
    DEVMEMREPAIR[EVs_site] = "-1";
    DEVRESERVED[EVs_site] = "-1";
    DEVRESERVED2[EVs_site] = "-1";
    DEVRESERVED3[EVs_site] = "-1";
    DEVRESERVED4[EVs_site] = "-1";
    DEVMISC[EVs_site] = "-1";
    DEVWAFID[EVs_site] = "-1";
    DEVCB[EVs_site] = "-1";
    DEVSUCCESS[EVs_site] = "-1";
    DEVREG[EVs_site] = "-1";

    DEVRESERVEDTW[EVs_site] = "0b";
    DEVRESERVED2TW[EVs_site] = "0b";
    DEVRESERVED3TW[EVs_site] = "0b";
    DEVRESERVED4TW[EVs_site] = "0b";
    DEVCBTW[EVs_site] = "0b";
    DEVREGTW[EVs_site] = "0b";
 
    if (strspn(DieIDStr[EVs_site],"0") == Maxbit) {  // DieID is not programmed - Virgin die
       MF_result[EVs_site] = TM_FAIL;
       DEVSUCCESS[EVs_site] = "0";
       IO.Print(DEVREG[EVs_site], "%s", DieIDStr[EVs_site]);
       DEVREGTW[EVs_site] += DieIDStr[EVs_site];
       if (Datalog) {
         printf("\n\nSite #%d DieID: \n", EVs_site);
         printf("--------------\n");
         printf("DEVSUCCESS       : %s\n", (const char*)DEVSUCCESS[EVs_site]);
         printf("DieID Register   : %s\n", (const char*)DEVREGTW[EVs_site]);
         printf("                   (Misc bit, chksum,.................................................................................................,wafer, y, x) \n");
         printf("This Die has BAD DIEID. No other data processing will be done for this site.\n");
       }
    }
    else { // not a Virgin die
      // Convert DieIDStr format from character array into integer array
      int   bitcntr = 0;
      int d[128];
      for (bitcntr = 0; bitcntr < Maxbit; bitcntr++) {
          if (DieIDStr[EVs_site][bitcntr] == '0') d[bitcntr] = 0;
          else d[bitcntr] = 1;
          if (DieID_DEBUG) printf("dbit%d = %d\n", bitcntr, d[bitcntr]);
      }

      if (UsrDieIDOrder != UTL_VOID) {
          int  Mod_data[128];            
          for (bitcntr = 0; bitcntr < Maxbit; bitcntr++) {
              Mod_data[bitcntr] = d[(int)UsrDieIDOrder[bitcntr]];
          }
          for (bitcntr = 0; bitcntr < Maxbit; bitcntr++) {
              d[bitcntr] = Mod_data[bitcntr];
          }
      }

      if (FirstBitOrder == 0) {  // swap to make 1st bit of the array is the 1st bit X-Coordinate. 
         int bit = 0;
         int tmpDieIdReg = 0;
         int tmpDieIdReg2 = 0;
         for (int swapbit = (Maxbit-1); swapbit >= (Maxbit/2); swapbit--, bit++) { 
             tmpDieIdReg = d[swapbit];
             tmpDieIdReg2 = d[bit];
             d[bit] = tmpDieIdReg;
             d[swapbit] = tmpDieIdReg2;
         }
         if (DieID_DEBUG)
            for (bitcntr = 0; bitcntr < Maxbit; bitcntr++)
                 printf("swapped dbit%d = %d\n", bitcntr, d[bitcntr]);
      } // end if (FirstBitOrder == 0)   
      

      //***********************   Get DEVREG   ***********************//
      if (FirstBitOrder == 1) {
          strcpy(FlipDieIDStr, (const char*)DieIDStr[EVs_site]);
          FlipString(FlipDieIDStr);
	  DieIDStr[EVs_site] = FlipDieIDStr;
      }
      IO.Print(DEVREG[EVs_site], "%s", DieIDStr[EVs_site]);
      DEVREGTW[EVs_site] += DEVREG[EVs_site];

      //********************* Get X-Coordinate *********************//
      DEVX[EVs_site] = 0;

      for (int xbit_cntr = XEnd; xbit_cntr >= XStart; xbit_cntr--) {
         DEVX[EVs_site] = DEVX[EVs_site]*2 + d[xbit_cntr];
      }
	
      //********************* Get Y-Coordinate *********************//
      DEVY[EVs_site] = 0;

      for (int ybit_cntr = YEnd; ybit_cntr >= YStart; ybit_cntr--) {
         DEVY[EVs_site] = DEVY[EVs_site]*2 + d[ybit_cntr];
      }
	
      //********************** Get Wafer Number *******************//
      DEVWAF[EVs_site] = 0;
      char DEVWAFstr[5] = "";
      
      for (int wbit_cntr = WAFEREnd; wbit_cntr >= WAFERStart; wbit_cntr--) {
         DEVWAF[EVs_site] = DEVWAF[EVs_site]*2 + d[wbit_cntr];
      }
      if (DEVWAF[EVs_site] < 10) { sprintf(DEVWAFstr, "0%d", (int)DEVWAF[EVs_site]); } 
      else sprintf(DEVWAFstr, "%d", (int)DEVWAF[EVs_site]);
	
      //********************* Get Lot Number *********************//
      unsigned int intlot = 0;
      StringS lotstr("");
      int maxlotdigit = 7;

      for (int lbit_cntr = LOTEnd; lbit_cntr >= LOTStart; lbit_cntr--) {
         intlot = intlot*2 + d[lbit_cntr];
      }
      IO.Print(lotstr, "%ld", (IntS)intlot);
      if (lotstr.Length() > maxlotdigit) {
          printf("\nTIDecodeDieID::ERROR - Site %d: Lot ID %d contains "
                 "more than maximum %d digits for TI LotID.\n", EVs_site, intlot, maxlotdigit);
          printf("DieID register: %s \n", (const char*)DEVREG[EVs_site]);
          MF_result[EVs_site] = TM_FAIL;
          continue;
      }
      else {
          while (lotstr.Length() < maxlotdigit) {
            IO.Print(lotstr, "0%s", lotstr);
          }
      }

      IO.Print(DEVLOT[EVs_site],"%s",lotstr);
	
	
      //*********************** Get Fab Code ********************//
      int intfabfe = 0;
      int fbit_cntr = 0;     
       
      if (Technology == 10)  // all technologies for UPP devices
          intfabfe = intfabfe*2 + d[RESERV1End];
       
      for (fbit_cntr = FABFEEnd; fbit_cntr >= FABFEStart; fbit_cntr--) {
          intfabfe = intfabfe*2 + d[fbit_cntr];
      }
       
      if (UsrFabCode != UTL_VOID) {
	  int usrfabnum = UsrFabCode.Length();
	  char temp_fabcode[10] = "";
	  for (int fabnum = 0; fabnum < usrfabnum; fabnum++) {
             if (intfabfe == fabnum)
	     {
	       sprintf(temp_fabcode, "%c-", UsrFabCode[fabnum]);
	       DEVFAB[EVs_site] = temp_fabcode; 
	     }
	  }  
      } 
      else { // UsrFabCode is not defined 
          switch (Technology) {
            case 0:    // C05 Technology
               switch (intfabfe) {
                 case  1 :       DEVFAB[EVs_site] = "AK"; break;    /* ANAMSC     AFB1 Anam Fab         */
                 case  3 :       DEVFAB[EVs_site] = "D-"; break;    /* KFAB       KFAB       (200mm)    */
                 case  4 :       DEVFAB[EVs_site] = "E-"; break;    /* DM4FAB     DMOS4                 */
                 case  5 :       DEVFAB[EVs_site] = "C-"; break;    /* DM5FAB     DMOS5                 */
                 case  6 :       DEVFAB[EVs_site] = "4-"; break;    /* DM6FAB     DMOS6      (300mm)    */
                 case  7 :       DEVFAB[EVs_site] = "H-"; break;    /* MIHO6      MIHO6                 */
                 default :       DEVFAB[EVs_site] = "--"; break;    /* OPEN                             */
               }
               break;
            case 1:    // C035 Technology
               switch (intfabfe) {
                 case  0 :       DEVFAB[EVs_site] = "S-"; break;    /* FS_UMCI    UMCi       (300mm)    */
                 case  1 :       DEVFAB[EVs_site] = "K-"; break;    /* FS_UMC12A  UMCFAB12A  (300mm)    */
                 case  2 :       DEVFAB[EVs_site] = "G-"; break;    /* TSMC       TSMC Fab 6 (200mm)    */
                 case  3 :       DEVFAB[EVs_site] = "D-"; break;    /* KFAB       KFAB       (200mm)    */
                 case  4 : 
                 case  5 :  if (FabSite == DM4FAB)
                                 DEVFAB[EVs_site] = "E-";           /* DM4FAB     DMOS4                 */
                            else DEVFAB[EVs_site] = "C-";           /* DM5FAB     DMOS5                 */
                            break;
                 case  6 :       DEVFAB[EVs_site] = "4-"; break;    /* DM6FAB     DMOS6      (300mm)    */
                 case  7 :       DEVFAB[EVs_site] = "Q-"; break;    /* FS_UMC     UMCFAB8D   (200mm)    */
                 default :       DEVFAB[EVs_site] = "--"; break;    /* OPEN                             */
               }
               break;
            case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
            // C027 Rev 1.21, C027 Rev 1.33, C021 & C014 and all Technologies for UPP devices.
               switch (intfabfe) {
                 case  0 :       DEVFAB[EVs_site] = "S-"; break;    /* FS_UMCI    UMCi       (300mm)    */
                 case  1 :       DEVFAB[EVs_site] = "K-"; break;    /* FS_UMC12A  UMCFAB12A  (300mm)    */
                 case  2 :       DEVFAB[EVs_site] = "E-"; break;    /* FS_SMIC12E SMIC       (300mm)    */
                 case  3 :       DEVFAB[EVs_site] = "D-"; break;    /* KFAB       KFAB       (200mm)    */
                 case  4 :       DEVFAB[EVs_site] = "N-"; break;    /* FS_TSMC12  TSMCFAB12  (300mm)    */
                 case  5 :       DEVFAB[EVs_site] = "A-"; break;    /* FS_SMIC8A  SMIC       (200mm)    */
                 case  6 :       DEVFAB[EVs_site] = "4-"; break;    /* DM6FAB     DMOS6      (300mm)    */
                 case  7 :       DEVFAB[EVs_site] = "Q-"; break;    /* FS_UMC     UMCFAB8D   (200mm)    */
                 case  8 :       DEVFAB[EVs_site] = "P-"; break;    /* FS_TSMC14  TSMCFAB14  (300mm)    */
                 case  9 :       DEVFAB[EVs_site] = "7-"; break;    /* FS_CSM7    CSM7  chartered Fab 7 */
                 case  10:       DEVFAB[EVs_site] = "N-"; break;    /* FS_SAMSUNG1 SAMSUNG              */
                 default :       DEVFAB[EVs_site] = "--"; break;    /* OPEN                             */  
               }
          } // end switch Technology

          if ((Technology >= 3) && (Technology <= 10)) {
              // C027 Rev 1.33, C021 & C014 and all Technologies for UPP devices.
              int intfabbe = 0;
              for (fbit_cntr = FABBEEnd; fbit_cntr >= FABBEStart; fbit_cntr--) {
                   intfabbe = intfabbe*2 + d[fbit_cntr];
              }
              switch (intfabbe) {
                 case  1 :       DEVFABBE[EVs_site] = "K-"; break;    /* FS_UMC12A  UMCFAB12A  (300mm)    */
                 case  2 :       DEVFABBE[EVs_site] = "E-"; break;    /* FS_SMIC12E SMIC       (300mm)    */
                 case  3 :       DEVFABBE[EVs_site] = "D-"; break;    /* KFAB       KFAB       (200mm)    */
                 case  4 :       DEVFABBE[EVs_site] = "N-"; break;    /* FS_TSMC12  TSMCFAB12  (300mm)    */
                 case  5 :       DEVFABBE[EVs_site] = "A-"; break;    /* FS_SMIC8A  SMIC       (200mm)    */
                 case  6 :       DEVFABBE[EVs_site] = "4-"; break;    /* DM6FAB     DMOS6      (300mm)    */
                 case  7 :       DEVFABBE[EVs_site] = "Q-"; break;    /* FS_UMC     UMCFAB8D   (200mm)    */
                 case  8 :       DEVFABBE[EVs_site] = "P-"; break;    /* FS_TSMC14  TSMCFAB14  (300mm)    */
                 case  9 :       DEVFABBE[EVs_site] = "7-"; break;    /* FS_CSM7    CSM7  chartered Fab 7 */
                 case  10:       DEVFABBE[EVs_site] = "N-"; break;    /* FS_SAMSUNG1 SAMSUNG              */
                 default :       DEVFABBE[EVs_site] = "--"; break;    /* OPEN                             */  
              } // end switch (intfabbe)
          } // end if ((Technology >= 3) && (Technology <= 10))
      }  // end else // UsrFabCode is not defined
       
      //*********************** Get Revision Code *****************//
      unsigned int intdesrev  = 0;
      char temp_desrev[10] = "";
      for (int revcode_cntr = DESREVEnd; revcode_cntr >= DESREVStart; revcode_cntr--) {
         intdesrev = intdesrev*2 + d[revcode_cntr];
      }

      if (Technology == 0) 
           DEVDESREV[EVs_site] = "";
      else{ 
	if (intdesrev != 0)
	  sprintf(temp_desrev, "%c", ((int)intdesrev+64));
	else
	  sprintf(temp_desrev, "%c", 'Z');
	  
	DEVDESREV[EVs_site] = temp_desrev;
      }
      
      //************** Get Test Code / Memory Fail ****************//
      UnsignedS inttstcode =  0;
      
      if (((Technology >= 0) && (Technology <= 2)) || (Technology == 10)) {     
          for (int tbit_cntr = TSTCODEEnd; tbit_cntr >= TSTCODEStart; tbit_cntr--) {
            inttstcode = inttstcode*2 + d[tbit_cntr];
          }
      }
      IO.Print(DEVTESTCODE[EVs_site],"%d",inttstcode);
	
      //*********************** Get Mem Repair Code ***************//
      UnsignedS intmemrp = 0;

      for (int rambit_cntr = MEMRPEnd; rambit_cntr >= MEMRPStart; rambit_cntr--) {
          intmemrp = intmemrp*2 + d[rambit_cntr];
      }  
      IO.Print(DEVMEMREPAIR[EVs_site],"%d",intmemrp);
	
      //*********************** Get Reserved Code *****************//
      int  intresrv  = 0;
      int  rbit_cntr = 0;
      DEVRESERVED[EVs_site] = "";
      StringS temp_value;
      
      for (rbit_cntr = RESERV1End; rbit_cntr >= RESERV1Start; rbit_cntr--) {
         IO.Print(temp_value, "%d", (IntS)d[rbit_cntr]);
         DEVRESERVED[EVs_site] += temp_value;
      }
      DEVRESERVEDTW[EVs_site] += DEVRESERVED[EVs_site];

      if ((Technology >= 3) && (Technology <= 9)) {
         DEVRESERVED2[EVs_site] = "";
         DEVRESERVED3[EVs_site] = "";
         for (rbit_cntr = RESERV2End; rbit_cntr >= RESERV2Start; rbit_cntr--) {
	    IO.Print(temp_value, "%d", (IntS)d[rbit_cntr]);
            DEVRESERVED2[EVs_site] += temp_value;
         }
         DEVRESERVED2TW[EVs_site] += DEVRESERVED2[EVs_site];

         for (rbit_cntr = RESERV3End; rbit_cntr >= RESERV3Start; rbit_cntr--) {
	    IO.Print(temp_value, "%d", (IntS)d[rbit_cntr]);
            DEVRESERVED3[EVs_site] += temp_value;
         }
         DEVRESERVED3TW[EVs_site] += DEVRESERVED3[EVs_site];
      }
         
      if (Technology == 3) {
         DEVRESERVED4[EVs_site] = "";
         for (rbit_cntr = RESERV4End; rbit_cntr >= RESERV4Start; rbit_cntr--) {
	    IO.Print(temp_value, "%d", (IntS)d[rbit_cntr]);
            DEVRESERVED4[EVs_site] += temp_value;
         }
         DEVRESERVED4TW[EVs_site] += DEVRESERVED4[EVs_site];
      }

      //*********************** Get Unused string  ***********************//
      if ((Technology >= 2) && (Technology <= 9)) {
         StringS unusedstr("");
	 for (int ubit_cntr = UNUSEDEnd; ubit_cntr >= UNUSEDStart; ubit_cntr--) {
	    IO.Print(temp_value, "%d", (IntS)d[ubit_cntr]);
            unusedstr += temp_value;
         }
         DEVMISC[EVs_site] += unusedstr;
      }   
    
      //***********************    Get Wafer ID   *****************//
      IO.Print(DEVWAFID[EVs_site], "%s%s-%s", DEVFAB[EVs_site], DEVLOT[EVs_site], (StringS)DEVWAFstr); 

      //********************* Calculate Chksum *********************//
      int chkbits[128];
       
      if ((Technology == 0) || (Technology == 1) || (Technology == 10)) {  // Tech. C05, C035 & UPP
         chkbits[56] = (0^d[21]^d[22]^d[23]^d[24]^d[25]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]
                         ^d[35]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]
                         ^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
         chkbits[57] = (0^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]
                         ^d[20]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]
                         ^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
         chkbits[58] = (0^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]
                         ^d[20]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[46]^d[47]^d[48]
                         ^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
         chkbits[59] = (0^d[ 0]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[15]^d[16]^d[17]^d[18]^d[19]
                         ^d[20]^d[22]^d[23]^d[24]^d[25]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[40]^d[41]^d[42]
                         ^d[43]^d[44]^d[45]^d[52]^d[53]^d[54]^d[55]);
         chkbits[60] = (0^d[ 0]^d[ 1]^d[ 3]^d[ 4]^d[ 5]^d[ 6]^d[ 8]^d[ 9]^d[10]^d[12]^d[13]^d[14]^d[18]^d[19]
                         ^d[20]^d[21]^d[23]^d[24]^d[25]^d[27]^d[28]^d[29]^d[33]^d[34]^d[35]^d[37]^d[38]^d[39]
                         ^d[43]^d[44]^d[45]^d[49]^d[50]^d[51]^d[55]);
         chkbits[61] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 4]^d[ 5]^d[ 6]^d[ 7]^d[ 9]^d[10]^d[11]^d[13]^d[14]^d[16]^d[17]
                         ^d[20]^d[21]^d[22]^d[24]^d[25]^d[26]^d[28]^d[29]^d[31]^d[32]^d[35]^d[36]^d[38]^d[39]
                         ^d[41]^d[42]^d[45]^d[47]^d[48]^d[51]^d[54]);
         chkbits[62] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 5]^d[ 6]^d[ 7]^d[ 8]^d[10]^d[11]^d[12]^d[14]^d[15]^d[17]
                         ^d[19]^d[21]^d[22]^d[23]^d[25]^d[26]^d[27]^d[29]^d[30]^d[32]^d[34]^d[36]^d[37]^d[39]
                         ^d[40]^d[42]^d[44]^d[46]^d[48]^d[50]^d[53]);
         chkbits[63] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[11]^d[12]^d[13]^d[15]^d[16]
                         ^d[18]^d[21]^d[22]^d[23]^d[24]^d[26]^d[27]^d[28]^d[30]^d[31]^d[33]^d[36]^d[37]^d[38]
                         ^d[40]^d[41]^d[43]^d[46]^d[47]^d[49]^d[52]);
      } // end Tech. C05, C035 & UPP
      else if ((Technology == 4) || ((ChkSumInc == 0) && ((Technology == 8) || (Technology == 9)))) {  
         // C021 or C021_GS60 & C014 without LBE & MAKE bits
         chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                        ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                        ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 97]^d[ 98]^d[ 99];
         chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                        ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                        ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                        ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 99];
         chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                        ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                        ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 97]^d[ 99]^d[101];
         chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                        ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                        ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 96]^d[ 98]^d[100];
         chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                        ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                        ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 98]; 
         chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                        ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                        ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 98]^d[ 99]; 
         chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                        ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                        ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                        ^d[ 62]^d[ 99]^d[101];
         chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                        ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                        ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                        ^d[ 61]^d[ 98]^d[100];
         chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                        ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                        ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 98]^d[101];
         chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                        ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                        ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 98]^d[ 99]^d[100];
         chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                        ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                        ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 97]^d[ 98]^d[ 99]^d[101]; 
         chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                        ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                        ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 96]^d[ 97]^d[ 98]^d[100]^d[101]; 
         chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                        ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                        ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 96]^d[ 97]^d[ 99]^d[100]^d[101]; 
         chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                        ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                        ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 98]^d[ 99]^d[100];
      } // C021 or C021_GS60 & C014 without LBE & MAKE bits
      else if ((Technology == 5) || ((ChkSumInc == 1) && ((Technology == 8) || (Technology == 9)))) { 
         // C021_LBEBITS or C021_GS60 & C014 with LBE bits only
         chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                        ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                        ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 64]^d[ 66]^d[ 67]^d[ 68]^d[ 69]^d[ 73]
                        ^d[ 75]^d[ 78]^d[ 79]^d[ 82]^d[ 83]^d[ 84]^d[ 85]^d[ 90]^d[ 93]^d[ 94]^d[ 95]^d[ 97]
                        ^d[ 98]^d[ 99];
         chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                        ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                        ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                        ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 64]^d[ 65]^d[ 69]^d[ 72]^d[ 73]^d[ 74]^d[ 75]^d[ 77]
                        ^d[ 79]^d[ 81]^d[ 85]^d[ 89]^d[ 90]^d[ 92]^d[ 95]^d[ 96]^d[ 99];
         chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                        ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                        ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 74]
                        ^d[ 75]^d[ 76]^d[ 79]^d[ 80]^d[ 82]^d[ 83]^d[ 85]^d[ 88]^d[ 89]^d[ 90]^d[ 91]^d[ 93]
                        ^d[ 97]^d[ 99]^d[101];
         chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                        ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                        ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 73]
                        ^d[ 74]^d[ 75]^d[ 78]^d[ 79]^d[ 81]^d[ 82]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 92]
                        ^d[ 96]^d[ 98]^d[100];
         chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                        ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                        ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 72]
                        ^d[ 74]^d[ 75]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 88]
                        ^d[ 89]^d[ 90]^d[ 91]^d[ 93]^d[ 94]^d[ 98]; 
         chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                        ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                        ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 71]^d[ 74]^d[ 75]
                        ^d[ 76]^d[ 80]^d[ 81]^d[ 82]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 92]^d[ 94]^d[ 95]^d[ 98]
                        ^d[ 99]; 
         chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                        ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                        ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                        ^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 74]^d[ 78]^d[ 80]^d[ 81]^d[ 82]^d[ 83]
                        ^d[ 84]^d[ 86]^d[ 87]^d[ 88]^d[ 90]^d[ 91]^d[ 95]^d[ 99]^d[101];
         chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                        ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                        ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                        ^d[ 61]^d[ 64]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 73]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]
                        ^d[ 83]^d[ 85]^d[ 86]^d[ 87]^d[ 89]^d[ 90]^d[ 94]^d[ 98]^d[100];
         chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                        ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                        ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 69]^d[ 72]^d[ 73]
                        ^d[ 75]^d[ 76]^d[ 80]^d[ 81]^d[ 83]^d[ 86]^d[ 88]^d[ 89]^d[ 90]^d[ 94]^d[ 95]^d[ 98]
                        ^d[101];
         chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                        ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                        ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 64]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 73]^d[ 74]
                        ^d[ 78]^d[ 80]^d[ 83]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 95]^d[ 98]^d[ 99]^d[100];
         chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                        ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                        ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 72]^d[ 73]
                        ^d[ 77]^d[ 79]^d[ 82]^d[ 83]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 94]^d[ 97]^d[ 98]^d[ 99]
                        ^d[101]; 
         chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                        ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                        ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 64]^d[ 65]^d[ 67]^d[ 69]^d[ 70]^d[ 71]^d[ 72]
                        ^d[ 76]^d[ 78]^d[ 81]^d[ 82]^d[ 85]^d[ 86]^d[ 87]^d[ 88]^d[ 93]^d[ 96]^d[ 97]^d[ 98]
                        ^d[100]^d[101]; 
         chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                        ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                        ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 64]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 71]
                        ^d[ 75]^d[ 77]^d[ 80]^d[ 81]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 92]^d[ 95]^d[ 96]^d[ 97]
                        ^d[ 99]^d[100]^d[101]; 
         chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                        ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                        ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 70]
                        ^d[ 74]^d[ 76]^d[ 79]^d[ 80]^d[ 83]^d[ 84]^d[ 85]^d[ 86]^d[ 91]^d[ 94]^d[ 95]^d[ 96]
                        ^d[ 98]^d[ 99]^d[100];
      } // end C021_LBEBITS or C021_GS60 & C014 with LBE bits only
      else if ((Technology == 6) || ((ChkSumInc == 2) && ((Technology == 8) || (Technology == 9)))) { 
         // C021_MAKEBITS or C021_GS60 & C014 with MAKE bits only
         chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                        ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                        ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 97]^d[ 98]^d[ 99]^d[103]^d[104]^d[106]
                        ^d[107]^d[112];
         chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                        ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                        ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                        ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 99]^d[102]^d[104]^d[105]^d[107]^d[111]^d[112];
         chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                        ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                        ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 97]^d[ 99]^d[101]^d[107]^d[110]^d[111]
                        ^d[112];
         chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                        ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                        ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 96]^d[ 98]^d[100]^d[106]^d[109]^d[110]
                        ^d[111];
         chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                        ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                        ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 98]^d[103]^d[104]^d[105]^d[106]
                        ^d[107]^d[108]^d[109]^d[110]^d[112]; 
         chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                        ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                        ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 98]^d[ 99]^d[102]^d[105]^d[108]^d[109]
                        ^d[111]^d[112]; 
         chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                        ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                        ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                        ^d[ 62]^d[ 99]^d[101]^d[103]^d[106]^d[108]^d[110]^d[111]^d[112];
         chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                        ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                        ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                        ^d[ 61]^d[ 98]^d[100]^d[102]^d[105]^d[107]^d[109]^d[110]^d[111];
         chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                        ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                        ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 98]^d[101]^d[103]
                        ^d[107]^d[108]^d[109]^d[110]^d[112];
         chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                        ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                        ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 98]^d[ 99]^d[100]^d[102]^d[103]^d[104]^d[108]^d[109]
                        ^d[111]^d[112];
         chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                        ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                        ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 97]^d[ 98]^d[ 99]^d[101]^d[102]^d[103]^d[107]
                        ^d[108]^d[110]^d[111]; 
         chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                        ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                        ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 96]^d[ 97]^d[ 98]^d[100]^d[101]^d[102]^d[106]
                        ^d[107]^d[109]^d[110]; 
         chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                        ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                        ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 96]^d[ 97]^d[ 99]^d[100]^d[101]^d[105]
                        ^d[106]^d[108]^d[109]; 
         chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                        ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                        ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 98]^d[ 99]^d[100]^d[104]
                        ^d[105]^d[107]^d[108];      
      } // end C021_MAKEBITS or C021_GS60 & C014 with MAKE bits only
      else { // C027_R1p21, C027_R1p33, C021 & C014 ALLBITS Tech
         chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                        ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                        ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 64]^d[ 66]^d[ 67]^d[ 68]^d[ 69]^d[ 73]
                        ^d[ 75]^d[ 78]^d[ 79]^d[ 82]^d[ 83]^d[ 84]^d[ 85]^d[ 90]^d[ 93]^d[ 94]^d[ 95]^d[ 97]
                        ^d[ 98]^d[ 99]^d[103]^d[104]^d[106]^d[107]^d[112];
         chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                        ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                        ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                        ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 64]^d[ 65]^d[ 69]^d[ 72]^d[ 73]^d[ 74]^d[ 75]^d[ 77]
                        ^d[ 79]^d[ 81]^d[ 85]^d[ 89]^d[ 90]^d[ 92]^d[ 95]^d[ 96]^d[ 99]^d[102]^d[104]^d[105]
                        ^d[107]^d[111]^d[112];
         chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                        ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                        ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 74]
                        ^d[ 75]^d[ 76]^d[ 79]^d[ 80]^d[ 82]^d[ 83]^d[ 85]^d[ 88]^d[ 89]^d[ 90]^d[ 91]^d[ 93]
                        ^d[ 97]^d[ 99]^d[101]^d[107]^d[110]^d[111]^d[112];
         chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                        ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                        ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 73]
                        ^d[ 74]^d[ 75]^d[ 78]^d[ 79]^d[ 81]^d[ 82]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 92]
                        ^d[ 96]^d[ 98]^d[100]^d[106]^d[109]^d[110]^d[111];
         chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                        ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                        ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 72]
                        ^d[ 74]^d[ 75]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 88]
                        ^d[ 89]^d[ 90]^d[ 91]^d[ 93]^d[ 94]^d[ 98]^d[103]^d[104]^d[105]^d[106]^d[107]^d[108]
                        ^d[109]^d[110]^d[112]; 
         chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                        ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                        ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 71]^d[ 74]^d[ 75]
                        ^d[ 76]^d[ 80]^d[ 81]^d[ 82]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 92]^d[ 94]^d[ 95]^d[ 98]
                        ^d[ 99]^d[102]^d[105]^d[108]^d[109]^d[111]^d[112]; 
         chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                        ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                        ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                        ^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 74]^d[ 78]^d[ 80]^d[ 81]^d[ 82]^d[ 83]
                        ^d[ 84]^d[ 86]^d[ 87]^d[ 88]^d[ 90]^d[ 91]^d[ 95]^d[ 99]^d[101]^d[103]^d[106]^d[108]
                        ^d[110]^d[111]^d[112];
         chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                        ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                        ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                        ^d[ 61]^d[ 64]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 73]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]
                        ^d[ 83]^d[ 85]^d[ 86]^d[ 87]^d[ 89]^d[ 90]^d[ 94]^d[ 98]^d[100]^d[102]^d[105]^d[107]
                        ^d[109]^d[110]^d[111];
         chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                        ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                        ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 69]^d[ 72]^d[ 73]
                        ^d[ 75]^d[ 76]^d[ 80]^d[ 81]^d[ 83]^d[ 86]^d[ 88]^d[ 89]^d[ 90]^d[ 94]^d[ 95]^d[ 98]
                        ^d[101]^d[103]^d[107]^d[108]^d[109]^d[110]^d[112];
         chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                        ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                        ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 64]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 73]^d[ 74]
                        ^d[ 78]^d[ 80]^d[ 83]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 95]^d[ 98]^d[ 99]^d[100]
                        ^d[102]^d[103]^d[104]^d[108]^d[109]^d[111]^d[112];
         chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                        ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                        ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 72]^d[ 73]
                        ^d[ 77]^d[ 79]^d[ 82]^d[ 83]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 94]^d[ 97]^d[ 98]^d[ 99]
                        ^d[101]^d[102]^d[103]^d[107]^d[108]^d[110]^d[111];
         chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                        ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                        ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 64]^d[ 65]^d[ 67]^d[ 69]^d[ 70]^d[ 71]^d[ 72]
                        ^d[ 76]^d[ 78]^d[ 81]^d[ 82]^d[ 85]^d[ 86]^d[ 87]^d[ 88]^d[ 93]^d[ 96]^d[ 97]^d[ 98]
                        ^d[100]^d[101]^d[102]^d[106]^d[107]^d[109]^d[110];
         chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                        ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                        ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 64]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 71]
                        ^d[ 75]^d[ 77]^d[ 80]^d[ 81]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 92]^d[ 95]^d[ 96]^d[ 97]
                        ^d[ 99]^d[100]^d[101]^d[105]^d[106]^d[108]^d[109];
         chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                        ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                        ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 70]
                        ^d[ 74]^d[ 76]^d[ 79]^d[ 80]^d[ 83]^d[ 84]^d[ 85]^d[ 86]^d[ 91]^d[ 94]^d[ 95]^d[ 96]
                        ^d[ 98]^d[ 99]^d[100]^d[104]^d[105]^d[107]^d[108];
      } // end C027_R1p21, C027_R1p33, C021 & C14 ALLBITS Tech
       
      //*********************** Get Checksum string ***********************//
      int  cksum_cntr;
      DEVCB[EVs_site] = "";
       
      for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
           IO.Print(temp_value, "%d", (IntS)d[cksum_cntr]);
           DEVCB[EVs_site] += temp_value;
      }
      DEVCBTW[EVs_site] += DEVCB[EVs_site];
	
      //***********************   Get DEVSUCCESS   ***********************//
      StringS chksumbits("");

      for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
           IO.Print(temp_value, "%d", (IntS)chkbits[cksum_cntr]);
           chksumbits += temp_value;
      }

      if ((strcmp(DEVCB[EVs_site], chksumbits)) != 0) {
           DEVSUCCESS[EVs_site] = "0";
           MF_result[EVs_site] = TM_FAIL;
      }
      else {
           DEVSUCCESS[EVs_site] = "1";
           MF_result[EVs_site] = TM_PASS;
      }

      // Print to Dataviewer
      if (Datalog) {
         printf("\n\n");
         printf("Site #%d DieID:\n", EVs_site);
         printf("--------------\n");
         printf("DieID X          : %d\n", (int)DEVX[EVs_site]);
         printf("DieID Y          : %d\n", (int)DEVY[EVs_site]);
         printf("DieID Wafer      : %d\n", (int)DEVWAF[EVs_site]);
         printf("DieID Lot        : %s\n", (const char*)DEVLOT[EVs_site]);
         printf("DieID FabFE      : %s\n", (const char*)DEVFAB[EVs_site]);
         if ((Technology >= 3) && (Technology <= 9)) {
             printf("DieID FabBE      : %s\n", (const char*)DEVFABBE[EVs_site]);
             printf("DieID Reserved2  : %s\n", (const char*)DEVRESERVED2TW[EVs_site]);
             printf("DieID Reserved3  : %s\n", (const char*)DEVRESERVED3TW[EVs_site]);
         }
         if (Technology == 3)
             printf("DieID Reserved4  : %s\n", (const char*)DEVRESERVED4TW[EVs_site]);
         printf("DieID Reserved   : %s\n", (const char*)DEVRESERVEDTW[EVs_site]);
         if (((Technology >= 0) && (Technology <= 2)) || (Technology == 10))
             printf("DieID Test Code  : %s\n", (const char*)DEVTESTCODE[EVs_site]);
         printf("DieID MemRepair  : %s\n", (const char*)DEVMEMREPAIR[EVs_site]);
         if ((Technology >= 2) && (Technology <= 9)) 
             printf("DieID Unused Bit : %s\n", (const char*)DEVMISC[EVs_site]);
         if (Technology != 0) {
            printf("DieID Design Rev.: %s\n", (const char*)DEVDESREV[EVs_site]);
            printf("DEVSUCCESS       : %s\n", (const char*)DEVSUCCESS[EVs_site]);
         }
         printf("DieID WaferID    : %s\n", (const char*)DEVWAFID[EVs_site]);
         printf("DieID CheckSum   : %s\n", (const char*)DEVCBTW[EVs_site]);
         printf("DieID Register   : %s\n", (const char*)DEVREGTW[EVs_site]);
         printf("                   (Misc bit, chksum,.................................................................................................,wafer, y, x) \n");
      }  // if Datalog      
    } // end not a virgin die
  } // End of site loop

       
  if (TWDatalog) { // DieID's TWPDL statement
    site_iter = ActiveSites.Begin();
    for (site_iter.Begin(); !site_iter.End(); site_iter++)  
    {       
       EVs_site = site_iter.GetValue();
       RunTime.SetActiveSites(EVs_site); 

       //Log Testware Data
       if (strncmp(DEVSUCCESS[EVs_site], "1", 1) == 0) {
         TWPDLDataLogVariable("DEVX", DEVX, TWMinimumData);
         TWPDLDataLogVariable("DEVY", DEVY, TWMinimumData);
         TWPDLDataLogVariable("DEVWAF", DEVWAF, TWMinimumData);
         TWPDLDataLogText("DEVLOT", DEVLOT, TWMinimumData);
         TWPDLDataLogText("DEVFAB", DEVFAB, TWMinimumData);
         TWPDLDataLogText("DEVWAFID", DEVWAFID, TWMinimumData);
         TWPDLDataLogText("DEVMEMREPAIR", DEVMEMREPAIR, TWMinimumData);
         TWPDLDataLogText("DEVRESERVED", DEVRESERVEDTW, TWMinimumData);
         TWPDLDataLogText("DEVCB", DEVCBTW, TWMinimumData);
         TWPDLDataLogText("DEVREG", DEVREGTW, TWMinimumData);
	 
         if (Technology != 0) {
           TWPDLDataLogText("DEVDESREV", DEVDESREV, TWMinimumData);
           TWPDLDataLogText("DEVSUCCESS", DEVSUCCESS, TWMinimumData);	
         }
        
         if (((Technology >= 0) && (Technology <= 2)) || (Technology == 10)) 
           TWPDLDataLogText("DEVTESTCODE", DEVTESTCODE, TWMinimumData);
       
         if ((Technology >= 3) && (Technology <= 9)) {
           TWPDLDataLogText("DEVFABBE", DEVFABBE, TWMinimumData);
           TWPDLDataLogText("DEVRESERVED2", DEVRESERVED2TW, TWMinimumData);
           TWPDLDataLogText("DEVRESERVED3", DEVRESERVED3TW, TWMinimumData);
         }  

         if (Technology == 3) 
           TWPDLDataLogText("DEVRESERVED4", DEVRESERVED4TW, TWMinimumData);

         if ((Technology >= 2) && (Technology <= 9)) 
           TWPDLDataLogText("DEVMISC", DEVMISC, TWMinimumData);

       } // end if(DEVSUCCESS[EVs_site] == "1")
       else { // else (DEVSUCCESS[EVs_site] == "0")       
         TWPDLDataLogText("DEVREG", DEVREGTW, TWMinimumData);
         if (Technology != 0) 
           TWPDLDataLogText("DEVSUCCESS", DEVSUCCESS, TWMinimumData);
       } // end else (DEVSUCCESS[EVs_site] == "0")
    } // end EVs_site loop
  } // end if (TWDatalog)
  RunTime.SetActiveSites(present_sites);
     
  //----- Successful completion:
  return(MF_result);
}   

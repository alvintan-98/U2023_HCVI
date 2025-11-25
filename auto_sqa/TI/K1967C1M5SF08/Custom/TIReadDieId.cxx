 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIReadDieId.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 06/20/03 16:22:05
        PREVIOUS DELTA  : 06/20/03 16:22:05
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIReadDieId.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
      
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIReadDieId.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     03/23/04    First release of TIReadDieId         ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Author : Hong Ho, 03-23-04 
//  Purpose: TI standard method to read C05 and C035.  This method returns 
//           DieID parameters in the types required by Testware. 
//           
//  History:
//    03-23-04   -HH-   First release of TIReadDieId.
//                      Uses the tester independent stand alone function, 
//                      TIFuseFarmSupport.
//******************************************************************************

#include "TIReadDieId.hxx"
#include "TIReadDieId.mid"
#include "tm_globals.hxx"

#define DEBUG 0
#define BUFSIZE 1024
static int Maxbit = 64;

extern boolean EVe_ResponseDataReceive(int32 thread, int32 StartCycle, int32 NumCycles, evc_Pgid Pins, evc_ArrayId &Data, 
                          int32 &CyclesCollected);
extern boolean EVe_UpdateVectors( const char * PatName, int32 StartVector, int32 NumVectors, evc_Pgid Pins,  EV_String Data, 
                          int32 &BitsUpdated , int32 ReferenceVector = TR_NO_INT);
extern boolean EVe_GetLabelInfo (int32 ThreadNum, int32 RowInThread, const char * start_label, const char *&PatternName, 
                          int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount, int32 &labelAddrInPattern, 
                          int32 &labelCountInPattern, int32 &labelCountInThread);
extern boolean EVe_GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char *&PatternName, 
                          int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount);


//###################  Stand Alone Function ######################### 
void FlipString (char * str) {
  if (str == NULL)  return;
  int32 len = strlen(str);
  char *tmpstr = new char[len+2];
  int32 ii;
  for (ii = 0; ii < len; ii++)
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate
  tmpstr[ii] = '\0'; //Null terminate string
  strcpy(str,tmpstr); //copy it back
  delete[] tmpstr; 
  return;
}
//#########################################################################



//################################################################# Execute
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################
  
ev_multi_int32 TIReadDieId::Execute(void) {
    
//############## Run common initialization routine:
    if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIReadDieId"))
	return(PARAM_FAIL);

    //Determine Running mode of this microflow.. Needed for ParamCheck
	boolean serial_scan = (boolean)(OutPin.IsPin());

    if (EVt_PARAM_CHECK_ON) {

	  if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
	    EVm_error("Pattern Sequence entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
	    return(PARAM_FAIL);
	  }

	  //----- Check pattern indexes://Parameter check needs to be done after MF initialization 
      if ( EVm_invalid_pattern_index(FirstWordThrd, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(StartCyc_SecondWordThrd, TRUE,__FILE__,__LINE__))
	     return(PARAM_FAIL); 

	  //----- Check additional errors, if enabled:
	  if (serial_scan && (StartCyc_SecondWordThrd == TR_NO_INT )) {
         EVm_error("Starting cycle is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
	     return(PARAM_FAIL); 
	  }

	  //----- Check limit pairs:
	  if (!(OutPin.Valid())) {
	    EVm_error("No OutPin specified.  They are required.", __FILE__, __LINE__);
	    return(PARAM_FAIL);
	  }

    }  //end run-time param-check
    

//############## Start the actual execution...
    ev_multi_evc_ArrayId  Die_Id_data;
    ev_multi_int32  MF_result = (ev_multi_int32)PASS;
    ev_SiteIterator EVs_ActiveIter(&EVs_ACTIVE_SITES); //Allocate an iterator
    ev_SiteInfo     present_sites = EVs_ACTIVE_SITES; //Cache Currently active sites

    (void)Die_Id_data.SetNumPoints(Maxbit);

    int     word = 0;       
    int     maxword = 1;
    int     address;
	    
    //----  Loop through the 3 locations and extract the data:
    while (word < maxword && EVt_CONNECTED_TO_TESTER) {
        switch (word) {
            case 0:address=FirstWordThrd;break;
            case 1:address=StartCyc_SecondWordThrd;break;
        }
       //---- Read log memory for fails:
       if (serial_scan) {
         evc_ArrayId MyData(TRUE); 
         int32 NumBitsCollected = -1;

         //This function is scheduled to be moved into an etic.  DO NOT modify the function or the interface.    
         //Changes WILL NOT be supported.  ResponseDataReceive(int32 Site, int32 thread, int32 StartCycle, int32 NumBits, 
         //evc_Pgid Pins, evc_ArrayId Data, int32 &CyclesCollected) 

         //Parse through the Data Returned by  ResponseDataReceive()
         if (EVe_ResponseDataReceive(FirstWordThrd, StartCyc_SecondWordThrd, Maxbit, OutPin, MyData, NumBitsCollected) == FALSE) 
           return(FAIL);
     
         //Do not include ResponseDataReceive() in the site loop.  Reduces performance.
         for (ev_SiteNumber EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

           if (NumBitsCollected != Maxbit*OutPin.NumPins()*EVs_ACTIVE_SITES.NumberOfSites()) {
             EVm_error("ResponseDataReceive() didn't return the right amount of data.\n", __FILE__, __LINE__);
             return(FAIL);
           }

           int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
           ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (EVs_site) : NULL;
           if (len = 0 || data == NULL) {
              EVm_error("Error with data array.\n", __FILE__, __LINE__);
              return(FAIL);
           }
         
           for (int32 Pin = 0 ; Pin <  OutPin.NumPins();  Pin++) {
             int32 NumWordsPerPin = (Maxbit+31)>>5;
             for (int32 Word = 0 ; Word < NumWordsPerPin ; Word++) {
               for (int32 bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < Maxbit ); bit_cntr++) {
                 if ((data[(Pin*NumWordsPerPin) + Word])  &  (0x80000000>>bit_cntr)) 
                       Die_Id_data.SetIntValue(1, bit_cntr+(Word*32), EVs_site);
                 else  Die_Id_data.SetIntValue(0, bit_cntr+(Word*32), EVs_site);
               } 
             }
           }

         } //for site

         // Only runs the pattern once. Breaks the while loop.
         break;  

       } else {  //if NOT serial_scan
         evc_ArrayId MyData(TRUE); 
         int32 NumCyclesCollected = -1;

         //This function is scheduled to be moved into an etic.  DO NOT modify the function or the interface.  
         //Changes WILL NOT be supported.  ResponseDataRecieve(int32 Site, int32 thread, int32 StartCycle, int32 NumBits, 
         //evc_Pgid Pins, evc_ArrayId Data, int32 &CyclesCollected) 

         int32 startcyc = TR_NO_INT;  //if TR_NO_INT passed in for the startcyc, ResponseDataRecieve() will use
         int32 numcyc  = 1;           //the last cycle in the pattern, and numcyc will be ignored
         if (EVe_ResponseDataReceive(address, startcyc, numcyc , OutPin, MyData, NumCyclesCollected) == FALSE) 
              return(FAIL);

         //Do not include ResponseDataReceive() in the site loop.  Reduces performance.
         for (ev_SiteNumber EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

           //be careful: ResponseDataReceive() returns only one cycle of data if startcyc of TR_NO_INT was passed in.
           if (NumCyclesCollected != numcyc*OutPin.NumPins()*EVs_ACTIVE_SITES.NumberOfSites()) {
              EVm_error("ResponseDataReceive() returned the wrong amount of data.\n", __FILE__, __LINE__);
              return(FAIL);
           }
 
           //Parse through the Data Returned by  ResponseDataRecieve()
           int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
           ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (EVs_site) : NULL;
           if (len = 0 || data == NULL) {
              EVm_error("Data array came back empty.\n", __FILE__, __LINE__);
              return(FAIL);
           }
 
           for (int32 Pin = 0 ; Pin <  OutPin.NumPins();  Pin++) {
             int32 NumWordsPerPin = (numcyc+31)>>5;
             for (int32 Word = 0 ; Word < NumWordsPerPin ; Word++) {
               for (int32 bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < numcyc ); bit_cntr++) {
                 if ((data[(Pin*NumWordsPerPin) + Word])  &  (0x80000000>>bit_cntr))
                       Die_Id_data.SetIntValue(1, Pin+word*(Maxbit/maxword), EVs_site);
     	         else  Die_Id_data.SetIntValue(0, Pin+word*(Maxbit/maxword), EVs_site);
               }
             }
           }

         } // for Site

         // runs the pattern four times. While loop continues. 
         word++;

       } //else NOT serial_scan
    } // End of while.


    for (ev_SiteNumber EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

        if (EVt_CONNECTED_TO_TESTER)  {    

        //************************************************************//
        //******** Parse 64 bit array into meaningful pieces *********//
        //************************************************************//

        /*****************************************************
        *      C027 DieID Register Format:  Q64-Q0           *
        *                                                    * 
        *                            C035 DieID Spec         *
        *      Name                 Q      i   # Values      *
        *      -------------      ----- ----- ------------   *
        *      X-Coordinate        7:0     8 0-255           *
        *      Y-Coordinate       15:8     8 0-255           *
        *      Wafer Number       21:16    6 0-63            *
        *      Lot Number         45:22   24 0-16777215      *
        *      FabFE              48:46    3 0-7             *
        *      DesignRev          52:49    4 0-15            *
        *      Test Code          53:53    1 0-1             *
        *      Mem_Repaired       54:54    1 0-1             *
        *      Reserved1          55:55    1 0-1             *
        *      checksum           63:56    8 0-255           *
        *****************************************************/

         // DieID Definition per C035 DieID Definition 
         int CHECKSUMWIDTH =  8;
         int XEnd          =  7;   int XStart        =  0;
         int YEnd          =  15;  int YStart        =  8;
         int WAFEREnd      =  21;  int WAFERStart    =  16;
         int LOTEnd        =  45;  int LOTStart      =  22;
         int FABFEEnd      =  48;  int FABFEStart    =  46;
         int DESREVEnd     =  52;  int DESREVStart   =  49;
         int TSTCODEEnd    =  53;  int TSTCODEStart  =  53;
         int MEMRPEnd      =  54;  int MEMRPStart    =  54;
         int RESERVEnd     =  55;  int RESERVStart   =  55;
         int CKSUMEnd      =  63;  int CKSUMStart    =  56;
 
     
         if (DieIDUsrArray.IsValid()) {
            int temp_Die_Id_data1 = 0;
            ev_multi_evc_ArrayId  Mod_Die_Id_data;
            (void) Mod_Die_Id_data.SetNumPoints(Maxbit); 
            
            for (int i = 0; i <= (Maxbit-1); i++) {
                temp_Die_Id_data1 = (int) Die_Id_data.GetFloatValue((int)DieIDUsrArray.GetDisplayValue (i,EVs_site),EVs_site);
                Mod_Die_Id_data.SetIntValue(temp_Die_Id_data1,i,EVs_site);
            }
            Die_Id_data = Mod_Die_Id_data;
         }
         else {
            if (BitOrder == 1) { //* If BitOrder is MSB else BitOrder is default to LSB. LSB bitOrder is 0. MSB bitOrder is 1. 
               int bit = 0;
               for (int swapbit = (Maxbit-1); swapbit >= (Maxbit/2); swapbit--, bit++) { 
                   int temp_Die_Id_data = (int) Die_Id_data.GetFloatValue(swapbit,EVs_site);
                   int temp_Die_Id_data2 = (int) Die_Id_data.GetFloatValue(bit,EVs_site);
                   Die_Id_data.SetIntValue(temp_Die_Id_data, bit,EVs_site); 
                   Die_Id_data.SetIntValue(temp_Die_Id_data2, swapbit,EVs_site); 
               }
            }    
         }
         
    	
         //********************* Get DieID Register  ******************//
         DEVREG[EVs_site]   = "";
         char dieidbit[10]  = "";
         char dieidreg[70] = "";
          
         if (DEBUG) printf("\n");
         for (int i = 0; i <= (Maxbit-1); i++) {
            int bit = (int) Die_Id_data.GetFloatValue(i,EVs_site);
            if (DEBUG) printf("%d",bit);
            sprintf(dieidbit,"%d",bit);
            strcat(dieidreg,dieidbit);
            sprintf(dieidbit,"");
         }
         FlipString(dieidreg);
         DEVREG[EVs_site].sprintf("%s",dieidreg);

         //********************* Get x Coordinate *********************//
         DEVX[EVs_site] = 0;

         for (int xbit_cntr = XEnd; xbit_cntr >= XStart; xbit_cntr--) {
            DEVX[EVs_site] = DEVX[EVs_site]*2 + (int)Die_Id_data.GetFloatValue(xbit_cntr,EVs_site);
         }
		
         //********************* Get y Coordinate *********************//
         DEVY[EVs_site] = 0;

         for (int ybit_cntr = YEnd; ybit_cntr >= YStart; ybit_cntr--) {
            DEVY[EVs_site] = DEVY[EVs_site]*2 + (int)Die_Id_data.GetFloatValue(ybit_cntr,EVs_site);
         }
		
         //********************** Get Wafer Number *******************//
         DEVWAF[EVs_site] = 0;
        
         for (int wbit_cntr = WAFEREnd; wbit_cntr >= WAFERStart; wbit_cntr--) {
            DEVWAF[EVs_site] = DEVWAF[EVs_site]*2 + (int)Die_Id_data.GetFloatValue(wbit_cntr,EVs_site);
         }
		
         //********************* Get Lot Number *********************//
         DEVLOT[EVs_site] = "";
         int Die_Id_lot  = 0;

         for (int lbit_cntr = LOTEnd; lbit_cntr >= LOTStart; lbit_cntr--) {
            Die_Id_lot = Die_Id_lot*2 + (int)Die_Id_data.GetFloatValue(lbit_cntr,EVs_site);
         }
         DEVLOT[EVs_site].sprintf("%d",Die_Id_lot);
		
         //*********************** Get Fab Code ********************//
         DEVFAB[EVs_site] = "";
         int Die_Id_fab  = 0;
          
         for (int fbit_cntr = FABFEEnd; fbit_cntr >= FABFEStart; fbit_cntr--) {
            Die_Id_fab = Die_Id_fab*2 + (int)Die_Id_data.GetFloatValue(fbit_cntr,EVs_site);
         }

         // C035 Technology
            // Hard coded fab code. Panther doesn't record in dieid. tr apr5,2004
            if (Die_Id_fab == 0)         DEVFAB[EVs_site] = "D";    /* UMC FAB FS_UMCI       */
        //  if (Die_Id_fab == 0)         DEVFAB[EVs_site] = "S";    /* UMC FAB FS_UMCI       */
            else if (Die_Id_fab == 1)    DEVFAB[EVs_site] = "K";    /* 300mm UMC Fab 12A     */
            else if (Die_Id_fab == 2)    DEVFAB[EVs_site] = "G";    /* 200mm TSMC Fab 6      */
            else if (Die_Id_fab == 3)    DEVFAB[EVs_site] = "D";    /* KFABDEVFAB            */
            else if (Die_Id_fab == 4)    DEVFAB[EVs_site] = "E";    /* DMOS4_DMOS5           */
            else if (Die_Id_fab == 5)    DEVFAB[EVs_site] = "E";    /* DMOS4/DMOS5->SMICCODE2*/
            else if (Die_Id_fab == 6)    DEVFAB[EVs_site] = "4";    /* 300mm DMOS6           */
            else if (Die_Id_fab == 7)    DEVFAB[EVs_site] = "Q";    /* 200mm UMC Fab 8D      */
            else                         DEVFAB[EVs_site] = "OPEN"; /* OPEN                  */
        
         //*********************** Get Revision Code *****************//
         DEVDESREV[EVs_site] = "";
         int Die_Id_revcode  = 0;

         for (int revcode_cntr = DESREVEnd; revcode_cntr >= DESREVStart; revcode_cntr--) {
            Die_Id_revcode = Die_Id_revcode*2 + (int)Die_Id_data.GetFloatValue(revcode_cntr,EVs_site);
         }
         DEVDESREV[EVs_site].sprintf("%c",((Die_Id_revcode != 0) ? (Die_Id_revcode+64) : 'Z'));
		
         //************** Get Test Code / Memory Fail ****************//
         DEVTESTCODE[EVs_site] = "";
         int Die_Id_tstcode  = 0;
        
         for (int tbit_cntr = TSTCODEEnd; tbit_cntr >= TSTCODEStart; tbit_cntr--) {
            Die_Id_tstcode = Die_Id_tstcode*2 + (int)Die_Id_data.GetFloatValue(tbit_cntr,EVs_site);
         }
         DEVTESTCODE[EVs_site].sprintf("%d",Die_Id_tstcode);
		
         //*********************** Get Mem Repair Code ***************//
         DEVMEMREPAIR[EVs_site] = "";
         int Die_Id_rambit   = 0;

         for (int rambit_cntr = MEMRPEnd; rambit_cntr >= MEMRPStart; rambit_cntr--) {
            Die_Id_rambit = Die_Id_rambit*2 + (int)Die_Id_data.GetFloatValue(rambit_cntr,EVs_site);
         }  
         DEVMEMREPAIR[EVs_site].sprintf("%d",Die_Id_rambit);
		
         //*********************** Get Reserved Code *****************//
         DEVRESERVED[EVs_site] = "";
         int Die_Id_resvcode = 0;

         for (int rbit_cntr = RESERVEnd; rbit_cntr >= RESERVStart; rbit_cntr--) {
            Die_Id_resvcode = Die_Id_resvcode*2 + (int)Die_Id_data.GetFloatValue(rbit_cntr,EVs_site);
         }
         DEVRESERVED[EVs_site].sprintf("%d",Die_Id_resvcode);	
    
         //***********************    Get Wafer ID   *****************//
         DEVWAFID[EVs_site] = "";   
         char DEVWAFstr[5] = "";

         if (DEVWAF[EVs_site] < 10) { sprintf(DEVWAFstr, "0%d", DEVWAF[EVs_site]); } 
         else sprintf(DEVWAFstr, "%d", DEVWAF[EVs_site]);

         DEVWAFID[EVs_site].sprintf("%s%s%s%s%s", (const char*)DEVFAB[EVs_site], "-", (const char*)DEVLOT[EVs_site], "-", DEVWAFstr); 

         //********************* Calculate Chksum *********************//
         int d[64]; int chkbit[64];
         
         if (DEBUG) printf("\n");
         for (int bit = 0;bit < Maxbit;bit++) {
            d[bit] = (int)Die_Id_data.GetFloatValue(bit,EVs_site);
            if (DEBUG) printf("%d",d[bit]);
         }

         chkbit[56] = (0^d[21]^d[22]^d[23]^d[24]^d[25]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
         chkbit[57] = (0^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
         chkbit[58] = (0^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
         chkbit[59] = (0^d[ 0]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[22]^d[23]^d[24]^d[25]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[52]^d[53]^d[54]^d[55]);
         chkbit[60] = (0^d[ 0]^d[ 1]^d[ 3]^d[ 4]^d[ 5]^d[ 6]^d[ 8]^d[ 9]^d[10]^d[12]^d[13]^d[14]^d[18]^d[19]^d[20]^d[21]^d[23]^d[24]^d[25]^d[27]^d[28]^d[29]^d[33]^d[34]^d[35]^d[37]^d[38]^d[39]^d[43]^d[44]^d[45]^d[49]^d[50]^d[51]^d[55]);
         chkbit[61] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 4]^d[ 5]^d[ 6]^d[ 7]^d[ 9]^d[10]^d[11]^d[13]^d[14]^d[16]^d[17]^d[20]^d[21]^d[22]^d[24]^d[25]^d[26]^d[28]^d[29]^d[31]^d[32]^d[35]^d[36]^d[38]^d[39]^d[41]^d[42]^d[45]^d[47]^d[48]^d[51]^d[54]);
         chkbit[62] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 5]^d[ 6]^d[ 7]^d[ 8]^d[10]^d[11]^d[12]^d[14]^d[15]^d[17]^d[19]^d[21]^d[22]^d[23]^d[25]^d[26]^d[27]^d[29]^d[30]^d[32]^d[34]^d[36]^d[37]^d[39]^d[40]^d[42]^d[44]^d[46]^d[48]^d[50]^d[53]);
         chkbit[63] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[11]^d[12]^d[13]^d[15]^d[16]^d[18]^d[21]^d[22]^d[23]^d[24]^d[26]^d[27]^d[28]^d[30]^d[31]^d[33]^d[36]^d[37]^d[38]^d[40]^d[41]^d[43]^d[46]^d[47]^d[49]^d[52]);

         //*********************** Get Checksum string ***********************//
         DEVCB[EVs_site] = "";
         char csbit[8] = "";
         char checksum[8] = "";
	 int cksum_cntr = 0;

         for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
             int bitdata = (int)Die_Id_data.GetFloatValue(cksum_cntr,EVs_site);
             sprintf(csbit,"%d",bitdata);
             strcat(checksum,csbit);
             sprintf(csbit,"");
         }
         DEVCB[EVs_site].sprintf("%s",checksum);
		
         //***********************   Get DEVSUCCESS   ***********************//
         DEVSUCCESS[EVs_site] = "1";   // 0 = fail; 1 = pass. Initialize DEVSUCCESS to pass.
	     for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
             if (d[cksum_cntr] != chkbit[cksum_cntr]) { DEVSUCCESS[EVs_site] = "0";}
         }
  
         //*****************************************************************//
     
         } // EVt_CONNECTED_TO_TESTER
         else { // Simulation Mode

             DEVREG      = "00001111000011110000111100001111";
             DEVWAFID    = "E-1234567-63";
             DEVLOT      = "1234567";
             DEVWAF      = 63;
             DEVFAB      = "E";
             DEVX        = 255;
             DEVY        = 255;
             DEVDESREV   = "Z";
             DEVTESTCODE = "0";
             DEVMEMREPAIR= "1";
             DEVRESERVED = "0";
             DEVCB       = "01010101";
             DEVSUCCESS  = "0";	 
         
        }  
        set_active_sites(present_sites, __FILE__, __LINE__, "Imeas_reset");
       
        // Print to Dataviewer
        if (Datalog) {
      //    printf("\n\n");
      //    printf("Site #%d DieID:\n", EVs_site);
      //    printf("  DieID X          : %d\n", DEVX[EVs_site]);
      //    printf("  DieID Y          : %d\n", DEVY[EVs_site]);
      //    printf("  DieID Wafer      : %d\n", DEVWAF[EVs_site]);
      //    printf("  DieID Lot        : %s\n", (const char*)DEVLOT[EVs_site]);
      //    printf("  DieID FabFE      : %s\n", (const char*)DEVFAB[EVs_site]);
      //    printf("  DieID Design Rev.: %s\n", (const char*)DEVDESREV[EVs_site]);
      //    printf("  DieID Test Code  : %s\n", (const char*)DEVTESTCODE[EVs_site]);
      //    printf("  DieID MemRepair  : %s\n", (const char*)DEVMEMREPAIR[EVs_site]);
      //    printf("  DieID Reserved   : %s\n", (const char*)DEVRESERVED[EVs_site]);
      //    printf("  DieID CheckSum   : %s\n", (const char*)DEVCB[EVs_site]);
      //    printf("  DieID WaferID    : %s\n", (const char*)DEVWAFID[EVs_site]);
      //    printf("  DieID Register   : %s\n", (const char*)DEVREG[EVs_site]);
      //    printf("  DEVSUCCESS       : %s\n", (const char*)DEVSUCCESS[EVs_site]);
    
            // Added wafid print. tr apr5,2004
            printf("WAF ID : %s-%d-%d \n",(const char*)DEVWAFID[EVs_site],DEVX[EVs_site],DEVY[EVs_site]);


        }  // if Datalog

        // DieID's TWPDL statement 
        if (TWDatalog) {
            double result;  
            char buffer[BUFSIZE];
            char ExprToSendDEVX[BUFSIZE];
            char ExprToSendDEVY[BUFSIZE];
            char ExprToSendDEVWAF[BUFSIZE];
            char ExprToSendDEVLOT[BUFSIZE];
            char ExprToSendDEVFAB[BUFSIZE];
            char ExprToSendDEVDESREV[BUFSIZE];
            char ExprToSendDEVTESTCODE[BUFSIZE];
            char ExprToSendDEVMEMREPAIR[BUFSIZE];
            char ExprToSendDEVRESV[BUFSIZE];
            char ExprToSendDEVCB[BUFSIZE];
            char ExprToSendDEVWAFID[BUFSIZE];
            char ExprToSendDEVREG[BUFSIZE];
            char ExprToSendDEVSUCCESS[BUFSIZE];
            char ExprToRecieveDEVX[BUFSIZE];
            char ExprToRecieveDEVY[BUFSIZE];
            char ExprToRecieveDEVWAF[BUFSIZE];
            char ExprToRecieveDEVLOT[BUFSIZE];
            char ExprToRecieveDEVFAB[BUFSIZE];
            char ExprToRecieveDEVDESREV[BUFSIZE];
            char ExprToRecieveDEVTESTCODE[BUFSIZE];
            char ExprToRecieveDEVMEMREPAIR[BUFSIZE];
            char ExprToRecieveDEVRESV[BUFSIZE];
            char ExprToRecieveDEVCB[BUFSIZE];
            char ExprToRecieveDEVWAFID[BUFSIZE];
            char ExprToRecieveDEVREG[BUFSIZE];
            char ExprToRecieveDEVSUCCESS[BUFSIZE];

            sprintf(ExprToSendDEVX,"TWPDLDataLogVariable('DEVX',%d,TWDataType:TWMinimumData)", DEVX[EVs_site]);
            sprintf(ExprToSendDEVY,"TWPDLDataLogVariable('DEVY',%d,TWDataType:TWMinimumData)", DEVY[EVs_site]);
            sprintf(ExprToSendDEVWAF,"TWPDLDataLogVariable('DEVWAF',%d,TWDataType:TWMinimumData)", DEVWAF[EVs_site]);
            sprintf(ExprToSendDEVLOT,"TWPDLDataLogText('DEVLOT','%s',TWDataType:TWMinimumData)", (const char*)DEVLOT[EVs_site]);
            sprintf(ExprToSendDEVFAB,"TWPDLDataLogText('DEVFAB','%s',TWDataType:TWMinimumData)", (const char*)DEVFAB[EVs_site]);
            sprintf(ExprToSendDEVDESREV,"TWPDLDataLogText('DEVDESREV','%s',TWDataType:TWMinimumData)", (const char*)DEVDESREV[EVs_site]);
            sprintf(ExprToSendDEVTESTCODE,"TWPDLDataLogText('DEVTESTCODE','%s',TWDataType:TWMinimumData)", (const char*)DEVTESTCODE[EVs_site]);
            sprintf(ExprToSendDEVMEMREPAIR,"TWPDLDataLogText('DEVMEMREPAIR','%s',TWDataType:TWMinimumData)", (const char*)DEVMEMREPAIR[EVs_site]);
            sprintf(ExprToSendDEVRESV,"TWPDLDataLogText('DEVRESERVED','%s',TWDataType:TWMinimumData)", (const char*)DEVRESERVED[EVs_site]);
            sprintf(ExprToSendDEVCB,"TWPDLDataLogText('DEVCB','%s',TWDataType:TWMinimumData)", (const char*)DEVCB[EVs_site]);
            sprintf(ExprToSendDEVWAFID,"TWPDLDataLogText('DEVWAFID','%s',TWDataType:TWMinimumData)", (const char*)DEVWAFID[EVs_site]);
            sprintf(ExprToSendDEVREG,"TWPDLDataLogText('DEVREG','%s',TWDataType:TWMinimumData)", (const char*)DEVREG[EVs_site]);
            sprintf(ExprToSendDEVSUCCESS,"TWPDLDataLogText('DEVSUCCESS','%s',TWDataType:TWMinimumData)", (const char*)DEVSUCCESS[EVs_site]);
   
            if ( (InstantExpr((const char*)ExprToSendDEVX,EXPR_ANY,result,ExprToRecieveDEVX,BUFSIZE)) 
                && (InstantExpr((const char*)ExprToSendDEVY,EXPR_ANY,result,ExprToRecieveDEVY,BUFSIZE)) 
                && (InstantExpr((const char*)ExprToSendDEVWAF,EXPR_ANY,result,ExprToRecieveDEVWAF,BUFSIZE))
                && (InstantExpr((const char*)ExprToSendDEVLOT,EXPR_ANY,result,ExprToRecieveDEVLOT,BUFSIZE))
                && (InstantExpr((const char*)ExprToSendDEVFAB,EXPR_ANY,result,ExprToRecieveDEVFAB,BUFSIZE))
                && (InstantExpr((const char*)ExprToSendDEVDESREV,EXPR_ANY,result,ExprToRecieveDEVDESREV,BUFSIZE))
                && (InstantExpr((const char*)ExprToSendDEVTESTCODE,EXPR_ANY,result,ExprToRecieveDEVTESTCODE,BUFSIZE)) 
                && (InstantExpr((const char*)ExprToSendDEVMEMREPAIR,EXPR_ANY,result,ExprToRecieveDEVMEMREPAIR,BUFSIZE))
                && (InstantExpr((const char*)ExprToSendDEVRESV,EXPR_ANY,result,ExprToRecieveDEVRESV,BUFSIZE))
                && (InstantExpr((const char*)ExprToSendDEVCB,EXPR_ANY,result,ExprToRecieveDEVCB,BUFSIZE))
                && (InstantExpr((const char*)ExprToSendDEVWAFID,EXPR_ANY,result,ExprToRecieveDEVWAFID,BUFSIZE))
                && (InstantExpr((const char*)ExprToSendDEVREG,EXPR_ANY,result,ExprToRecieveDEVREG,BUFSIZE)) 
                && (InstantExpr((const char*)ExprToSendDEVSUCCESS,EXPR_ANY,result,ExprToRecieveDEVSUCCESS,BUFSIZE)) 
            )    {  }
            else {  
                printf("\n****FAIL:TWPDL send: %s",buffer);
                return (FAIL);
            }
        } // end if (TWDatalog)
       
       
        if (strcmp(DEVSUCCESS[EVs_site], "1") == 0) MF_result[EVs_site] = PASS;
        else MF_result[EVs_site] = FAIL;

    } // End of site loop
    //----- Successful completion:
    EVm_MF_conclusion();
    return(MF_result);
} // TIReadDieId::Execute


//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################
boolean TIReadDieId::ParamCheck(void) {
    
    if (DieIDUsrArray.IsValid()) {
	    if(DieIDUsrArray.GetNumPoints() > Maxbit) {
	        EVm_error("User dieID array has more than 64 cells. It needs to be exactly 64 cells.", __FILE__, __LINE__);
	        return(PARAM_FAIL);
	    }	
	    else if (DieIDUsrArray.GetNumPoints() < Maxbit) {
	        EVm_error("User dieID array has less than 64 cells. It needs to be exactly 64 cells.", __FILE__, __LINE__);
	        return(PARAM_FAIL);
	    }
    }
    return(TRUE);
    
} // TIReadDieId::ParamCheck

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################
const char* TIReadDieId::CompileDate(void) {
    return( __DATE__ " " __TIME__ );
} // TIReadDieId::CompileDate


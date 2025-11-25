/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFBuildRepair.cxx                
        VERSION NO.     : 1.11
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 05/12/10 12:06:51
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFBuildRepair.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFBuildRepair.cxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1    04/21/05     First release of TIFFBuildRepair     ***/
/***  hho   1.2    11/21/05     Update to support multi-sites        ***/
/***  hho   1.3    12/16/05     Fix the bug with the ')' locates at  ***/
/***                            the wrong place during BuildString.  ***/
/***  hho   1.4    02/17/06     Add the support for INC/DEC of efuse ***/
/***                            bit order in Chain info file.        ***/
/***  hho   1.5    02/28/06     Add the printout of Enable bit order ***/
/***                            (LSB/MSB) & bits order (INC/DEC) to  ***/
/***                            dataviewer.                          ***/
/***  dvo   1.6    05/19/06     Updates for Linux                    ***/
/***  hho   1.7    07/12/06     Add RepStartCol argument and padded  ***/
/***                            0's to the MSB of the ReturnString   ***/
/***                            when RepStartCol > 0.                ***/
/***  hho   1.8    09/12/06     Add #define for MAXBLOCKNUM,         ***/
/***                                            MAXBITSINCNTRL       ***/
/***                            Change RepBuildStr's array size from ***/
/***                            FROMBLOCKSIZE to MAXBITSINCNTRL.     ***/
/***                            Update the calculation of            ***/
/***                            possible_bits in Param_Check.        ***/
/***  hho   1.9    03/02/07     Print the reference indicators for   ***/
/***                            DataToProgram string to Dataviewer.  ***/
/***  hho   1.10   03/19/09     Add set_active_sites to resolve the  ***/
/***                            continuous looping issue on site loop***/
/***                            found on Linux testers.              ***/
/***                            Add EVt_MF_initialization &          ***/
/***                            EVm_MF_conclusion function calls.    ***/
/***                            Change input argument type for       ***/
/***                            variable site in AssignRepairElements***/
/***                            from int32 to ev_SiteNumber.         ***/
/***  hho   1.11   05/12/10     Include TIFuseFarmSupport.hxx        ***/
/***                            Remove define variables: BIGBUFSIZE, ***/
/***                            BUFSIZE, NUMBITSINROW, MAXBLOCKNUM,  ***/
/***                            MAXROWSINBLOCK, FROMBLOCKSIZE        ***/
/***                            Use these defined variables in       ***/
/***                            TIFuseFarmSupport.hxx.               ***/
/***                            Increase the size of RepBuildStr and ***/
/***                            tmp_RepBuildStr.                     ***/
/***********************************************************************/

//******************************************************************************
// * This program is developed by Siva Paramanandam, LTX software engineer
// *
// * This routine is supported by enVision R12.1.x OS and later
// *
// * Module : TIFFBuildRepair.cxx
// * Purpose: Microflow method to build FuseFarm Ram Repair string
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 
// *   
// * Revision History:
// * HongHo     04/21/05       First release of TIFFBuildRepair
// *                           The purpose of this test method is to build 
// *                           repair string bases on the repair solution came 
// *                           from the TIRedundancy.
// * HongHo     11/21/05       Update to support multi-sites
// * HongHo     12/16/05       Fix the bug with the ')' locates at
// *                           the wrong place during BuildString. 
// * HongHo     02/17/06       Add the support for INC/DEC of efuse bit order 
// *                           in Chain info file. 
// * HongHo     02/28/06       Add the printout of Enable bit order (LSB/MSB) & 
// *                           bits order (INC/DEC) to dataviewer.
// * HongHo     07/12/06       Add RepStartCol argument and padded 0's to the 
// *                           MSB of the ReturnString when RepStartCol > 0. 
// * HongHo     09/12/06       Add #define for MAXBLOCKNUM & MAXBITSINCNTRL
// *                           Change RepBuildStr's array size from
// *                              FROMBLOCKSIZE to MAXBITSINCNTRL.
// *                           Update the calculation of possible_bits in Param_Check.
// * HongHo     03/02/07       Print the reference indicators for DataToProgram string to Dataviewer.
// * HongHo     03/19/09       Add set_active_sites to resolve the continuous looping issue on
// *                           site loop found on Linux.
// *                           Add EVt_MF_initialization & EVm_MF_conclusion function calls.
// *                           Change input argument type for variable site in 
// *                           AssignRepairElements from int32 to ev_SiteNumber.
// * HongHo     05/12/10       Include TIFuseFarmSupport.hxx
// *                           Remove define variables: BIGBUFSIZE, BUFSIZE, NUMBITSINROW, 
// *                           MAXBLOCKNUM, MAXROWSINBLOCK, FROMBLOCKSIZE
// *                           Use these defined variables in TIFuseFarmSupport.hxx.
// *                           Increase the size of RepBuildStr and tmp_RepBuildStr.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIFFBuildRepair.hxx"
#include "TIFFBuildRepair.mid"
#include "TIRedundancySupport.hxx"
#include "TIFuseFarmSupport.hxx"
#include <sys/stat.h>
#include <tm_globals.hxx>

//Here's how we get our repair info. This Container is filled during redundancy 
//Executions, and read here.  We will use this info to feed the chain.          
extern evS_RedundancyContainer RedundancyInfo;

#define MAXELEMENTS 1024
#define MAXBITSINCNTRL  MAXROWSINBLOCK * NUMBITSINROW * MAXBLOCKNUM // 131072 maximum data bits per Controller
#define TOKENS                  " |'`\n\r\t,"

char FFRepErr[BIGBUFSIZE];

//declared in TIFuseFarmProg.cxx, we import them here.
//We use this to pass data to TIFuseFarmProg
extern ev_multi_str FuseFarmGoldenString;
extern ev_multi_int32 FuseFarmGoldenStartRow;

//-----------------------Local Object declarations----------------------------------------

struct FFRepairElement {

        //Represents a repair element within a chain.   
        int32 bmid;
        int32 block;
        int32 bits;
        EV_RedunSolType type;
        int32 value;
        int32 orderofenable;
        int32 orderofbits;
       
        //Constructor  - clears itself upon declaration
        FFRepairElement (): bmid(-1), value(-1), bits(0), type(EVM_ColSoln), block(-1), 
	                    orderofenable(1), orderofbits(1) { };
 
        //Copy Constructor  - needed for FFRepairElementArray
        FFRepairElement (const FFRepairElement &other) {
            bmid = other.bmid; block = other.block;
            bits = other.bits; type = other.type;
            value = other.value; orderofenable = other.orderofenable;
	    orderofbits = other.orderofbits;
        }
        
        //Also we can manually clear it ourselves
        void Zap() {
	      bmid = -1, value = -1; bits=0; type=EVM_ColSoln; block=-1; 
	      orderofenable=1 ; orderofbits=1;
	};

        //Keep config info, and just clear the assigned soln
        void ClearSoln() {
          value = -1;
        };

};


class FFRepairElementArray {
   
    /* A Dynamically sized array of FFRepairElement(s) allows a */
    /* fuse chains of any size.                                       */
    public:
            FFRepairElementArray ();
            FFRepairElementArray (const FFRepairElementArray &);
            ~FFRepairElementArray ();

            FFRepairElementArray &operator = (const FFRepairElementArray &);
            FFRepairElement &operator [] (int);  //Warning, if elem doesn't exist, will create

    private:
	    VIntArray Arr;
};


class FFRepairData {
    public:

        FFRepairData (); //Allow construction with Verbose on
        FFRepairData (const FFRepairData &); //Need Copy constructor for FFRepairDataArrray
        ~FFRepairData () ;

        int32 ReadFuseChainConfigFile(const char * FuseChainConfigFile,  int32 bitsinchain) ;
        int32 CheckForChange () const;
        int32 FindBitMapId (const char *name);
        boolean AssignRepairElements(ev_SiteNumber site) ;
        boolean BuildString( char * StringToBuild, int32 Imagealloc) ;
        FFRepairElementArray  &GetElemArray();
        const char * GetName ();
        int32 Config (const char * fname, int32 chid);
        void SetDataLog (boolean datalog = FALSE);

    private:
        int32                           NumElems;
        int32                           NumBits;
        int32			                ChID;
        int32                   	    TimeStamp;
        boolean			                DataLog;
        int32			                slicecoldim;
        int32			                slicerowdim;
        int32			                colspercolrep;
        int32			                rowsperrowrep;
        char                    	    Name[BUFSIZE];
        char                    	    FullPath[BUFSIZE];
        FFRepairElementArray            ElemArray; 

};


class FFRepairDataArray {
   
    /* A Dynamically sized array of FFRepairData(s) allows us to save test */
    /* time by loading the Chain Info files only once (unless TimeStamp Changes) */
    public:
        FFRepairDataArray ();
        ~FFRepairDataArray ();

        FFRepairData *FindInstance(const char * );  //Creates one if no matches found
        int32 GetLargestDefined();

    private:
        VIntArray Arr;
};


FFRepairDataArray FFGlobalArray; //Global to Ev_exec

//------------------------------------------------------------------------------
ev_multi_int32 TIFFBuildRepair::Execute( void ) {
  if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIFFBuildRepair")) 
    return(PARAM_FAIL);

  //If we've already loaded this config file, get the FFRepairData associated with it.
  //Otherwise creata a new one and log it with the global array, and return it (unconfigured)
  
  FFRepairData *FFRepData = FFGlobalArray.FindInstance(FuseChainConfigFile.getSafeString());
  FFRepData->SetDataLog(Datalog); //can be toggled from run to run.
  
  ev_multi_int32 MF_result = (ev_multi_int32)FAIL;
  
  ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
  ev_SiteIterator Iter (EnabledSites);
  ev_SiteNumber   site;

  for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    set_active_sites(site, __FILE__, __LINE__, "active_site");

    /* Parse the CIF file and configure ElemArray Array With Available FFRepairElement */
    /* information from the file.  An element is a line in the CIF file. The order of the line*/ 
    /* Elements in the file determine the order in the chain.                                 */ 
    if (FFRepData->ReadFuseChainConfigFile(FuseChainConfigFile.getSafeString(), NumBitsInChain[site]) == -1) {
      sprintf(FFRepErr, "TIFFBuildRepair::ERROR - Site %d: ReadFuseChainConfigFile Failed\n", site);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      MF_result[site] = PARAM_FAIL;
      continue;
    }
  
    /* Assign the proper repairs to the proper repair elements */
    if (FFRepData->AssignRepairElements(site) == FALSE) {
      //Method executed fine.  Just that this die is not-repairable, or it's nominal
      printf("TIFFBuildRepair::WARNING - Site %d: Couldn't get repair data.  Perhaps this die/site not-repairable or nominal.\n", site);
      MF_result[site] = PASS;
      continue;
    }

    char RepBuildStr[MAXBITSINCNTRL+NUMBITSINROW+1] = "";
  
    /* Build the image to write from the assigned elements above*/
    if (FFRepData->BuildString(RepBuildStr, sizeof (RepBuildStr)) == FALSE) {
      //If we couldn't build and image, then we failed.
      sprintf(FFRepErr, "TIFFBuildRepair::ERROR - Site %d: BuildString Failed.\n", site);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      MF_result[site] = FAIL;
      continue;
    }
   
    if ((RepairChainStartRow[site] != TR_NO_INT) && (RepairChainStartRow[site] > 0)) {
      FuseFarmGoldenStartRow[site] = RepairChainStartRow[site];
    }

    if ((RepStartCol[site] > 0) && (RepStartCol[site] <= NUMBITSINROW)) {
      char pad_zero[NUMBITSINROW+1] = "";
      char tmp_RepBuildStr[MAXBITSINCNTRL+NUMBITSINROW] = "";
      for (int Column = 0; Column < RepStartCol[site]; Column++) {
          strcat(pad_zero, "0"); 
      }
      strcpy(tmp_RepBuildStr, pad_zero);    
      strcat(tmp_RepBuildStr, RepBuildStr); 
      strcpy(RepBuildStr, tmp_RepBuildStr);   
    }

    FuseFarmGoldenString[site].copy(RepBuildStr);
    printf("\nTIFFBuildRepair:: Site %d - Microflow: %s   Row: %d\n", site,
            EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
    printf("               {Element N (LSB) ................... (MSB) Element 0}\n");
    printf("DataToProgram: %s \n", FuseFarmGoldenString[site].getSafeString());
    printf("StartingAtRow: %d\n\n\n",  FuseFarmGoldenStartRow[site]);
    
    //Set the method outputs... Sites should be take care of... 
    ReturnString[site].copy(FuseFarmGoldenString[site]);
    ReturnStartRow[site] = FuseFarmGoldenStartRow[site];

    MF_result[site] = PASS;

  } //Site

  set_active_sites(EnabledSites, __FILE__, __LINE__, "reset active_site");
  EVm_MF_conclusion();

  return (MF_result); 

} // TIFFBuildRepair::Execute */

//------------------------------------------------------------------------------
void TIFFBuildRepair::StartUp( void )
{ } // TIFFBuildRepair::StartUp */

//------------------------------------------------------------------------------
boolean TIFFBuildRepair::ParamCheck( void ) {

  ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
  ev_SiteIterator Iter (EnabledSites);
  ev_SiteNumber   site;

  for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

    if ((RepairChainStartRow[site] == TR_NO_INT) || (RepairChainStartRow[site] < 0) || (RepairChainStartRow[site] > MAXROWSINBLOCK))  {
      sprintf(FFRepErr,"TIFFBuildRepair::ERROR - Site %d: A RepairChainStartRow from 1 to %d\n"
                       "must be specified. \n", site, MAXROWSINBLOCK);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      return ((boolean)FALSE);
    }
    int32 possible_bits = (MAXROWSINBLOCK-RepairChainStartRow[site]) * NUMBITSINROW * MAXBLOCKNUM;
    if ((NumBitsInChain[site] == TR_NO_INT) || (NumBitsInChain[site] < 0) || (NumBitsInChain[site] > possible_bits))  {
      sprintf(FFRepErr,"TIFFBuildRepair::ERROR - Site %d: The NumBitsInChain\n"
                       "argument needs to be a number between 1 and %d (calculated from\n"
                       "RepairChainStartRow, %d bits per row, maximum of %d rows per block\n"
                       "and maximum %d blocks per controller.)\n", 
                       site, possible_bits, NUMBITSINROW, MAXROWSINBLOCK, MAXBLOCKNUM);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      return ((boolean)FALSE);
    }
    const char * filename = FuseChainConfigFile.getSafeString(); 
    if (strlen(filename) == 0) {
      sprintf(FFRepErr,"TIFFBuildRepair::ERROR - Site %d: Need a valid \n"
                       "FuseChainConfigFile argument.\n", site);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      return ((boolean)FALSE);
    }

    return(TRUE); 
     
  } // site
    
} // TIFFBuildRepair::ParamCheck */

//------------------------------------------------------------------------------
void TIFFBuildRepair::Reset( void )
{ } // TIFFBuildRepair::Reset */

//------------------------------------------------------------------------------
const char* TIFFBuildRepair::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIFFBuildRepair::CompileDate */

//-----------------------Local Objects Functions----------------------------------------

//-----------------------FFRepairElementArray----------------------------------------

//Constructor
FFRepairElementArray::
FFRepairElementArray () : Arr (0, 8)  
{ }


//Copy Constructor
FFRepairElementArray::
FFRepairElementArray (const FFRepairElementArray &other) : Arr (0, 8)
{
    int num = other.Arr.LargestDefined () + 1;
      /* get a pointer to the array of pointers... */
    FFRepairElement **ovmr = (FFRepairElement **) other.Arr.GetArray ();
    FFRepairElement **vmr = (FFRepairElement **) Arr.GetArray ();
      /* Make sure 'copy_to' Array is large enough */
    Arr.PreSize (num);
      /* Allocate new FFRepairElement(s) on the heap and copy */
      /* valid FFRepairElement(s) from other*/
    for (int ii = 0; ii < num; ii++) {
	if (vmr[ii] != NULL) {
	    delete (vmr[ii]);
	    vmr[ii] = NULL;
	}
	if (ovmr[ii] != NULL)
	    vmr[ii] = new FFRepairElement (*(ovmr[ii]));
    }
}


//Destructor
FFRepairElementArray::
~FFRepairElementArray ()
{
    int num = Arr.LargestDefined () + 1;
      /* get a pointer to the array of pointers... */
    FFRepairElement **vmr = (FFRepairElement **) Arr.GetArray ();
      /* free valid FFRepairElement(s) from heap and NULL the pointer */
    for (int ii = 0; ii < num; ii++) {
	    if (vmr[ii] != NULL) {
	        delete (vmr[ii]);
	        vmr[ii] = NULL;
	    }
    }
}


FFRepairElementArray &FFRepairElementArray::
operator = (const FFRepairElementArray &other)
{   /* Same as copy constructor, except set array of pointers to DefaultValue (NULL) first */
    Arr.Zap ();
    int num = other.Arr.LargestDefined () + 1;
    FFRepairElement **ovmr = (FFRepairElement **) other.Arr.GetArray ();
    FFRepairElement **vmr = (FFRepairElement **) Arr.GetArray ();
    Arr.PreSize (num);
    for (int ii = 0; ii < num; ii++) {
	if (vmr[ii] != NULL) {
	    delete (vmr[ii]);
	    vmr[ii] = NULL;
	}
	if (ovmr[ii] != NULL)
	    vmr[ii] = new FFRepairElement (*(ovmr[ii]));
    }
    return *this;
}


FFRepairElement &FFRepairElementArray::
operator [] (int elem)
{   /*return pointer to FFRepairElement pointed to by elem.  */
    /* Warning:  Will create rather than error if it doesn't exist.*/
    Arr.PreSize (elem);
    FFRepairElement **vmr = (FFRepairElement **) Arr.GetArray ();
    if (vmr[elem] == NULL)
	vmr[elem] = new FFRepairElement ();
    return *(vmr[elem]);
}

//-----------------------FFRepairData Functions----------------------------------------

//Constructor
FFRepairData::
FFRepairData (): NumElems(-1), NumBits(-1), ChID(-1), TimeStamp(0), 
slicecoldim(-1), slicerowdim(-1), colspercolrep(-1), rowsperrowrep(-1),
DataLog(FALSE)
{
    memset (FullPath, char (0), sizeof (FullPath)); 
    memset (Name, char (0), sizeof (Name)); 
}


//Copy Constructor
FFRepairData::
FFRepairData ( const FFRepairData &other): NumElems(other.NumElems), NumBits(other.NumBits), 
ChID(-1), TimeStamp(other.TimeStamp), slicecoldim(other.slicecoldim), slicerowdim(other.slicerowdim), 
colspercolrep(other.colspercolrep), rowsperrowrep(other.rowsperrowrep)
{
    strcpy(FullPath, other.FullPath); 
    strcpy(Name, other.Name); 
}


//Destructor
FFRepairData::
~FFRepairData () 
{ }


int32 FFRepairData::
CheckForChange () const
{
  if ((TimeStamp >= 0) && (strlen (FullPath) > 0)) {
    struct stat rec;
    if (stat (FullPath, &rec) == 0) {
        if (TimeStamp < rec.st_mtim.tv_sec)
          return TRUE;
    }
  }
  return FALSE;
}


int32 FFRepairData::
FindBitMapId (const char *name) 
{
    if ((name != NULL) && (strlen (name) > 0)) {
        EV_BitMapContainer *BMC = (EV_BitMapContainer *) TR_FindSymbol (name, EV_MEMORY_BITMAP);
        if (BMC != NULL)
            return BMC -> MemoryId ();
    }
    fprintf (stdout, "ERROR: Unable to find BitMap %s in shared memory\n", name);
    return -1;
};


int32 FFRepairData::
ReadFuseChainConfigFile(const char * FuseChainConfigFile, int32 bitsinchain) {

    char buff[sizeof (FullPath)];
    int totalbits = 0;

    //Pretend we're csh and resolve the user's file name into a full path.
    if ((strlen(FullPath) == 0) && (FuseChainConfigFile != NULL) && (strlen (FuseChainConfigFile) > 0)) {
        if ((FuseChainConfigFile[0] != '\0') && (FuseChainConfigFile[0] != '/') && (FuseChainConfigFile[0] != '~')) {
           strcpy (buff, EV_CURTP -> GetDir ());
           char *ptr = strrchr (buff, '/');
           if (ptr != NULL)
             *(ptr + 1) = '\0';
           else
             buff[0] = '\0';
           strcat (buff, FuseChainConfigFile);
        }
        else 
	   sprintf (buff, "%s", FuseChainConfigFile);
	strcpy (FullPath, buff);
    }

    //Check to see if the timestamp on the file has been changed before we load it.
    //Force a load if datalog is turned on... So user can debug proper loading of file
    if ( CheckForChange() || DataLog )  { 
        NumElems=0;
        char *tok, *chrptr;
        int32 lineno = 0;
        FILE *fuseinfo = fopen(FullPath,"r");

        printf ("\nTIFFBuildRepair: Loading FuseChainConfigFile - %s.\n", FullPath);

        fgets(buff,sizeof(buff),fuseinfo); lineno++;

        while (!feof(fuseinfo)) {
	
	     if (buff[0] != '#')  { //line in not a comment

	      //****Determine whether it's a Row or Col elemement*/
	      tok = strtok(buff,TOKENS);
	      if (tok == NULL)  {
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                                   "line %d of file %s\n", lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }
              for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
	      if (strstr (tok, "ROW")) 
	         ElemArray[NumElems].type = EVM_RowSoln;
	      else if (strstr (tok, "COL"))
                 ElemArray[NumElems].type = EVM_ColSoln;
	      else {
                 sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error near %s \n"
                                   "Couldn't determine whether this line is supposed to represent\n"
                                   "a COL or ROW element.  line %d of file %s\n", tok, lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }

	      //****Get the bmid*/
	      tok = strtok(NULL,TOKENS);
	      if (tok == NULL)  {
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
		                   "line %d of file %s\n", lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }
	      int bmid  = FindBitMapId ((const char *) tok);
	      if (bmid == -1) {
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't \n"
                                   "find the bitmap %s. line %d of file %s\n", tok, lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }
   	      ElemArray[NumElems].bmid = bmid;
          
              if (DataLog)  printf("   Processing Line #%d - Bitmap: %s -> bmid = %d\n", lineno, tok, bmid); 
	   

	      //****Get the block number*/
	      tok = strtok(NULL,TOKENS);
	      if (tok == NULL)  {
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                               "line %d of file %s\n", lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }
	      int32 block = atoi(tok);
	      if ((tok[0] < '0') || (tok[0] > '9'))  { //atio() returns zero if error... which is a valid block number.
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error invalid block number near %s. \n"
                               "line %d of file %s\n", tok, lineno, FullPath);
                 EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }
   	      ElemArray[NumElems].block = block;	

	   
	      //****Get the number of bits for this element*/
	      //****WARNING... This Number does NOT include enable bit	*/
	      tok = strtok(NULL,TOKENS);
	      if (tok == NULL)  {
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                                   "line %d of file %s\n", lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }
	      int32 bits = atoi(tok);
	      if ((tok[0] < '0') || (tok[0] > '9'))  { //atio() returns zero if error... which is a valid block number.
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error invalid number of bits near %s. \n"
                                   "line %d of file %s\n", tok, lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }
   	      ElemArray[NumElems].bits = bits ; //Don't Subtract one for the enable bit	
   	      ElemArray[NumElems].bits = bits - 1; //Subtract one for the enable bit	

	      //****Determin whether enable is LSB or MSB*/
	      tok = strtok(NULL,TOKENS);
	      if (tok == NULL)  {
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                                   "line %d of file %s\n", lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }
              for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
	      if (strstr(tok,"LSB")) 
                 ElemArray[NumElems].orderofenable = 0;
	      else if (strstr(tok,"MSB")) 
                 ElemArray[NumElems].orderofenable = 1;
	      else { 
	         sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Couldn't figure out \n"
                                   "where to put the enable bit for this element.  \n"
                                   "The entry %s should read either MSB or LSB.\n", tok, lineno, FullPath);
	         EVm_error(FFRepErr, __FILE__, __LINE__);
	         return -1;
	      }

	      //****Determin whether bits INC (1) or DEC (0).  Default to INC */
              tok = strtok(NULL,TOKENS);
	      if (tok != NULL)  {
                 for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
                 if (strstr(tok,"INC")) 
                    ElemArray[NumElems].orderofbits = 1;
                 if (strstr(tok,"DEC")) 
                    ElemArray[NumElems].orderofbits = 0;
	      } 
              else { 
	      	 ElemArray[NumElems].orderofbits = 1;
	      }	     
	      //OK done parsing the line.  Skip the rest of line, and Take care of accounting
	      //totalbits += bits +1; //Add one for enable bit
	      totalbits += bits; //Don't add one for enable bit

              NumElems++;  //If we got this far, successfully added an element.

	     } //Line is Not a comment

	     fgets(buff,sizeof(buff),fuseinfo); lineno++;

        } //While

        fclose (fuseinfo);	
        struct stat rec;
        stat (FullPath, &rec);
        TimeStamp = rec.st_mtim.tv_sec;
	
        if (totalbits != bitsinchain) {
             sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - ERROR.  The Total number of bits  \n"
                               "calculated from the fuse chain info file (%d) didn't match the number  \n"
                               "NumBitsInChain argument (%d) that was passed in.\n", totalbits, bitsinchain);
             EVm_error(FFRepErr, __FILE__, __LINE__);
             return -1;
        }

        NumBits = totalbits;
        printf ("TIFFBuildRepair: Successfully Loaded File:  NumElems = %d, NumBitsInChain = %d\n", NumElems, totalbits);
    } //CheckforChange

    if (DataLog) { 
        totalbits = 0;
        int32 elem;
        printf("Current Chain Configuration - from %s {Element N : Element 0}", Name);
        for (elem=0  ; elem< NumElems; elem++) {
             printf("\n   element %d - bmid=%d, ", elem, ElemArray[elem].bmid );
             printf("block=%d, bits=%d, ", ElemArray[elem].block, ElemArray[elem].bits);
             printf("type=%s, ", (ElemArray[elem].type == EVM_RowSoln) ? "EVM_RowSoln" : "EVM_ColSoln"); 
             totalbits += ElemArray[elem].bits+1; //Add one for enable
             printf("totalbits = %d, ", totalbits);
             printf("Order: Enable = %s, ", (ElemArray[elem].orderofenable == 0) ? "LSB" : "MSB");
             printf("Bits = %s", (ElemArray[elem].orderofbits == 1) ? "INC" : "DEC");
        }
    }

    return NumElems;
}


boolean FFRepairData::
AssignRepairElements(ev_SiteNumber site ) {

    int32 elem;
    /* Reset the solutions assigned from the previous iteration*/
    for (elem = 0; elem < NumElems; elem++) {
      ElemArray[elem].ClearSoln();
    }

    /* Get the number of Bitmaps We ran redundancy on.  */
    /* NOTE:  There is a minor issue here.  Whether we  */
    /* ran TIRedundancy microflow method zero times, or */
    /* one, we get a zero for largest defined.          */
    /* That's why we do the bit about makeig sure that  */
    /* That the solution info is valid befor continuing */
    int32 NumBid = RedundancyInfo.LargestDefined();
 
    for (int bid = 0; bid <= NumBid ; bid++) { //if NumBid=0 is unclear.  Could mean one or no bitmaps...
      evS_VMRedContArray &RDC = RedundancyInfo[bid]; //Warning, will create a RedundancyInfo if there isn't one yet
      evS_VMRedContSite &SiteRedunInfo = RDC[site -1]; 
      // Since NumBid =0 is unclear (see above) we need to check for validity 
      if ((SiteRedunInfo.GetNumSlices()) && (SiteRedunInfo.GetBMId() > -1)) { 
        //Get the BID from the solution container.  
        int32  BId = SiteRedunInfo.GetBMId();

        //Note:  These are dummy variables for the call below to GetRedunInfo.  The variables we really want 
        //       (slicecoldim, slicerowdim, colspercolrep, rowsperrowrep) are defined globally to the class.
        int32 numslices, reprowsperslice, repcolsperslice, reprowsize, repcolsize, reprowmod,
              repcolmod, rowdomains, coldomains;

        SiteRedunInfo.GetRedunInfo(numslices, slicecoldim, slicerowdim, reprowsperslice, repcolsperslice, reprowsize, 
                                   repcolsize, reprowmod, repcolmod, rowdomains, coldomains, colspercolrep, rowsperrowrep);


        EV_RepResult reslt = SiteRedunInfo.GetResult();

        /* Continue to tne next BId quickly and quietly, if this BId */
        /* If repairable get the solution and assign to the proper   */
        /* repair element. is Nominal.                               */	
        /* If it is Not Repairable set some flags and Continue on,   */
        /* so that we can repair the repairable BIds anyhow. This    */
        /* is done for more Repair success statistics (the die is    */
        /* officially not repairable).  Bug out completely           */	
        /* if there is an error in the redundancy solution.          */
        if (DataLog) printf("\nPulled info for bitmap number %d : ",BId); 
        switch (reslt) {
	         case EV_Nominal       : if (DataLog) printf ("NOMINAL\n");
	                                 continue;
	         case EV_Repairable    : if (DataLog) printf ("REPAIRABLE\n");
	                                 break;
	         case EV_NonRepairable : if (DataLog) printf ("UNREPAIRABLE\n");
	                                 continue;
	         default               : if (DataLog) printf ("ERROR\n");
	                                 sprintf(FFRepErr, "FFRepairData: Error. \n"
                                                       "Redundancy for BId %d Site %d \n"
                                                       "returned an Unknown or error state.\n",BId,site-1);
	                                 EVm_error(FFRepErr, __FILE__, __LINE__);
	                                 continue;
        }     

        EV_RedunSolType solntype; int32 solnvalue; int32 soln;

        /* For each valid solution... */ 

        int32 NumSolns = SiteRedunInfo.Largest_assigned();
        for (soln = 0 ; soln< NumSolns ; soln++) {
             SiteRedunInfo.GetSoln(soln,solntype,solnvalue);  
             if (solnvalue > -1) {
                /* ...check each valid solution to each avalilable element, to see */
                /* if there's a match and if the element hasn't been used already. */
                /* If so, remove the block info from the solution, calculate       */
                /* the group number to blow (first group number must be a one),    */
                /* and store the result with the element.  		        */
                for (elem = 0 ; elem < NumElems ; elem++) {
                 if  ((ElemArray[elem].type == solntype)  && (ElemArray[elem].value == -1)) {  //Match up solution types.
                  if ( (ElemArray[elem].bmid) == BId ) { //Make sure we have info from the right BId 
	                int32 block = (ElemArray[elem].block); //Match up the right block
                        if (solntype==EVM_RowSoln) {
                          if ((solnvalue >= slicecoldim*block) && (solnvalue < slicecoldim*(block+1))) {
	                    ElemArray[elem].value = ((solnvalue % slicecoldim) / rowsperrowrep);
	                    if (DataLog) printf ("\tAssigning ROW element %d, bmid = %d, block = %d value = %d\n",
		                                 elem, ElemArray[elem].bmid, ElemArray[elem].block, ElemArray[elem].value);
	                  }
                    } 
                    else if (solntype==EVM_ColSoln) {
	                  if ((solnvalue >= slicerowdim*block) && (solnvalue < slicerowdim*(block+1))) {
	                    ElemArray[elem].value = ((solnvalue % slicerowdim) / colspercolrep);
	                    if (DataLog) printf ("\tAssigning COL element %d, bmid = %d, block = %d value = %d\n",
		                                     elem, ElemArray[elem].bmid, ElemArray[elem].block, ElemArray[elem].value);
	                  }
                    } //else
                  } // Matching BId  
                 } //If soln type (row/col) matches and is not taken
                } //For each repair element
             } //If valid soln 
        } //For all solns
      } //If valid redundancy
    } //For all BIds
    return TRUE;
}

		    
boolean FFRepairData::
BuildString(char * Image, int32 Imagealloc ) {

    if ( NumBits > Imagealloc-1 ) //Make sure Image is big enough.  
    return FALSE;

    //Clear image 
    memset (Image, '0', Imagealloc-1); 
    Image[Imagealloc] = '\0';  //Add NullTerm

    //Build string from MSB->LSB
    int32 bitpos = 0;
    int32 elem;
    
    for (elem = NumElems-1 ; elem >= 0 ; elem--) {

      int32 value = ElemArray[elem].value;
      if (value > -1) {  //Minus one indicates no data to program,
        /* hit the enable bit if it's MSB */
        if (ElemArray[elem].orderofenable == 1) {
          Image[bitpos] = '1';
          bitpos++;
        }
        if (ElemArray[elem].orderofbits == 0) {  // orderofbits = 0 (DEC)
          int decbitpos = bitpos;
	      for (int bit = ElemArray[elem].bits-1 ; bit >=0 ; bit--) {
             /* build the image bit by bit.*/
	         if ((value >> bit) & 0x00000001)
                Image[decbitpos+bit] = '1'; 
             /* Increment absolute bitposition in image */ 
             bitpos++;
          }
	    } 
        else { // orderofbits = 1 (INC)
	      for (int bit = ElemArray[elem].bits-1 ; bit >=0 ; bit--) {
             /* build the image bit by bit.*/
             if ((value >> bit) & 0x00000001)
                 Image[bitpos] = '1'; 
             /* Increment absolute bitposition in image */ 
             bitpos++;
          }
	    }
        /* hit the enable bit if it's LSB*/
        if (ElemArray[elem].orderofenable == 0) {
            Image[bitpos] = '1';
            bitpos++;
        }
        /* Now that we've extracted the solution info, */
        /* clear the element for re-use */ 
        ElemArray[elem].ClearSoln();
      }
      else {
          /*Skip the proper number of bits in image*/
          bitpos += ElemArray[elem].bits + 1;  
      }
    } // For each element
 
    Image[bitpos] = '\0';  //Add NullTerm
    if ((bitpos) != NumBits) {

      sprintf(FFRepErr, "Something went wrong while building the image to blow.\n"  
                        "The size of the image calculated while building (%d)\n"
                        "Doesn't match the size of the chain that you specified\n"
                        "as an argument to the method (%d)\n", bitpos-1, NumBits);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      strcpy(Image, "");
      return ((boolean)FALSE);
    }
    return ((boolean)TRUE);
}


const char * FFRepairData::
GetName() { return Name;}


int32 FFRepairData::
Config(const char * fname, int32 chid) { 

    if (fname == NULL || sizeof(Name) <  sizeof(fname))
      return -1; 
    strcpy(Name,fname);

    if (chid<0)
      return -1; 
    ChID = chid;

    return 1;
}

void FFRepairData::
SetDataLog (boolean datalog) {
    DataLog = datalog;
}


FFRepairElementArray &FFRepairData::
GetElemArray () { 
    return ElemArray; 
}
   
//-------------------FFRepairDataArray----------------------------------------
//Constructor
FFRepairDataArray::
FFRepairDataArray () : Arr (0, 8)
{ }


//Destructor
FFRepairDataArray::
~FFRepairDataArray ()
{
    int num = Arr.LargestDefined () + 1;
      /* get a pointer to the array of pointers... */
    FFRepairData **vmr = (FFRepairData **) Arr.GetArray ();
      /* free valid FFRepairData(s) from heap and NULL the pointer */
    for (int ii = 0; ii < num; ii++) {
	  if (vmr[ii] != NULL) {
	    delete (vmr[ii]);
	    vmr[ii] = NULL;
	  }
    }
}


FFRepairData *FFRepairDataArray::
FindInstance (const char *FName )
{   /*return pointer to FFRepairData pointed to by FName.  */
    /*Will create one if needed                              */
    int num = Arr.LargestDefined () + 1;
    Arr.PreSize(num); 
    FFRepairData **vmr = (FFRepairData **) Arr.GetArray ();
    int32 ii;
    for (ii = 0; ii < num; ii++) {
      if (vmr[ii] != NULL) 
         if (!strcmp(vmr[ii]->GetName(),FName))
           return (vmr[ii]);
    }
    //There are no matches. create one.
    //Arr.PreSize(ii<1 ? 1:ii); //Presize to at least 1
    //vmr = (FFRepairData **) Arr.GetArray ();
    vmr[ii] = new FFRepairData ();
    tr_assert(vmr[ii] != NULL);
    vmr[ii]->Config(FName, ii);
    return (vmr[ii]);
}


int32 FFRepairDataArray::
GetLargestDefined() {return Arr.LargestDefined();}

//-------------------End Local Functions----------------------------------------

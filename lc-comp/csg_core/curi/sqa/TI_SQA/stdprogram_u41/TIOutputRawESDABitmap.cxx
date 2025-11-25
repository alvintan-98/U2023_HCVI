/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIOutputRawESDABitmap.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 03/30/12 15:10:51
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIOutputRawESDABitmap.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                       ***/
/***                                                                       ***/
/***                    File Name:  TIOutputRawESDABitmap.cxx              ***/
/***                                                                       ***/
/***                                                                       ***/
/***      Revision History:                                                ***/
/***  law   1.0     03/01/12    First release - this method sends raw data ***/
/***                            to ESDA and allows ESDA software to process***/
/***                            This method was needed to free up the      ***/
/***                            virtual memory used by bitmaps and virtual ***/
/***                            bitmaps.  BMPs caused tester crashes in    ***/
/***                            C014.P ASICs                               ***/
/***  law   1.1     03/28/12    Subtract 1 from controller number to match ***/
/***                            what VLCT does                             ***/
/*****************************************************************************/

// *********************************************************************
// * This program is developed by Lance Wilcox, TI Custom BU
// *
// * This routine is supported by enVision R15.4.X OS and later
// * Module : TIOutputRawESDABitmap.cxx
// * Purpose: Source file for TIOutputRawESDABitmap
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * L.Wilcox    03/01/12       initial version
// * L.Wilcox    03/28/12       subtract 1 from controller number
//
// IMPORT LIBRARIES ****************************************************/

#include "TIOutputRawESDABitmap.hxx"
#include "TIOutputRawESDABitmap.mid"

#include <ev_datalog.hxx>
#include <MemoryBitMap.hxx>
#include <MemoryDescriptor.hxx>
#include <VirtArray.hxx>
#include <time.h>
#include <sys/timeb.h>
#include <sys/stat.h>
#include <mtplib/mtp_endian.hxx>
#include <stdio.h>
#include "TIOutputESDABitmap.hxx"

#define DEBUG 0
#define BIGBUFSIZE 4096
#define BUFSIZE 512

#define INTSIZE 32
#define INTSHIFT 5
#define INTSTRSIZE 33
#define BIG_ENDIAN 0
#define LITTLE_ENDIAN 1
#define ESDA_PROG_CHARS 8

extern int CurrDieNum;
int BigLittleEndian = BIG_ENDIAN;
char dotZfileName[BUFSIZE] = "";

static int ReadGlobSpecInt(const char *Flag) {
    char ExprToRecieve[BUFSIZE];
    double result;

    if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       return (int)result;
    }
    else return (int)-1.0;
}


static int ReadGlobSpecChar(const char * Flag, char * OutputStr) {
   char ExprToRecieve[BUFSIZE];
   double result = 0.0;
   if (!TR_SymbolExists(Flag)) {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }   
   else if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       if( strcmp(ExprToRecieve, "???") == 0 || strcmp(ExprToRecieve, "") == 0 )
          strcpy(OutputStr, "0");
       else
          strcpy(OutputStr, ExprToRecieve);
       return (int)result;
   }
   else {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }
}

myWaferdata::~myWaferdata()
{
    if(strcmp(dotZfileName,"") != 0) {
        char buff2[BIGBUFSIZE];
        strcpy (buff2, "compress -f ");
        strcat (buff2, dotZfileName);
        system (buff2);
    }
    if( DotMoveTouchStr[0] != '\0')  system(DotMoveTouchStr);  // make sure last wafer gets .MOVE created
}

//******************************************************************************
bool fileExists(const char * filename) 
{
    if(FILE * file = fopen(filename,"r")) {
        fclose(file);
        return true;
    }
    return false;
}

int testByteOrder() 
{
    short int word = 0x0001;
    char *byte = (char *) &word;
    return (byte[0] ? LITTLE_ENDIAN : BIG_ENDIAN );
}


//------------------------------------------------------------------------------
ev_multi_boolean TIOutputRawESDABitmap::Execute( void )
{
  ev_multi_boolean stat = FALSE;
  BigLittleEndian = testByteOrder(); // test if big or little endian
  
      //inputs beyond TIOutputRawESDABitmap needed:
      // BIST Data
      // Ctrl start and NumBits
      // RGS/RDS start and NumBits
      // Addr start and NumBits
      // Data Start and NumBits
      // Algo Start and NumBits
      // bits in dataND string
      // 
      // convert BistData to array of unsigned int
      // create 4 arrays: addr, data, RGS/RDS, and algo
      // 
      // ESDA format for pbist:
      // controller (32 bit int)
      // mut (32 bit int)
      // address width (32 bit int)
      // data width (32 bit int)
      // rgs/rds width (32 bit int)
      // algo width (32 bit int)
      // count (32 bit int)
      // address array (32 bit int size of count)
      // data array (data width size of array count)
      // rgs/rds array (32 bit int)
      // algo array (32 bit int)
      //
  ev_ArrayId *data_array = ev_ArrayId::Translate (BistData);

  if (DEBUG) fprintf(stdout, "Saving ESDA Bitmap!!!\n");

  static double StartTime = ev_GetTime ();
  static double TotalTime = 0;
  double EndTime = 0;
  
  char buff[BUFSIZE];
  
  ReadGlobSpecChar("TIWaferID", buff);
  if(DEBUG) {
      strcpy(buff, "D-1234567-23");
      strcpy(Pathname, "/tmp");
  }

      //If user has asked us to use the default ESDADevice name, then get it.
      //Else, use the name that the user specifies.
      // put this first so .MOVE will always have the ESDA program name
  if (strstr(ESDADeviceName, "Default")) {
      if ( EV_CURTP->GetProgName() and strlen( EV_CURTP->GetProgName() ) == 8 )
          strcpy(WaferData.ProgName, EV_CURTP->GetProgName());
      else
          strcpy(WaferData.ProgName, "XXXXXXXX");
  }  else {
      if( strlen( ESDADeviceName ) == 8 )
          strcpy(WaferData.ProgName, ESDADeviceName);
      else
          strcpy(WaferData.ProgName, "XXXXXXXX");
  }
  
      //If (Wafer ID has changed, or is NULL, assume new wafer
  if ((WaferData.WaferID[0] == '\0') || (strcmp(buff,WaferData.WaferID) != 0)) {
      if ( dotZfileName[0] != '\0' ) {
          if( fileExists(dotZfileName) ) {
              char tmpBuff[BIGBUFSIZE];
              strcpy (tmpBuff, "compress -f ");
              strcat (tmpBuff, dotZfileName);
              system (tmpBuff);
          }
      }
      if (WaferData.NewWafer(Pathname) < 0) return (ev_multi_boolean)  FALSE;
  } 
  
  int len = (data_array != NULL) ? data_array -> GetNumPoints () : 0;
  int tmpDataLen = (dataNDLen + (INTSIZE-1)) & 0xFFFE0;
  int numWrds = tmpDataLen >> INTSHIFT;
  if( len % numWrds !=0 ) {
      if (DEBUG) fprintf (stdout, "Size of BistData (%d) needs to be an multiple of number of dataNDLen integers (%d).", len, numWrds);
      return (ev_multi_boolean) FALSE;
  }
  
  ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
  for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {         
      ev_ArrayInt *data = (data_array != NULL) ? data_array -> GetIntArray (site) : NULL;

      
          // foreach fail
          // need array for addr, data, RGS/RDS, and algo
      char **failString;
      int failStringLen = (len*INTSIZE/tmpDataLen);
      failString = new char*[failStringLen]; //number of strings the size of tmpDataLen+1
      for(int xx=0;xx<failStringLen;xx++ )
          failString[xx] = new char[tmpDataLen+1];

          //loop over array and concat 1 failure into one string
      int strIndex = -1;
      for(int wordCnt=0;wordCnt<len;wordCnt++) {
          if(wordCnt % numWrds == 0) ++strIndex;
          for(int xx=(INTSIZE-1);xx>=0;xx--) {
              int index = wordCnt * INTSIZE + ( (INTSIZE - 1) - xx );
              index -= tmpDataLen * strIndex;   
              int tmp = data[wordCnt] >> xx & 0x1;
              failString[strIndex][index] = tmp==1 ? '1':'0';
          }
      }

      if( strIndex+1 > 0 ) {
          int32 msg_size = 0;
          int fsize=0;
          char buff2[BIGBUFSIZE];

          int ctrlNum = -1;
          unsigned32 mut = 0;
          unsigned32 *addrArr = new unsigned32[data_array->GetNumPoints()];
          unsigned32 *memNum  = new unsigned32[data_array->GetNumPoints()];
          unsigned32 *algo    = new unsigned32[data_array->GetNumPoints()];
          unsigned32 numQints = ( numQbits + (INTSIZE-1) & 0xFFFE0 ) >> INTSHIFT;

          // ioData is an array or arrays
          // first index is fail count
          // second index is word - for pbist 64 data will create 2 unsigned32
          unsigned32 **ioData;
          ioData = new unsigned32*[(data_array->GetNumPoints())];
          for( int xx=0;xx<data_array->GetNumPoints();xx++ )
              ioData[xx] = new unsigned32[numQints];
          
          int failCount = 0;
          int numInts = numQbits >> INTSHIFT;
          for( failCount=0;failCount<(strIndex+1);failCount++ ) {
              if ( ctrlNum == -1 ) {  //add check if tmpCtrlNum != ctrlNum???
                  unsigned32 tmpCtrlNum = 0;
                  for(int xx=ctrlStart;xx<ctrlStart+numCtrlBits;xx++) {
                      tmpCtrlNum = tmpCtrlNum << 1;
                      if( failString[failCount][xx] == '1' )
                          tmpCtrlNum |= 1;
                  }
                  ctrlNum = tmpCtrlNum;
              }

              if( algoStart != -1 or numAlgoBits != -1 ) {
                      //  algo is an optional parameter in ESDA.
                      //  if algoStart or numAlgoBits is 0 do not collect or print
                  unsigned32 tmpAlgo = 0;
                  for(int xx=algoStart;xx<algoStart+numAlgoBits;xx++) {
                      tmpAlgo = tmpAlgo << 1;
                      int num = failString[failCount][xx] == '1'?1:0;
                      tmpAlgo |= num;
                  }
                  algo[ failCount ] = tmpAlgo;
              }
              
              unsigned32 tmpMemNum = 0;
              for(int xx=memStart;xx<memStart+numMemBits;xx++) {
                  tmpMemNum = tmpMemNum << 1;
                  int num = failString[failCount][xx] == '1'?1:0;
                  tmpMemNum |= num;
              }
              memNum[ failCount ] = tmpMemNum;

              unsigned32 tmpAddr = 0;
              for( int xx=addrStart; xx<addrStart+numAddrBits; xx++ ) {
                  tmpAddr = tmpAddr << 1;
                  int num = failString[failCount][xx] == '1'?1:0;
                  tmpAddr |= num;
              }
              addrArr[ failCount ] = tmpAddr;

                  // need array size of numQ/32
              for( int ioNum=0; ioNum<numInts; ioNum++ ) {
                  unsigned32 tmpQ = 0;
                  for( int xx=0; xx<INTSIZE; xx++ ) {
                      tmpQ = tmpQ << 1;
                      int offset = qstart + ( INTSIZE * ioNum + xx );
                      int num = failString[failCount][offset] == '1'?1:0;
                      tmpQ |= num;              
                  }
                  ioData[ failCount ][ ioNum ] = tmpQ;
              }   
          }
      
              // prepare to print data into file
          
          int TIXCoord = ReadGlobSpecInt("TIXcoordinate");
          int TIYCoord = ReadGlobSpecInt("TIYcoordinate");
          int waferquad = 3;  // With TWAC Wafer QUAD is defaulted to 3 (origin die lower left, X+ right, Y+ up).

              //if tmpCurrDieNum == CurrDieNum do nothing
              //else compress previous die
          if (CountingMethod == Unit_Mode) {
              if (EV_CURTP->GetCurSerial()) CurrDieNum = EV_CURTP->GetCurSerial(); //SivaP 12/18/02 May be a TIstdprogram Issue
          }  
          else {
              sprintf(buff,"%2.2d%2.2d", TIXCoord, TIYCoord);
              CurrDieNum = atoi(buff); 
          }

          if (DEBUG) fprintf (stdout, "Calculated CurrDieNum as: CurrDieNum = %d\n", CurrDieNum); 

          if ((RevisionNumber < 1) || (RevisionNumber == TR_NO_INT)) {   // ESDA V3 format 
              sprintf (buff, "%s/%s.%s.%s.%s.%d.X%d.Y%d.S%d.M%d.Q%d.V%d.R", WaferData.CurPathname, WaferData.ProgName, 
                       WaferData.SMSLotNum, WaferData.ScribeLot, WaferData.WaferStr, CurrDieNum, 
                       TIXCoord, TIYCoord, site, EV_CURTP->GetLoadedSites().NumberOfSites(), 
                       waferquad, WaferOrientation);   
          } else {   
              sprintf (buff, "%s/%s.%s.%s.%s.%d.X%d.Y%d.S%d.M%d.Q%d.V%d.R%d", WaferData.CurPathname, WaferData.ProgName, 
                       WaferData.SMSLotNum, WaferData.ScribeLot, WaferData.WaferStr, CurrDieNum, 
                       TIXCoord, TIYCoord, site, EV_CURTP->GetLoadedSites().NumberOfSites(), 
                       waferquad, WaferOrientation, RevisionNumber);   
          }

          if(strcmp(dotZfileName, buff) != 0) {
              if( fileExists(dotZfileName) ) {
                  strcpy (buff2, "compress -f ");
                  strcat (buff2, dotZfileName);
                  if(DEBUG) fprintf( stdout, "buff2 = %s", buff2);
                  system (buff2);
              }
              strcpy(dotZfileName, buff);
          }
          
          FILE *fp;
          if( !fileExists( dotZfileName ) ) {
              fp = fopen( dotZfileName, "wb" );
                  //dump header stuff
              if (fp != NULL) {
                      /*Create and fwrite the ESDA V3 header into the file.*/  
                  sprintf (buff2, "PROGRAM %s\nDATE %sLOT %7s\nSCRIBE %1s-%7.7s-%2s\nDIE %d\nROT %d\nSITE %d\nMAXSITE %d\nQUAD %d\nREV %d\nBIN %d\nPBX %d\nPBY %d\n",   
                           WaferData.ProgName, WaferData.GetCurrentTime(), WaferData.SMSLotNum, WaferData.Fabcode,    
                           WaferData.ScribeLot, WaferData.WaferStr, CurrDieNum, WaferOrientation, 
                           site, EV_CURTP->GetLoadedSites().NumberOfSites(), waferquad, RevisionNumber, 
                           EV_CURTP->GetLastBin(), TIXCoord, TIYCoord);
                  
                  char dummy = 3;

                  msg_size += strlen(buff2);
                  int32 tmp_msg_size = msg_size;
                  LE_SWAP_4_BYTES (tmp_msg_size);

                      /* ESDA expects first 5 bytes of the file to indicate the size of the header in bytes    */
                      /* (excluding these first 5 bytes).  Bitmap starts right after: (5 bytes + header bytes) */
                  fwrite(&dummy,1,1,fp);
                  fwrite(&tmp_msg_size, sizeof(tmp_msg_size),1,fp);   
                  fwrite(buff2, 1, strlen (buff2), fp);
              } //fp != NULL
              
          } else {
                  //open file for append
              char buff3[BIGBUFSIZE];
              strcpy(buff3, dotZfileName);
              strcat(buff3, ".Z");
              if( fileExists( buff3 ) ) {
                  strcpy (buff2, "uncompress -f ");
                  strcat (buff2, buff3);
                  system (buff2);
              }
              fp = fopen( dotZfileName, "ab" );
          }

          if (fp != NULL) {
                  //cast to unsigned 32 to print 32 bits to esda file
              unsigned32 tmpCtrlNum = (unsigned32) ctrlNum - 1;  //subtract 1 from controller to match VLCT.
              unsigned32 tmpFailCount = (unsigned32) failCount;
              unsigned32 tmpNumMemBits = (unsigned32) numMemBits;
              unsigned32 tmpNumAlgoBits = (unsigned32) numAlgoBits;
              if( algoStart != -1 or numAlgoBits != -1 )
                  tmpNumAlgoBits = 0;
              
              if ( BigLittleEndian ) {
                  tmpCtrlNum = ntohl( tmpCtrlNum );
                  mut = ntohl( mut );
                  numAddrBits = ntohl( numAddrBits );
                  numQbits = ntohl( numQbits );
                  tmpNumMemBits = ntohl( numMemBits );
                  tmpNumAlgoBits = ntohl( numAlgoBits );
                  tmpFailCount = ntohl( failCount );
              }
          
          
              fwrite( (const void*) &tmpCtrlNum, sizeof(unsigned32), 1, fp);
              fwrite( (const void*) &mut, sizeof(unsigned32), 1, fp); //MUT
              fwrite( (const void*) &numAddrBits, sizeof(unsigned32), 1, fp);
              fwrite( (const void*) &numQbits, sizeof(unsigned32), 1, fp);
              fwrite( (const void*) &tmpNumMemBits, sizeof(unsigned32), 1, fp);
              if(algoStart != -1 or numAddrBits != -1)
                  fwrite( (const void*) &tmpNumAlgoBits, sizeof(unsigned32), 1, fp);
              fwrite( (const void*) &tmpFailCount, sizeof(unsigned32), 1, fp);
          
              for( int xx=0; xx<failCount; xx++ ) {
                  unsigned32 tmp = (unsigned32) addrArr[ xx ];
                  if( BigLittleEndian ) tmp = ntohl( tmp );
                  fwrite( (const void*) &tmp, sizeof(unsigned32), 1, fp);
                  if(DEBUG) fprintf(stdout, buff2);
              }
          
              for( int xx=0; xx<failCount; xx++ ) {
                  for( int yy=0; yy<numInts; yy++ ) {
                      unsigned32 tmp = (unsigned32) ioData[ xx ][ yy ];
                      if( BigLittleEndian ) tmp = ntohl( tmp );
                      
                      fwrite( (const void*) &tmp, sizeof(unsigned32), 1, fp);
                      sprintf( buff2, "%X\t%X\n",ioData[ xx ][ yy ], tmp );
                      if(DEBUG) fprintf(stdout, buff2);
                  }
              }


              for( int xx=0; xx<failCount; xx++ ) {
                  if(DEBUG) {
                      sprintf( buff2, "%X\n%X\n",memNum[ xx ], algo[ xx ] );
                      fprintf(stdout, buff2);
                  }
                  unsigned32 tmpMem = (unsigned32) memNum[ xx ];
                  if( BigLittleEndian ) tmpMem = ntohl( tmpMem );
                  fwrite( (const void*) &tmpMem, sizeof(unsigned32), 1, fp );
              }

              if(algoStart != -1 or numAddrBits != -1) {
                  for( int xx=0; xx<failCount; xx++ ) {
                      if( algoStart != -1 or numAlgoBits != -1 ) {
                          unsigned32 tmpAlgo = (unsigned32) algo[ xx ];
                          if( BigLittleEndian ) tmpAlgo =  ntohl( tmpAlgo );
                          fwrite( (const void*) &tmpAlgo, sizeof(unsigned32), 1, fp );
                      }
                  }
              }
          } //if (fp != NULL)
          
          fclose( fp );
          
          double EndTime = ev_GetTime ();
          TotalTime += ( EndTime - StartTime );
          
          //cleanup memory
          delete [] addrArr;
          delete [] memNum;
          delete [] algo;
      
          for( int xx=0; xx<failCount; xx++ )
              delete [] ioData[xx];
          delete [] ioData;
      } // strIndex +1 > 0
      
      for( int xx=0; xx<failStringLen; xx++ )
          delete [] failString[xx];
      delete [] failString;
      
  }  // end site loop
  
  return (ev_multi_boolean)  TRUE;
} // TIOutputRawESDABitmap::Execute */

//------------------------------------------------------------------------------
void TIOutputRawESDABitmap::StartUp( void )
{
} // TIOutputRawESDABitmap::StartUp */

//------------------------------------------------------------------------------
boolean TIOutputRawESDABitmap::ParamCheck( void )
{
    if (BistData.GetNumPoints() == 0) {
        EVm_error ("Empty BistData passed to TIOutputRawESDABitmap", __FILE__, __LINE__);
        return FALSE;
    }
    
    if (strlen(ESDADeviceName) != ESDA_PROG_CHARS ) {
        EVm_error( "ESDA program name must be equal to 8 characters.", __FILE__, __LINE__);
        return FALSE;
    }
    
    if (DEBUG) printf("TIOutputESDABitmap::User Changed a parameter, resetting WaferId...\n");
    strcpy(WaferData.WaferID,"");
    return TRUE;

} // TIOutputRawESDABitmap::ParamCheck */

//------------------------------------------------------------------------------
void TIOutputRawESDABitmap::Reset( void )
{
    if (DEBUG) printf("TIOutputESDABitmap::User Hit Reset, resetting WaferId...\n");
    strcpy(WaferData.WaferID,"");

} // TIOutputRawESDABitmap::Reset */

//------------------------------------------------------------------------------
const char* TIOutputRawESDABitmap::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIOutputRawESDABitmap::CompileDate */


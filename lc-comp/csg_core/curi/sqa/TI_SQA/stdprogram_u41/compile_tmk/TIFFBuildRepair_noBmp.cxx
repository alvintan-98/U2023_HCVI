/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFBuildRepair_noBmp.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 03/30/12 15:06:03
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFBuildRepair_noBmp.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                       ***/
/***                                                                       ***/
/***                    File Name:  TIFFBuildRepair_noBMP.cxx              ***/
/***                                                                       ***/
/***                                                                       ***/
/***      Revision History:                                                ***/
/***  law   1.1     03/01/12    First release - rewrite to work with       ***/
/***                            new objects created in TIMbistDataND_noBMP.***/
/***                            Changes needed to handle large memory      ***/
/***                            devices seen in C014.P ASICs               ***/
/***  law   1.2     03/30/12    Fix unix compile error in Execute          ***/
/*****************************************************************************/

// *********************************************************************
// * This program is developed by Lance Wilcox, TI Custom BU
// *
// * This routine is supported by enVision R15.4.X OS and later
// * Module : TIFFBuildRepair_noBMP.cxx
// * Purpose: Source file for TIFFBuildRepair_noBMP
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * L.Wilcox    02/13/12       initial version
//
// IMPORT LIBRARIES ****************************************************/

#include "TIFFBuildRepair_noBmp.hxx"
#include "TIFFBuildRepair_noBmp.mid"
#include "TIFFBuildRepair.hxx"
#include "TIFuseFarmSupport.hxx"
#include "TIMbistDataND_noBMP.hxx"

//#include <sys/stat.h>
//#include <tm_globals.hxx>
#define MAXBITSINCNTRL  MAXROWSINBLOCK * NUMBITSINROW * MAXBLOCKNUM // 131072 maximum data bits per Controller
#define CIFINC 5000
#define CIFARR 2
#define TOKENS                  " |'`\n\r\t,"
#define SOLNINITIAL 99999

  // import FuseFarmGolden stuff
//extern int numBitmaps;
//extern newBitmap *bitmaps;


cif **arrayOfCif;
int numCifObjs = 0;
int numCif = 0;

extern char FFRepErr[BIGBUFSIZE];
extern int numBitmaps;
extern newBitmap **bitmaps;
extern ev_multi_str FuseFarmGoldenString;
extern ev_multi_int32 FuseFarmGoldenStartRow;

cifData::cifData() 
{
    BitmapName = new char[BIGBUFSIZE];
    RepairType = true;  // true = COL; false = ROW
    EnaPos = true;      // true = LSB; false = MSB
    bitOrder = true;    // true = INC; false = DEC
    indexRef = -1;
}

cifData::~cifData() 
{
    delete BitmapName;
}

cifData *cifData::operator= (const cifData *other) {
    strcpy( BitmapName, other->BitmapName );
    RepairType = other->RepairType;
    EnaPos     = other->EnaPos;
    bitOrder   = other->bitOrder;
    numBits    = other->numBits;
    sector     = other->sector;
    indexRef   = other->indexRef;
    return this;
}

void cifData::getRepairStr( int soln, char *returnData ) 
{
    int tmpSoln = soln;
    if( tmpSoln == SOLNINITIAL )
        tmpSoln = 0;
    
    int start = 0;
    if( (int)( ( log((double)tmpSoln)/log((double)2) ) + 0.5 ) <= tmpSoln ) {
        if( EnaPos ) { //LSB
            if( soln != SOLNINITIAL )
                returnData[ numBits ] = '1';
            else
                returnData[ numBits ] = '0';
            start = bitOrder==true ? numBits - 1 : 0;
        } else { //MSB
            if( soln != SOLNINITIAL )
                returnData[0] = '1';
            else
                returnData[0] = '0';
            start = bitOrder==true ? numBits : 1;
        }
        for(int xx=0;xx<numBits-1;xx++) {
            if( ( tmpSoln >> xx ) & 0x00000001 )
                returnData[ start ] = '1';
            else
                returnData[ start ] = '0';
            
            if( bitOrder ) { //INC
                start--;
            } else {  //DEC
                start++;
            }
        }
    }
}

cif::cif()
{
    FullPath = new char[ BIGBUFSIZE ];
    Name = new char[ BIGBUFSIZE ];
    TimeStamp = 0;
    cifArrSize = CIFINC;
    cifArr = new cifData[ cifArrSize ];
    maxCifIndex = 0;
    BitsInChain = 0;
    numSites = 0;
    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
        ++numSites;
//    solnString = new char*[ numSites ];
//    for (int site = 0; site<numSites; site++ )
//        solnString[ site ] = new char [ MAXBITSINCNTRL + 1 ];
}

cif::cif( const char* a, const int numBits )
{
    numSites = 0;
    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
        ++numSites;                                         
    FullPath = new char[ BIGBUFSIZE ];
    strcpy( FullPath, a );
    Name = new char[ BIGBUFSIZE ];
    strcpy( Name, a );
    TimeStamp = 0;
    cifArrSize = CIFINC;
    cifArr = new cifData[ cifArrSize ];
    maxCifIndex = 0;
    BitsInChain = numBits;
//    solnString = new char* [ numSites ];
//    for (int site = 0; site<numSites; site++ )
//        solnString[ site ] = new char [ BitsInChain +1 ];
            
}

cif::~cif() 
{
    delete[] cifArr;
//    for( int xx=0; xx<this->numSites; xx++ )
//        delete[] solnString[ xx ];
//    delete[] solnString;
    delete FullPath;
    delete Name;
}

cif *cif::operator= ( const cif *other ) 
{
    TimeStamp = other->TimeStamp;
    cifArrSize = other->cifArrSize;
    strcpy( FullPath, other->FullPath);
    strcpy( Name, other->Name ); 
    for(int xx=0;xx<cifArrSize;xx++)
        cifArr[xx] = other->cifArr[xx];
    maxCifIndex = other->maxCifIndex;
    BitsInChain = other->BitsInChain;
    numSites = other->numSites;
//    for( int site=0; site<numSites; site++ )
//        strcpy( solnString[ site ], other->solnString[ site ] );
    return this;
}

void cif::makeFullPath( const char* FuseChainConfigFile, char *buff ) 
{
        //char buff[sizeof (FullPath)];

    if ((FuseChainConfigFile != NULL) && (strlen (FuseChainConfigFile) > 0)) {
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
    }
    strcpy (this->FullPath, buff);
        //return buff;
}

bool cif::checkForChange( ) //const char* FuseChainConfigFile ) 
{
    char buff[1000];
    makeFullPath( this->FullPath, buff );
    struct stat rec;
    stat (buff, &rec);
    if(this->TimeStamp < rec.st_mtim.tv_sec) {
        this->TimeStamp = rec.st_mtim.tv_sec;
        strcpy(this->FullPath, buff);
        return true;
    }
    return false;
}

int32 cif::readCIFfile( const boolean Datalog ) 
{
    if ( this->checkForChange( ) || Datalog )  {
        const int32 bitsinchain = this->BitsInChain;

        maxCifIndex=0;
        char *tok, *chrptr, *tmpTok;
        int32 lineno = 0;
        FILE *fuseinfo = fopen(this->FullPath,"r");
        char buff[ BIGBUFSIZE ];
        int32 totalbits = 0;
        printf ("\nTIFFBuildRepair_noBMP: Loading FuseChainConfigFile - %s.\n", this->FullPath);

        fgets(buff,BIGBUFSIZE,fuseinfo);
        lineno++;
        
        while ( !feof( fuseinfo ) ) {
            if (buff[0] != '#' ) { //line in not a comment
                cifArr[ maxCifIndex ].setIndexRef(-1);//make sure indexRef is set to -1 in case of re-read of cif
                    //****Determine whether it's a Row or Col elemement*/
                tok = strtok(buff,TOKENS);
                if (tok == NULL)  {
                        //assume empty line skip
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                            "line %d of file %s\n", lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }
                for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
                this->cifArr[ maxCifIndex ].setRepairType( tok );
                if (not (strstr (tok, "ROW") or strstr (tok, "COL")) ) 
                {
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error near %s \n"
                            "Couldn't determine whether this line is supposed to represent\n"
                            "a COL or ROW element.  line %d of file %s\n", tok, lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }

                    //****Get the bmid*/
                tok = strtok(NULL,TOKENS);
                if (tok == NULL)  {
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                            "line %d of file %s\n", lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }
                this->cifArr[ maxCifIndex ].setBitmapName( tok );
                if ( Datalog )
                    printf("   Processing Line #%d - Bitmap: %s -> bmid = %d\n", lineno, tok, maxCifIndex );

                    //****Get the block number*/
                tok = strtok(NULL,TOKENS);
                if (tok == NULL)  {
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                            "line %d of file %s\n", lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }
                int32 block = atoi(tok);
                if ((tok[0] < '0') || (tok[0] > '9'))  { //atio() returns zero if error... which is a valid block number.
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error invalid block number near %s. \n"
                            "line %d of file %s\n", tok, lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }
                this->cifArr[ maxCifIndex ].setSector( block );

	   
                    //****Get the number of bits for this element*/
                    //****WARNING... This Number does NOT include enable bit	*/
                tok = strtok(NULL,TOKENS);
                if (tok == NULL)  {
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                            "line %d of file %s\n", lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }
                int32 bits = atoi(tok);
                if ((tok[0] < '0') || (tok[0] > '9'))  { //atio() returns zero if error... which is a valid block number.
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error invalid number of bits near %s. \n"
                            "line %d of file %s\n", tok, lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }
                this->cifArr[ maxCifIndex ].setNumBits( bits );
                
                    //****Determin whether enable is LSB or MSB*/
                tok = strtok(NULL,TOKENS);
                if (tok == NULL)  {
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Error Couldn't parse \n"
                            "line %d of file %s\n", lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }
                for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
                this->cifArr[ maxCifIndex ].setEnaPos( tok );
                
                if (not( strstr(tok,"LSB") or strstr(tok,"MSB")) ) 
                {
                    sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - Couldn't figure out \n"
                            "where to put the enable bit for this element.  \n"
                            "The entry %s should read either MSB or LSB.\n", tok, lineno, this->FullPath);
                    EVm_error(FFRepErr, __FILE__, __LINE__);
                    return -1;
                }
                
                    //****Determin whether bits INC (1) or DEC (0).  Default to INC */
                tok = strtok(NULL,TOKENS);
                if (tok != NULL)  {
                    for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
                    this->cifArr[ maxCifIndex ].setBitOrder( tok );  
                }
                
                    //OK done parsing the line.  Skip the rest of line, and Take care of accounting
                    //totalbits += bits +1; //Add one for enable bit
                totalbits += bits; //Don't add one for enable bit
                
                maxCifIndex++;  //If we got this far, successfully added an element.

                 
            } //Line is Not a comment

            fgets(buff,BIGBUFSIZE,fuseinfo);
            lineno++;

        } //While

        fclose (fuseinfo);
        if (totalbits != bitsinchain) {
             sprintf(FFRepErr, "FFRepairData::ReadFuseChainConfigFile() - ERROR.  The Total number of bits  \n"
                               "calculated from the fuse chain info file (%d) didn't match the number  \n"
                               "NumBitsInChain argument (%d) that was passed in.\n", totalbits, bitsinchain);
             EVm_error(FFRepErr, __FILE__, __LINE__);
             return -1;
        }

        BitsInChain = totalbits;
        printf ("TIFFBuildRepair_noBmp: Successfully Loaded File:  NumElems = %d, BitsInChain = %d\n", maxCifIndex, totalbits);
    }
    return maxCifIndex;
}

    


//------------------------------------------------------------------------------
ev_multi_int32 TIFFBuildRepair_noBMP::Execute( void )
{
  if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIFFBuildRepair_noBMP")) 
      return(PARAM_FAIL);

  ev_multi_int32 MF_result = (ev_multi_int32)PASS;
  
  ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
  ev_SiteIterator Iter (EnabledSites);
  ev_SiteNumber   site;

      //read CIF
  int cifIdx = -1;

  if( numCifObjs > 0 ) {
      for( int xx=0; xx<numCifObjs; xx++) {
          if( !(strcmp( arrayOfCif[ xx ]->getName(), FuseChainConfigFile.getSafeString() ) ) ) {
              cifIdx = xx;
              break;
          }
      }
  }

  if( cifIdx == -1 ) {
      cif *oneCif = new cif( FuseChainConfigFile.getSafeString(), NumBitsInChain );
      
      if( numCifObjs == numCif ) {
          if( numCifObjs==0 ) {
              numCifObjs += CIFARR;
              arrayOfCif = new cif*[ numCifObjs ];
          } else {
              int tmpInt = numCifObjs+CIFARR;
              cif **tmpCif;
              tmpCif = new cif*[ tmpInt ];
              for( int xx=0; xx<numCifObjs; xx++ )
                  tmpCif[ xx ] = arrayOfCif[ xx ];
              delete [] arrayOfCif;
              arrayOfCif = tmpCif;
              numCifObjs += CIFARR;
              delete [] tmpCif;
          }
      }
      cifIdx = numCif;
      arrayOfCif[ numCif++ ] = oneCif;
          //delete oneCif;
  }

  int readCifRes = arrayOfCif[ cifIdx ]->readCIFfile( Datalog );
  if(readCifRes>-1) {
      
      for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
          int solnStartBit = NumBitsInChain[ site ] + RepStartCol[ site ];
          int tmpSize = NumBitsInChain[ site ] + NUMBITSINROW + 1;
          char *RepBuildStr = new char[ tmpSize ]; // was char RepBuildStr[ tmpSize ]
          for( int yy=0;yy<NumBitsInChain[ site ] + RepStartCol[site];yy++)
              RepBuildStr[yy] = '0'; //init to all 0
          RepBuildStr[ NumBitsInChain[ site ] + RepStartCol[ site ] ] = '\0';
          //loop through failures found in bitmaps array (created in TIMbistDataND_noBMP)
          //look for solutions that are not 9999 (initial condition)
          //when failure is found match with cif location and add bitmaps index to cif object for faster processing
          for( int xx=0; xx<arrayOfCif[ cifIdx ]->getCifIndex(); xx++ ) {
              int bmpIdx = arrayOfCif[ cifIdx ]->getCifDataIdxRef( xx );
              int numBitsInSoln = arrayOfCif[ cifIdx ]->getCifDataNumBits( xx );
              char *tmpSolnStr = new char[ numBitsInSoln + 1 ];
              tmpSolnStr[0] = '\0';
              int bmpSoln = SOLNINITIAL;
              if( bmpIdx > -1 ) {
                      //indexRef not -1 then "bitmap" has failed before, get solution
                      //need sector, site, ROW, COL
              } else {
                      //indexRef == -1 have not matched bitmap before
                      //loop through bitmaps look for match of bitmap names
                  for( int yy=0; yy<numBitmaps; yy++) {
                      if( !( strcmp( arrayOfCif[ cifIdx ]->getCifDataBitmapName( xx ), bitmaps[ yy ]->getName() ) ) ) {
                              // strings match
                              // store index (yy) into cifData for faster lookup next time
                              // get solution from bitmap
                          arrayOfCif[ cifIdx ]->setCifDataIdxRef( xx, yy );
                          bmpIdx = yy;
                          break;
                      }
                  }
              }

              if( bmpIdx > -1 ) {
                      bmpSoln = bitmaps[ bmpIdx ]->getSolution( site-1,
                                                               (int) arrayOfCif[ cifIdx ]->getCifDataRepairType( xx ),
                                                               arrayOfCif[ cifIdx ]->getCifDataSector( xx ) );
                  arrayOfCif[ cifIdx ]->getCifDataRepairStr( xx, bmpSoln, tmpSolnStr );
                  int zz;
                  for( int yy=solnStartBit-numBitsInSoln, zz=0; zz<numBitsInSoln; yy++, zz++ )
                      RepBuildStr[ yy ] = tmpSolnStr[ zz ];
              } // okay to have bmpIdx == -1 (memory has not failed yet)
              solnStartBit -= numBitsInSoln;
          }

          ReturnString[ site ].copy( RepBuildStr );  //arrayOfCif[ cifIdx ].getSolnStr( site ) );
          ReturnStartRow[ site ] = RepairChainStartRow[ site ];
          FuseFarmGoldenString[ site ].copy( RepBuildStr );

          if( Datalog ) {
              printf( "\nTIFFBuildRepair_noBMP: Site %d - Microflow: %s   Row: %d\n", site,
                      EV_NS ( evc_RunTime::GetMicroFlowName () ), evc_RunTime::GetActiveMicroFlowRow () + 1 );
              printf( "               {Element N (LSB) ................... (MSB) Element 0}\n" );
              printf( "DataToProgram: %s \n", FuseFarmGoldenString[ site ].getSafeString() );
              printf( "StartingAtRow: %d\n\n\n",  FuseFarmGoldenStartRow[ site ] );
          }
          delete [] RepBuildStr;
      }
  } else {
      for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
          MF_result[ site ] = PARAM_FAIL;  //error reading cif
  }
  
  
   return( MF_result ); // default return.  Need to be replaced by programmer
} // TIFFBuildRepair_noBMP::Execute */

//------------------------------------------------------------------------------
void TIFFBuildRepair_noBMP::StartUp( void )
{
} // TIFFBuildRepair_noBMP::StartUp */

//------------------------------------------------------------------------------
boolean TIFFBuildRepair_noBMP::ParamCheck( void )
{
  ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
  ev_SiteIterator Iter (EnabledSites);
  ev_SiteNumber   site;

  for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

    if ((RepairChainStartRow[site] == TR_NO_INT) || (RepairChainStartRow[site] < 0) || (RepairChainStartRow[site] > MAXROWSINBLOCK))  {
      sprintf(FFRepErr,"TIFFBuildRepair_noBMP::ERROR - Site %d: A RepairChainStartRow from 1 to %d\n"
                       "must be specified. \n", site, MAXROWSINBLOCK);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      return ((boolean)FALSE);
    }
    int32 possible_bits = (MAXROWSINBLOCK-RepairChainStartRow[site]) * NUMBITSINROW * MAXBLOCKNUM;
    if ((NumBitsInChain[site] == TR_NO_INT) || (NumBitsInChain[site] < 0) || (NumBitsInChain[site] > possible_bits))  {
      sprintf(FFRepErr,"TIFFBuildRepair_noBMP::ERROR - Site %d: The NumBitsInChain\n"
                       "argument needs to be a number between 1 and %d (calculated from\n"
                       "RepairChainStartRow, %d bits per row, maximum of %d rows per block\n"
                       "and maximum %d blocks per controller.)\n", 
                       site, possible_bits, NUMBITSINROW, MAXROWSINBLOCK, MAXBLOCKNUM);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      return ((boolean)FALSE);
    }
    const char * filename = FuseChainConfigFile.getSafeString(); 
    if (strlen(filename) == 0) {
      sprintf(FFRepErr,"TIFFBuildRepair_noBMP::ERROR - Site %d: Need a valid \n"
                       "FuseChainConfigFile argument.\n", site);
      EVm_error(FFRepErr, __FILE__, __LINE__);
      return ((boolean)FALSE);
    }

    return(TRUE); 
     
  } // site
  
} // TIFFBuildRepair_noBMP::ParamCheck */

//------------------------------------------------------------------------------
void TIFFBuildRepair_noBMP::Reset( void )
{
} // TIFFBuildRepair_noBMP::Reset */

//------------------------------------------------------------------------------
const char* TIFFBuildRepair_noBMP::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIFFBuildRepair_noBMP::CompileDate */


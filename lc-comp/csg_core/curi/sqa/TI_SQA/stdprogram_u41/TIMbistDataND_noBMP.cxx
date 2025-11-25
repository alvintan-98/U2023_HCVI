/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMbistDataND_noBMP.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 03/23/12 09:12:36
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMbistDataND_noBMP.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMbistDataND_noBMP.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  law   1.0     02/13/12    First release - rewrite of DataND to ***/
/***                            remove usage of enVision bitmaps and ***/
/***                            bitmap containers.  using bitmaps    ***/
/***                            caused memory leaks and eventual pgm ***/
/***                            crashes in majority of C014.P ASICs  ***/
/***  law   1.0     03/01/12    Add row dimension to solution in     ***/
/***                            newBitmap obj                        ***/
/***  law   1.1     03/19/12    Add support for non-repairable mems  ***/
/***********************************************************************/

// *********************************************************************
// * This program is developed by Lance Wilcox, TI Custom BU
// *
// * This routine is supported by enVision R15.4.X OS and later
// * Module : TIMbistDataND_noBMP.cxx
// * Purpose: Source file for TIMbistDataND_noBMP
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * L.Wilcox    02/13/12       First version of TIMbistDataND_noBMP
// * L.Wilcox    03/01/12       Add Row dimension to solution
// * L.Wilcox    03/19/12       Add support for non-repairable memories
// IMPORT LIBRARIES ****************************************************/

#include "TIMbistDataND_noBMP.hxx"
#include "TIMbistDataND_noBMP.mid"
#include <MemoryBitMap.hxx>
#include <evc_RunTime.hxx>
#include <RunTimeData.hxx>
#include <PSeq.hxx>
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"
#include "TIRedundancySupport.hxx"
#include "TIMbistDataND.hxx"

#define MAX_ADDR_OFFSET 16
#define IN_BITS_DATA_MASK 0xffffffff
#define DEBUG 0
#define ROWCOLDIM 2

#define RIFINC 2000
#define BMPINC 5000

int numBitmaps = 0;
newBitmap **bitmaps;

rif **rifObjs;
int rifSize = 0;
int bitmapSize = 0;
int numRifs = 0;

//vector< rif* > rifObjs;
//vector< newBitmap* > bitmaps;
static boolean ev_FromExec = FALSE;

rif::rif() {
	//descName = new char[200];
            //descName[0] = '\0';
        Name = new char[200];
	colDomains = 0;
	totalSlices = 0;
	numXSlices = 0;
	numYSlices = 0;
	sliceColDim = 0;
	sliceRowDim = 0;
	repRowsPerSlice = 0;
	repColsPerSlice = 0;
	rowDomains = 0;
	colDomains = 0;
	repRowSize = 0;
	repColSize = 0;
	repRowMod = 0;
	repColMod = 0;
	numSolutions = 0;
	mux = 1;
	iosPerSlice = 1; //prevent lockup (divide by 0)
        weight = 0; // largest fail; 1 = row fail; 2 = column fail
        enableAdjChk = 0;
        TimeStamp = 0;
}

rif::rif( const char *rifName ) {
	//descName = new char[200];
        //strcpy( descName, rifName );
        Name = new char[200];
        strcpy( Name, rifName );
	colDomains = 0;
	totalSlices = 0;
	numXSlices = 0;
	numYSlices = 0;
	sliceColDim = 0;
	sliceRowDim = 0;
	repRowsPerSlice = 0;
	repColsPerSlice = 0;
	rowDomains = 0;
	colDomains = 0;
	repRowSize = 0;
	repColSize = 0;
	repRowMod = 0;
	repColMod = 0;
	numSolutions = 0;
	mux = 1;
	iosPerSlice = 1; //prevent lockup (divide by 0)
        weight = 0; // largest fail; 1 = row fail; 2 = column fail
        enableAdjChk = 0;
        TimeStamp = 0;
}

rif::~rif() {
	//delete [] descName;
        delete [] Name;
}

rif *rif::operator= (const rif *other ) {
	strcpy( Name, other->Name );
	colDomains      = other->colDomains;
	totalSlices     = other->totalSlices;
	numXSlices      = other->numXSlices;
	numYSlices      = other->numYSlices;
	sliceColDim     = other->sliceColDim;
	sliceRowDim     = other->sliceRowDim;
	repRowsPerSlice = other->repRowsPerSlice;
	repColsPerSlice = other->repColsPerSlice;
	rowDomains      = other->rowDomains;
	colDomains      = other->colDomains;
	repRowSize      = other->repRowSize;
	repColSize      = other->repColSize;
	repRowMod       = other->repRowMod;
	repColMod       = other->repColMod;
	numSolutions    = other->numSolutions;
        weight          = other->weight;
        enableAdjChk    = other->enableAdjChk;
        iosPerSlice     = other->iosPerSlice;
        mux             = other->mux;
        TimeStamp       = other->TimeStamp;
        
	return this;
}

void rif::readRIF( const char *fileName ) {
    char buff[512];
    char* tok;
    int lineNum = 0;
    struct stat rec;
    if(stat(fileName,&rec)==0) {
        setTimeStamp( rec.st_mtim.tv_sec );
        FILE *repairInfo = fopen(fileName,"r");

        fgets( buff, sizeof(buff), repairInfo );
        lineNum++;
        while( !feof( repairInfo ) ) {
            if( !( buff[0] == '#' ) ) {
                int type = 0;
                if( strstr( buff, "=" ) ) {
                    char *key, *data, *nextToken;
                    key  = strtok( buff, "=" );
                    data = strtok( NULL, "=" );
				
                    if( strstr( key, "NumSlices" ) )          { setTotalSlices( atoi( data ) ); ++type; }
                    if( strstr( key, "NumXSlices" ) )         { setNumXSlices( atoi( data ) ); ++type; }
                    if( strstr( key, "NumYSlices" ) )         { setNumYSlices( atoi( data ) ); ++type; }
                    if( strstr( key, "SliceColDim" ) )        { setSliceColDim( atoi( data ) ); ++type; }
                    if( strstr( key, "SliceRowDim" ) )        { setSliceRowDim( atoi( data ) ); ++type; }
                    if( strstr( key, "RepRowsPerSlice" ) )    { setRepRowsPerSlice( atoi( data ) ); ++type; }
                    if( strstr( key, "RepColsPerSlice" ) )    { setRepColsPerSlice( atoi( data ) ); ++type; }
                    if( strstr( key, "RowDomains" ) )         { setRowDomains( atoi( data ) ); ++type; }
                    if( strstr( key, "ColDomains" ) )         { setColDomains( atoi( data ) ); ++type; }
                    if( strstr( key, "RepRowSize" ) )         { setRepRowSize( atoi( data ) ); ++type; }
                    if( strstr( key, "RepColSize" ) )         { setRepColSize( atoi( data ) ); ++type; }
                    if( strstr( key, "RepRowMod" ) )          { setRepRowMod( atoi( data ) ); ++type; }
                    if( strstr( key, "RepColMod" ) )          { setRepColMod( atoi( data ) ); ++type; }
                    if( strstr( key, "NumArraySolns" ) )      { setNumSolns( atoi( data ) ); ++type; }
                    if( strstr( key, "IOPerSlice" ) )         { setIOPerSlice( atoi( data ) ); ++type; }
                    if( strstr( key, "Mux" ) )                { setMux( atoi( data ) ); ++type; }
                    if( strstr( key, "Weight") )              { setWeight( atoi( data ) ); type++; }
                    if( strstr( key, "EnableCheckAjacency") ) { setEnableAdjChk( atoi( data ) ); type++; }

                    if( type==0 ) { cout <<"didn't find key\n"; }
                }
            } // buff[0] == '#'
            fgets( buff, sizeof(buff), repairInfo );
        } //while
        fclose( repairInfo );
    } else {
        fprintf( stdout, "ERROR: unable to find %s\n", fileName );
    }
}


newBitmap::~newBitmap() {

    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
        for( int xx=0; xx<ROWCOLDIM; xx++ )
            delete[] solution[ site-1 ][xx];  // 0 = column solution, 1 = row solution
        delete[] solution[ site-1 ];
    }
    delete[] solution;
    delete[] repairable;
    delete Name;
        //delete rifData;
}

newBitmap::newBitmap() {
	//rifData = new rif;
        //repairable = true;
    Name = new char[200];
    int numSites = 0;
    notRepairableMem = false;

    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
        ++numSites;
    repairable = new boolean[ numSites ];
    solution = new unsigned32**[ numSites ];
    for ( int site = 0; site<numSites; site++ )
        solution[ site ] = new unsigned32*[ ROWCOLDIM ];
    
}

newBitmap::newBitmap( const char *bmpName, rif *rifData ) 
{
    Name = new char[200];
    strcpy( Name, bmpName );

    int numSites = 0;
    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
        ++numSites;
        //cout<<"numSites: "<<numSites<<endl;

    notRepairableMem = false;
    repairable = new boolean[ numSites ];
    solution = new unsigned32**[ numSites ];
    int numSectors = rifData->getTotalSlices();
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
        repairable[ site-1 ] = true;
        solution[ site-1 ] = new unsigned32*[ ROWCOLDIM ];

        for ( int yy=0; yy<ROWCOLDIM;yy++ ) {
            solution[ site-1 ][ yy ] = new unsigned32[ numSectors ];
            for ( int xx=0; xx<numSectors; xx++ )
                solution[ site-1 ][ yy ][ xx ] = 99999;
        }
    }
    totalSites = numSites;
    totalSectors = numSectors;
}

newBitmap::newBitmap( const char *bmpName )
{
        //overloaded constructor to handle non-repairable memories
    Name = new char[200];
    strcpy( Name, bmpName );

    int numSites = 0;
    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
        ++numSites;
        //cout<<"numSites: "<<numSites<<endl;
    notRepairableMem = true;
    repairable = new boolean[ numSites ];
    solution = new unsigned32**[ numSites ];
    int numSectors = 1;
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
        repairable[ site-1 ] = false;
        solution[ site-1 ] = new unsigned32*[ ROWCOLDIM ];

        for ( int yy=0; yy<ROWCOLDIM;yy++ ) {
            solution[ site-1 ][ yy ] = new unsigned32[ numSectors ];
            for ( int xx=0; xx<numSectors; xx++ )
                solution[ site-1 ][ yy ][ xx ] = 99999;
        }
    }
    totalSites = numSites;
    totalSectors = numSectors;
}


newBitmap *newBitmap::operator= (const newBitmap *other ) {
    strcpy( Name, other->Name );
    totalSites = other->totalSites;
    totalSectors = other->totalSectors;
    for(int site=0;site < totalSites;site++) {
        repairable[ site ] = other->repairable[ site ];
        solution[ site ] = new unsigned32*[ ROWCOLDIM ];
        for(int xx=0; xx < ROWCOLDIM; xx++ ) {
            solution[ site ][ xx ] = new unsigned32[ totalSectors ];
            for(int yy=0; yy < totalSectors;yy++)
                solution[ site ][ xx ][ yy ] = other->solution[ site ][ xx ][ yy ];
        }
    }
    return this;
}

void newBitmap::initSolution( int numSectors ) {
    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
        for ( int yy=0; yy<ROWCOLDIM; yy++ ) {
            for ( int xx=0; xx<numSectors; xx++ )
                solution[ site-1 ][ yy ][ xx ] = 99999;
        }
    }
}

void newBitmap::calculateSolution( int y, int x, int q, rif *rifData, int site, boolean debug ) {
        // overloaded method for COLUMN repair
        // Need to look at odd io memories....
    if( !getRepairable( site ) ) //memory already marked as un-repairable do not calculate solution
        return;
    int colSolnIdx = 0;
    int rowSolnIdx = 1; //no row repair for C014
    int sector = ( int ) q/rifData->getIOsPerSlice();
    int qToUse = q - ( sector * rifData->getIOsPerSlice() );
    int failColumn = qToUse * rifData->getMux() + y;
    int failColumnGroup = failColumn / rifData->getRepColMod();
    
    if( solution[ site ][colSolnIdx][ sector ] == 99999 )
        setSolution( site, colSolnIdx, sector, failColumnGroup );
    else {
        if( solution[ site ][colSolnIdx][ sector ] == failColumnGroup ) {
                // solution and fail group are the same
                // do nothing
        } else {
            setRepairable( site, false );
            setSolution( site, colSolnIdx, sector, 99999 );
        }       
    }
    
    if ( debug ) {
        cout<<"site: "<<site<<"\ty: "<<y;
        cout<<"\tq: "<<q<<"\tsoln: "<<failColumnGroup<<endl;
    }
        
    return;
}

void newBitmap::zap( ) {
    if( !notRepairableMem ) // don't change obj if non-repairable mem is encountered
        for (int site = 0; site < totalSites; site++ )
        {
            setRepairable( site, true );
            for( int yy=0; yy<ROWCOLDIM; yy++ )
                for( int xx=0; xx<totalSectors; xx++ )
                    solution[site][yy][xx] = 99999;
        }
}

my_ev_MBistUnpack::
my_ev_MBistUnpack () : Cmds ()
{
    Zap ();
    memset (Format, char (0), sizeof (Format));
}

void my_ev_MBistUnpack::
Zap ()
{
    Cmds.Zap ();
    MemCmds.Zap ();
    NBits = 0;
    NMod32Bits = 0;
    NWords = 0;
    NCmds = 0;
    NMemCmds = 0;
    NumQ = 0;
    NumData = 0;
    Mask = 0xFFFFFFFF;
    IsValid = FALSE;
}

my_ev_MBistCache::
my_ev_MBistCache () : List ()
{ }

my_ev_MBistCache::
~my_ev_MBistCache ()
{
    int num = List.LargestDefined () + 1;
    for (int ii = 0; ii < num; ii++) {
	  int len = List[ii].GetSize ();
	  ev_MBistUnpack **arr = (ev_MBistUnpack **) List[ii].GetArray ();
	  for (int zz = 0; zz < len; zz++) {
	    if (arr[zz] != NULL) {
		  delete arr[zz];
		  arr[zz] = NULL;
	    }
	  }
    }
}

my_ev_MBistUnpack *my_ev_MBistCache::
Find (int memid, const char *str) const
{
    if ((memid >= 0) && (str != NULL) && (memid < List.GetSize ())) {
	  my_ev_MBistUnpack **arr = (my_ev_MBistUnpack **) List[memid].GetArray ();
	  if (arr != NULL) {
	    int len = List[memid].GetSize ();
	    for (int ii = 0; ii < len; ii++)
		if ((arr[ii] != NULL) && (arr[ii] -> Match (str)))
		  return arr[ii];
	  }
    }
    return NULL;
}

my_ev_MBistUnpack *my_ev_MBistCache::
Alloc (int memid, const char *str, int data_mask, int do_print)
{
    if ((memid >= 0) && (str != NULL) && (strlen (str) > 0)) {
	  my_ev_MBistUnpack **arr = (my_ev_MBistUnpack **) List[memid].GetArray ();
	  if (arr != NULL) {
	    int len = List[memid].GetSize ();
	    for (int ii = 0; ii < len; ii++)
		if ((arr[ii] != NULL) && (arr[ii] -> Match (str)))
		  return arr[ii];
	  }
	  int loc = List[memid].FindEmpty ();
	  (void) List[memid][loc];
	  arr = (my_ev_MBistUnpack **) List[memid].GetArray ();
	  arr[loc] = new my_ev_MBistUnpack ();

	  arr[loc] -> SetFormat (str, data_mask, do_print);
	  return arr[loc];
    }
    return NULL;
}

static my_ev_MBistCache *MBCache = NULL;				/* Global cache variable */

static my_ev_MBistCache &GetCache () {
    if (MBCache == NULL)
	MBCache = new my_ev_MBistCache ();
    return *MBCache;
}

boolean my_ev_MBistUnpack::
Match (const char *str) const
{
    if ((str != NULL) && (strcmp (str, Format) == 0))
	return TRUE;
    return FALSE;
}

#define FTokens  " |'`\n\r\t/:,"
#define FMaxRegs	(1 + 1 + 1 + 16)
#define MSLOT		-1
#define XSLOT		0
#define YSLOT		1
#define DSLOT		2
#define QSLOT		3
static struct {
    char Upper;
    char Lower;
    int BitOffset;
    int BitSize;
    int WordNum;
    int NumWords;
} ev_BitInfo[] = {
    {	'X',	'x',	XSLOT*16,	16,	  XSLOT,	1	},
    {	'Y',	'y',	YSLOT*16,	16,	  YSLOT,	1	},
    {	'D',	'd',	DSLOT*16,	8,	  DSLOT,	1	},
    {	'Q',	'q',	QSLOT*16,   1024, QSLOT,    1	},
    {	'N',	'n',	QSLOT*16-1,	1,	  -1,	    16	},
    {	'M',	'm',	MSLOT*16,	32,	  MSLOT,	1	}
};

struct ev_CmdInfo {
   int16 InWNum;	/* Input Word Number */
   int16 InShift;	/* Right shift  */
   int16 OutShift;	/* Left shift  */
   unsigned32 Mask;	/* ANDing mask */
   int16 OutWNum;	/* Output Word Number */
};

#define EV_CMD_INFO_SIZE	(sizeof (ev_CmdInfo) / sizeof (int))


int my_ev_MBistUnpack::
Process ( int site, int *Arr, int Len, int MemNum, int maxfails, 
          tr_float_t timeout, int xoffset, int yoffset, boolean Print, int &earlyT,
          int MemAddrStart, int MemAddrEnd, int rifIndex, int BMId ) const  {
    int zz;
    
    if ((Arr != NULL) && (Len != 0) && (maxfails !=0) && (NWords > 0)) {
	  int ret = 0;
	  earlyT = 0;
	  double start = ev_GetTime();

	  unsigned32 *SArr = (unsigned32 *)Arr;
  	  int SLen = ((Len / NWords) * NWords); //Guarantee 'SArr[ii+zz]' below will always be valid
	  int ii = 0;
	  int ZeroData = 0;
	  ev_CmdInfo *cmds = (ev_CmdInfo *) Cmds.GetArray ();
	  ev_CmdInfo *mem_cmds = (ev_CmdInfo *) MemCmds.GetArray ();
	  for (; ii < SLen && !earlyT && maxfails > 0;) {
	    boolean GoodData = FALSE;
	    for (zz = 0; zz < NWords; zz++) {
		  if (SArr[ii + zz] != 0)  {
		    GoodData = TRUE;
		    break;
		  }
	    }
	    if (GoodData == FALSE) { 
	       ZeroData++;
	    }
	    if (GoodData && (NMemCmds > 0)) {		/* Unpack memory ids and test them against mem num */
		  unsigned32 *In = &SArr[ii];
		  unsigned32 MemData = 0;
		  for (zz = 0; zz < NMemCmds; zz++)
		    MemData |= (((In[mem_cmds[zz].InWNum] >> mem_cmds[zz].InShift) << mem_cmds[zz].OutShift) & mem_cmds[zz].Mask);
		  if (MemData != MemNum)
		    GoodData = FALSE;
	    }
	    if (DEBUG) {
          cout<<"GoodData: "<<GoodData<<" MemAddrStart "<<MemAddrStart<<" MemAddrEnd "<<MemAddrEnd<<endl;
        }

        unsigned32 numYShift = 0;
        
        if (GoodData && MemAddrStart >= 0 and MemAddrEnd > MemAddrStart ) {
                    unsigned32 *In = &SArr[ii];
                    unsigned32 Regs1[FMaxRegs] = {0};
                    unsigned32 addr = 0;
                    unsigned32 addrX = 0;
                    unsigned32 addrY = 0;
                    unsigned32 tmpMask;
                    unsigned32 tmp1=0;
                    unsigned32 tmp2=0;
                    unsigned32 tmp3=0;
                    unsigned32 tmp4=0;
                    
                    for (zz = 0; zz < NCmds; zz++) {
                        tmp1 = In[cmds[zz].InWNum] >> cmds[zz].InShift;
                        tmp2 = tmp1 << cmds[zz].OutShift;
                        tmp3 = tmp2 & cmds[zz].Mask;
                            //tmp4 |= tmp3;
                        Regs1[cmds[zz].OutWNum] |= tmp3;
                        
                        if(cmds[zz].OutWNum == YSLOT) {
                            tmpMask = cmds[zz].Mask;
                            for(int jj=0;jj<16;jj++) {
                                if(tmpMask>0) {
                                    if(tmpMask % 2 == 1) {
                                        numYShift++;
                                    }
                                    tmpMask = tmpMask>>1;
                                } else {
                                    jj = 16;
                                }
                            }
                        }
                    }
                    addrX = Regs1[XSLOT];
                    addrY = Regs1[YSLOT];
                    addr = ( addrX << numYShift) | addrY;
                    
                    if( addr < MemAddrStart or addr > MemAddrEnd )
                        GoodData = FALSE;
        }

        if ( GoodData and !bitmaps[BMId]->getNotRepMem() ) {
		  unsigned32 *In = &SArr[ii];
		  unsigned32 Regs[FMaxRegs];
		  memset (Regs, char (0), (QSLOT + NumQ) * sizeof (unsigned32));
		  for (zz = 0; zz < NCmds; zz++) {
		    Regs[cmds[zz].OutWNum] |= (((In[cmds[zz].InWNum] >> cmds[zz].InShift) << cmds[zz].OutShift) &
						cmds[zz].Mask);
		  }
          
		  if (MemAddrStart >= 0 and MemAddrStart < MemAddrEnd) {
                      // need to subtract MemAddrStart from X and Y
                      int yMask = (1 << numYShift)-1;
                      int xMask = ( MemAddrStart >> numYShift );
                      Regs[YSLOT] &= yMask;
                      Regs[XSLOT] ^= xMask;
		  }
          
		  if (NumQ > 0) {
		    for (zz = 0; zz < NumQ && !earlyT; zz++) {
		      if (Regs[QSLOT + zz] != 0) {
		        for (int bit = 0; bit < 32 && !earlyT; bit++) {
		          if (Regs[QSLOT + zz] & (1 << bit)) {
		            int db = (zz << 5) | (bit & 0x1F);
                                //add fail data here
                                //1: find failing instance
                                //2: find sector
                                //3: check if sector has solution
                                //4: calculate solution if empty; if not empty mark as non-repairable
                                //
                            
                            bitmaps[BMId]->calculateSolution(Regs[YSLOT]+yoffset, Regs[XSLOT]+xoffset, (int)db, rifObjs[rifIndex],(int)site-1, false);
                           
                                //if (BM.AddFail (site - 1, db, Regs[XSLOT] + xoffset, Regs[YSLOT] + yoffset))
                            ret++;
                                    // do i need to term by fails???
                                    //if (BM.NumberOfFails(site - 1) >= maxfails)
                                    //earlyT = EVMD_TerminateByFails;
		            if (Print)
		              fprintf (stdout, "MicroFlow:%s, Row %d - Adding fail to %s: site %2d : X%-4d, Y%-4d, D%d\n",
                               EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1,
                               bitmaps[BMId]->getName(), site, Regs[XSLOT] + xoffset, Regs[YSLOT] + yoffset, db);
		          }
		        }
		      }
		    }
		  }
		  else {
                      bitmaps[BMId]->calculateSolution(Regs[YSLOT]+yoffset, Regs[XSLOT]+xoffset, (int)Regs[DSLOT], rifObjs[rifIndex], (int)site-1, false);
                          //if (BM.AddFail (site - 1, Regs[DSLOT], Regs[XSLOT] + xoffset, Regs[YSLOT] + yoffset)) 
		      ret++;

		    if (Print)
		      fprintf (stdout, "MicroFlow:%s, Row %d - Adding fail to %s: site %2d : X%-4d, Y%-4d, D%d\n",     
			           EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1,
			           bitmaps[BMId]->getName(), site, Regs[XSLOT] + xoffset, Regs[YSLOT] + yoffset, Regs[DSLOT]);
		  }
        } else if( GoodData and bitmaps[BMId]->getNotRepMem() )
            ret++;  // keep track of number of failures in non repairable memory
            
        ii += NWords;
        if ( (timeout != TR_NO_FLOAT) && (timeout > 0.0) &&  ((ev_GetTime() - start) >= timeout) ) 
            earlyT = EVMD_TerminateByTimeout;
               
      } //BM.ProcessFails ();

      if (ZeroData > 0) printf("WARNING!!! Data Array contains %d Zero failed words from the SLOG.\n", ZeroData);
      
      return ret;
    }
    return -1;
}

void my_ev_MBistUnpack::
SetFormat (const char *str, int data_mask, int do_print)
{
        //do_print = 1;
    
    int ii;
    if (str != NULL) {
	  Zap ();
	  strcpy (Format, str);
          int NA_index = 0;
          for (ii = 0; ii < EV_DIM (ev_BitInfo); ii++)
            if (ev_BitInfo[ii].Upper == 'N')
              NA_index = ii;
							/* Parse the string */
	  int BitNums[1024];
	  int OutWords[1024];
	  int BitCounts[EV_DIM (ev_BitInfo)] = { 0, 0, 0, 0, 0, 0 };
	  int BitHighest[EV_DIM (ev_BitInfo)] = { 0, 0, 0, 0, 0, 0 };
	  int NMems = 0;
	  Mask = data_mask;
	  char buff[sizeof (Format)];
	  strcpy (buff, str);
	  char *tok = strtok (buff, FTokens); //Split the FormatString into n Elements

	  while (tok != NULL) {  //for all the elements
	    boolean Found = FALSE;
	    for (ii = 0; ii < EV_DIM (ev_BitInfo); ii++) {  //for each supported element type, X, Y, Q etc.
		  if ((tok[0] == ev_BitInfo[ii].Upper) || (tok[0] == ev_BitInfo[ii].Lower)) { //If element is of a type supported.
		    if (ev_BitInfo[ii].BitSize > 1) { //If element is not NA. 
		      int bnum = atoi (&tok[1]); //get bitnumber of element
		      if ((bnum >= 0) && (bnum < ev_BitInfo[ii].BitSize)) { //each bus can only be so wide. 
			    OutWords[NBits] = ev_BitInfo[ii].WordNum + (bnum >> 5); //store the WordNum for this element. Remember, only Q has bnum > 32
			    BitNums[NBits++] = bnum & 0xFF; //store the BitNum for this element. NBits counts valid elments. Q goes up to 0xFF
			    BitCounts[ii]++;  //tracks number of valid elemets of each type
			    if (ev_BitInfo[ii].WordNum < 0)
			       NMems++;      //tracks number of valid MemNum elements
			    else if (bnum > BitHighest[ii])
			       BitHighest[ii] = bnum; //tracks the highest valued element for each element type
			    Found = TRUE;
			  }
			  else {
			    fprintf (stdout, "%30s - Row %3d : Invalid token in DataFilterFormat: %s should be between %c%d and %c%d.\n",
			             EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, 
			             EV_NS(tok), tok[0], 0, tok[0], ev_BitInfo[ii].BitSize - 1);
			    OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
			    BitNums[NBits++] = 0; //BitNum = 0 for NA type.
			    BitCounts[NA_index]++;      //Log another NA type element
			    Found = TRUE;
			  }
		    }
		    else { //if element is NA
			  OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
			  BitNums[NBits++] = 0; //BitNum = 0 for NA type.
			  BitCounts[ii]++;      //Log another NA type element
			  Found = TRUE;
		    }
		  }
	    }
	    if (Found == FALSE) {	/* non recognized bit, put out warning and make it a NA */
		  fprintf (stdout, "%30s - Row %3d : Invalid token in DataFilterFormat: %s.\n",
		           EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, EV_NS(tok));
		  OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
		  BitNums[NBits++] = 0; //BitNum = 0 for NA type.
		  BitCounts[NA_index]++;      //Log another NA type element
	    }
	    tok = strtok (NULL, FTokens); //Get the next element
	  } //process all elements in Format String

	  int InBitsPer = 0;
	  int RealBits[32];
	  for (ii = 31; ii >= 0; ii--)
	    if (Mask & (1 << ii))   //InBitsPer = number of valid bits per word of data
		  RealBits[InBitsPer++] = ii;

	  if ((NBits > 0) && (InBitsPer > 0)) { //Configure the ev_MBistUnpack object 
	    int InNBits = ((32 - InBitsPer) * ((NBits + InBitsPer - 1) / InBitsPer)) + NBits; //Number of total bits per frame 
	    NMod32Bits = (InNBits + 31) & 0xFFFe0; //round up to even number of bits (IE divisible by 32)
	    NWords = NMod32Bits >> 5; //Number of words
	    NumQ = (BitHighest[QSLOT] >> 5) + 1; //Number of Q words
	    NumData = (BitCounts[QSLOT] > 0) ? BitCounts[QSLOT] : (1 << BitCounts[DSLOT]);
							/* Work through the bits and build the functions */
	    Cmds.PreSize (NMod32Bits * EV_CMD_INFO_SIZE);
	    ev_CmdInfo *cmds = (ev_CmdInfo *) Cmds.GetArray ();
	    MemCmds.PreSize (NMems * EV_CMD_INFO_SIZE);
	    ev_CmdInfo *mem_cmds = (ev_CmdInfo *) MemCmds.GetArray ();
	    for (ii = 0; ii < NBits; ii++) {
		  if (OutWords[ii] >= 0) {			/* NAs will be -2, MemNums will be -1 */
		    int real_bit = RealBits[ii % InBitsPer];
		    cmds[NCmds].InWNum = (ii / InBitsPer);
		    cmds[NCmds].InShift = real_bit & 0x1F;
		    cmds[NCmds].Mask = 1 << (BitNums[ii] & 0x1F);
		    cmds[NCmds].OutWNum = OutWords[ii];
		    cmds[NCmds].OutShift = BitNums[ii] & 0x1F;
		    boolean NoComp = TRUE;
		    int PN = NCmds;
		    if (NCmds > 0) {
			  int to = NCmds - 1; //Try to compress the newly added cmd to the previous one.
			  int from = NCmds;
			  if ((cmds[to].InWNum == cmds[from].InWNum) &&
			     (cmds[to].OutWNum == cmds[from].OutWNum) &&
			     ((cmds[to].InShift - cmds[from].InShift) == 1) &&
			     ((cmds[to].OutShift - cmds[from].OutShift) == 1)) {
			        cmds[to].InShift--;
			        cmds[to].OutShift--;
			        cmds[to].Mask |= cmds[from].Mask;
			        NoComp = FALSE;
			        PN = to;
			  }
		    }
		    if (NoComp) 
		    	NCmds++; //If we couldn't compress it, move onto next command
		    if (do_print)
  			  fprintf (stdout, "%3d : InWord %2d, Mask 0x%04X, OutWord %2d, InShift %2d, OutShift %d\n", 
				       PN, cmds[PN].InWNum, cmds[PN].Mask, cmds[PN].OutWNum, 
				       cmds[PN].InShift, cmds[PN].OutShift);
		  }
		  else if (OutWords[ii] == MSLOT) { 
		    int real_bit = RealBits[ii % InBitsPer];
		    mem_cmds[NMemCmds].InWNum = (ii / InBitsPer); 
		    mem_cmds[NMemCmds].InShift = real_bit & 0x1F;
		    mem_cmds[NMemCmds].Mask = 1 << BitNums[ii];
		    mem_cmds[NMemCmds].OutWNum = OutWords[ii];
		    mem_cmds[NMemCmds].OutShift = BitNums[ii];
		    if (do_print)
  			  fprintf (stdout, "%3d : InWord %2d, Mask 0x%04X, Memory Num, InShift %2d, OutShift %d\n", 
				       NMemCmds, mem_cmds[NMemCmds].InWNum, mem_cmds[NMemCmds].Mask,
				       mem_cmds[NMemCmds].InShift, mem_cmds[NMemCmds].OutShift);
		    NMemCmds++;
		  }
	    }
	    if (NCmds > 0)
	    	IsValid = TRUE;
  	  }
    
	  if (IsValid == char (FALSE)) {
        fprintf (stdout, "%30s - Row %3d : Invalid Format. Unable to execute\n",
                 EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	    fprintf (stdout, "        %s\n", EV_NS (str));
	  }
    }
}

/******************************************************************************/

//------------------------------------------------------------------------------
ev_multi_int32 TIMbistDataND_noBMP::Execute( void )
{
    int earlyT; 
    ev_FromExec = TRUE;
    if (ParamCheck () == FALSE)
      return PARAM_FAIL;

    ev_multi_int32 status = (tm_rslt) PASS;
    boolean ExtDlog = EV_CURTP->GetExtendedDlog();
    int NumFails = 0;
    int BMId = -1;
    if( bitmapSize==0 ) numBitmaps = 0; // init of global var
        //look for repair info file data
    int rifIndex = -1;
    if( RepairInfoFile.length() > 0 ) {
        if( rifSize > 0 ) {
            for( int xx=0; xx<numRifs; xx++) {
                if( strcmp( RepairInfoFile.getSafeString(), rifObjs[xx]->getrifName() ) == 0 ) {
                    rifIndex = xx;
                    continue;
                }
            }
        }
        //if not found read info file
        if( rifIndex==-1 ) {
            rif *oneRif = new rif( RepairInfoFile.getSafeString() );
                //oneRif->setDescName( RepairInfoFile.getSafeString() );
            oneRif->readRIF( RepairInfoFile.getSafeString() );
            if( numRifs == rifSize ){
                if(rifSize==0) {
                        //create array of pointers to rifObjs
                    rifSize += RIFINC;
                    rifObjs = new rif*[ rifSize ];
                } else {
                        // create tmp array of rif objects
                    rif **tmpRif;
                    tmpRif = new rif*[rifSize+RIFINC];
                    for(int xx=0;xx<rifSize;xx++)
                        tmpRif[xx] = rifObjs[xx];
                    delete [] rifObjs;
                    rifObjs = tmpRif;
                    rifSize += RIFINC;
                    delete [] tmpRif;
                }
            }
            rifObjs[ numRifs++ ] = oneRif;
            rifIndex = numRifs - 1;
            //delete oneRif;
        } else {
                // reread rif if timestamp changes.
            struct stat rec;
            if(stat( RepairInfoFile, &rec ) == 0)
                if(rifObjs[ rifIndex ]->getTimeStamp() < rec.st_mtim.tv_sec)
                    rifObjs[ rifIndex ]->readRIF( RepairInfoFile.getSafeString() );
        }
    }
        // get bitmap name from microflow
        // search array bitmaps for matching bitmap name and get BMId
    if( bitmapSize > 0 ) {
        for( int xx=0; xx<numBitmaps; xx++ ) {
            if( strcmp(bitmaps[xx]->getName(), Bitmap.getSafeString() ) == 0 ) {
                BMId = xx;
                continue;
            }
        }   
    }

    if( BMId == -1 ) {
        newBitmap *oneBMP;
        if( RepairInfoFile.length() > 0 )
            oneBMP = new newBitmap( Bitmap.getSafeString(), rifObjs[ rifIndex ]);
        else
            oneBMP = new newBitmap( Bitmap.getSafeString() );
        
        if( numBitmaps == bitmapSize) {
            if(bitmapSize==0) {
                bitmapSize += BMPINC;
                bitmaps = new newBitmap*[bitmapSize];
            } else {
                newBitmap **tmpBMP;
                tmpBMP = new newBitmap*[bitmapSize+BMPINC];
                for(int xx=0;xx<bitmapSize;xx++)
                    tmpBMP[xx] = bitmaps[xx];
                delete [] bitmaps;
                bitmaps = tmpBMP;
                bitmapSize += BMPINC;
                delete [] tmpBMP;
            }
        }

        bitmaps[ numBitmaps++ ] = oneBMP;
        BMId = numBitmaps - 1;
            //delete oneBMP;
    }

// unpack DataND string and put result in bitmap object
// assign rif index to bitmap object

    my_ev_MBistUnpack *MBist = (my_ev_MBistUnpack*) GetCache ().Alloc (BMId, DataFilterFormat, IN_BITS_DATA_MASK, DEBUG);

// loop through failures and assign repair column and row groups to each bitmap
// if more than available solutions mark as unrepairable and return unrepairable
// push bitmap into vector of bitmap objects
    if (MBist != NULL) {
                
            //if no MaxFailToLog arg passed, use total bits in memory
        if ((MaxFailToLog == TR_NO_INT) || (MaxFailToLog < 0)) {
            int rows = rifObjs[ rifIndex ]->getSliceColDim() * rifObjs[ rifIndex ]->getNumXSlices() * rifObjs[ rifIndex ]->getMux();
            int cols = rifObjs[ rifIndex ]->getSliceRowDim() * rifObjs[ rifIndex ]->getNumYSlices();
            MaxFailToLog = rows * cols;
        }
        
        ev_ArrayId *data_array = ev_ArrayId::Translate (BistData);
        int len = (data_array != NULL) ? data_array -> GetNumPoints () : 0;
        ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());

        for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

            ev_ArrayInt *data = (data_array != NULL) ? data_array -> GetIntArray (site) : NULL;

                //update Process
                //Process will now:
                // 1. find X, Y, Q
                // 2. determine if solution exists in object
                // 3. if solution alrerady exists in object mark as unrepairable
                // 4. if no solution in object calculate repair solution
                // 5. move to next failure
                //
            NumFails = MBist -> Process (site, data, len, DataFilterMemNum,
                                         MaxFailToLog, Timeout, XAddrOffset, YAddrOffset,
                                         ExtDlog, earlyT, MemAddrStart, MemAddrEnd,
                                         rifIndex, BMId);
            
            if (NumFails > 0) {
                if( bitmaps[ BMId ]->getRepairable( site-1 ) )
                    status[site] = (tm_rslt) REPAIRABLE; //need to be repairable
                else
                    status[site] = (tm_rslt) FAIL;
            } else {
                status[site] = (tm_rslt)PASS;
            }
        }
    }

   return( status ); // default return.  Need to be replaced by programmer
   
} // TIMbistDataND_noBMP::Execute */

//------------------------------------------------------------------------------
void TIMbistDataND_noBMP::StartUp( void )
{
} // TIMbistDataND_noBMP::StartUp */

//------------------------------------------------------------------------------
boolean TIMbistDataND_noBMP::ParamCheck( void )
{
    boolean status = TRUE;
    if (Bitmap == NULL) {
        if (ev_FromExec)
	    fprintf (stdout, "%30s - Row %3d : Bitmap field not specified. Unable to execute\n",
                     EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
        else
            EVm_error ("Bitmap field must be specified.", __FILE__, __LINE__);
        status = FALSE;
    }
    if ( DataFilterFormat == NULL) {
        if (ev_FromExec)
	    fprintf (stdout, "%30s - Row %3d : Formatting string not specified. Unable to execute\n",
                     EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
        else
	    EVm_error ("Formatting string must be specified.", __FILE__, __LINE__);
	
        status = FALSE;
    }

    if ( (XAddrOffset == TR_NO_INT) || (XAddrOffset < 0) ) XAddrOffset = 0;
    if ( XAddrOffset > MAX_ADDR_OFFSET ) {
      if (ev_FromExec)
        fprintf (stdout, "%30s - Row %3d : XAddrOffset should be less than %d\n",
                 EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, MAX_ADDR_OFFSET);
      else
        EVm_error ("XAddrOffset invalid.", __FILE__, __LINE__);
      status = FALSE;
    }

    if ( (YAddrOffset == TR_NO_INT) || (YAddrOffset < 0) )  YAddrOffset = 0;
    if ( YAddrOffset > MAX_ADDR_OFFSET ) {
      if (ev_FromExec)
        fprintf (stdout, "%30s - Row %3d : YAddrOffset should be less than %d\n",
                 EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, MAX_ADDR_OFFSET);
      else
        EVm_error ("YAddrOffset invalid.", __FILE__, __LINE__);
      status = FALSE;
    }

    ev_FromExec = FALSE;
    return status;
} // TIMbistDataND_noBMP::ParamCheck */

//------------------------------------------------------------------------------
void TIMbistDataND_noBMP::Reset( void )
{
} // TIMbistDataND_noBMP::Reset */

//------------------------------------------------------------------------------
const char* TIMbistDataND_noBMP::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIMbistDataND_noBMP::CompileDate */


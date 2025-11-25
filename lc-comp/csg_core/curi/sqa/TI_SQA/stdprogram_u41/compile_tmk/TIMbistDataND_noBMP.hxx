/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMbistDataND_noBMP.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 03/23/12 09:12:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMbistDataND_noBMP.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMbistDataND_noBMP.hxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  law   1.0     02/13/12    First release - rewrite of DataND to ***/
/***                            remove usage of enVision bitmaps and ***/
/***                            bitmap containers.  using bitmaps    ***/
/***                            caused memory leaks and eventual pgm ***/
/***                            crashes in majority of C014.P ASICs  ***/
/***  law   1.1     03/01/12    Add row dimension to solution in     ***/
/***                            newBitmap obj                        ***/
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
//
// IMPORT LIBRARIES ****************************************************/

#if !defined(_TIMBISTDATAND_NOBMP_HXX_)
#define _TIMBISTDATAND_NOBMP_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <MFMid.hxx>
#include <TIMbistDataND.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif


// CLASS DECLARATION ***********************************************************
class rif {
  public:
	  rif();
          rif( const char * );
	  ~rif();
	  rif *operator= (const rif * );
          void readRIF( const char *fileName );

	  const int getTotalSlices() const     { return totalSlices; }
	  const int getNumXSlices()  const     { return numXSlices; }
	  const int getNumYSlices()  const     { return numYSlices; }
	  const int getSliceColDim() const     { return sliceColDim; }
	  const int getSliceRowDim() const     { return sliceRowDim; }
	  const int getRepRowsPerSlice() const { return repRowsPerSlice; }
	  const int getRepColsPerSlice() const { return repColsPerSlice; }
	  const int getRowDomains() const      { return rowDomains; }
	  const int getColDomains() const      { return colDomains; }
	  const int getRepRowSize() const      { return repRowSize; }
	  const int getRepColSize() const      { return repColSize; }
	  const int getRepRowMod() const       { return repRowMod; }
	  const int getRepColMod() const       { return repColMod; }
	  const int getNumSolns() const        { return numSolutions; }
	  const char* getrifName() const       { return Name; }
	  const int getMux() const             { return mux; }
	  const int getIOsPerSlice() const     { return iosPerSlice; }
          const int getWeight() const          { return weight; }
          const int getEnableAdjChk() const    { return enableAdjChk; }
          const int getTimeStamp() const       { return TimeStamp; }
    	  void setTotalSlices( int numSlices )  { totalSlices = numSlices; }
	  void setNumXSlices( int xSlice )      { numXSlices = xSlice; }
	  void setNumYSlices( int ySlice )      { numYSlices = ySlice; }
	  void setSliceColDim( int colDim )     { sliceColDim = colDim; }
	  void setSliceRowDim( int rowDim )     { sliceRowDim = rowDim; }
	  void setRepRowsPerSlice( int rowPer ) { repRowsPerSlice = rowPer; }
	  void setRepColsPerSlice( int colPer ) { repColsPerSlice = colPer; }
	  void setRowDomains( int rowDomain)    { rowDomains = rowDomain; }
	  void setColDomains( int colDomain)    { colDomains = colDomain; }
	  void setRepRowSize( int rowSize)      { repRowSize = rowSize; }
	  void setRepColSize( int colSize)      { repColSize = colSize; }
	  void setRepRowMod( int mod )          { repRowMod = mod; }
	  void setRepColMod( int mod )          { repColMod = mod; }
	  void setNumSolns( int solns )         { numSolutions = solns; }
	  void setDescName( EV_String desc )        { strcpy( Name, desc ); }
	  void setIOPerSlice( int ios )         { iosPerSlice = ios; }
	  void setMux( int muxVal )             { mux = muxVal; }
          void setWeight( int w )               { weight = w; }
          void setEnableAdjChk( int a )         { enableAdjChk = a; }
          void setTimeStamp( int a )            { TimeStamp = a; }
  private:
	  int totalSlices;
	  int numXSlices;
	  int numYSlices;
	  int sliceColDim;
	  int sliceRowDim;
	  int repRowsPerSlice;
	  int repColsPerSlice;
	  int rowDomains;
	  int colDomains;
	  int repRowSize;
	  int repColSize;
	  int repRowMod;
	  int repColMod;
	  int numSolutions;
	  int mux;
	  int iosPerSlice;
          int weight;
          int enableAdjChk;
          int32 TimeStamp;
        //char* descName;
          char* Name;
};

class newBitmap {
  public:
    newBitmap();
    newBitmap( const char* );
    newBitmap( const char*, rif* );
    ~newBitmap();
    newBitmap *operator= ( const newBitmap* );
    void setName( EV_String BMP ) {
            //char *tmpBMP = (char*) BMP;
        strcpy( Name, BMP );
    }
    void setSolution( int site, int rowcol, int sector, int soln ) { solution[ site ][ rowcol ][ sector ] = soln; }
    void setRepairable( int site, boolean repair ) { repairable[ site ] = repair; }
    void setSites( int numSites ) { totalSites = numSites;   }
    void setSectors( int numSectors) { totalSectors = numSectors; }
    int getNumSectors() { return totalSectors; }
    int getNumSites() { return totalSites; }
        //void copyRifData( rif *other )  { rifData = other; }

    void initSolution( int );
    void calculateSolution( int, int, int, rif*, int, boolean ); //RM70, 71, 72, 73
    void zap( );
    
    const char*   getName()             { return Name; }
    const boolean getRepairable( int s )    { return repairable[ s ]; }
    const int     getSolution( int s, int rowcol, int sec )  { return solution[ s ][ rowcol ][ sec ]; }
    const boolean getNotRepMem() { return notRepairableMem; }    
  private:
    char* Name;
    unsigned32*** solution;  // let build repair deal with string conversion  // solution needs to be multi dim array of ints
    boolean* repairable;
    boolean notRepairableMem;
    int totalSites;
    int totalSectors;
};

class my_ev_MBistUnpack : public ev_MBistUnpack
{
    public:
    	my_ev_MBistUnpack ();
	~my_ev_MBistUnpack ();

	boolean Match (const char *str) const;
	void SetFormat (const char *str, int data_mask, int do_print);

//        my_ev_MBistUnpack();
        int Process ( int site, int *Arr, int ULen, int MemNum, int maxfails, tr_float_t timeout,
                      int xoffset, int yoffset, boolean Print, int &earlyT, int MemAddrStart,
                      int MemAddrEnd, int rifIndex, int BMid ) const;
    private:
	char Format[8192];
	VIntArray Cmds;
	VIntArray MemCmds;
	int32 Mask;
	short NBits;
	short NMod32Bits;
	short NWords;
	short NCmds;
	short NumData;
	char  IsValid;
	char  NumQ;
	short NMemCmds;

	void Zap ();
    
        my_ev_MBistUnpack (const my_ev_MBistUnpack &);		/* So they can't be used */
        my_ev_MBistUnpack &operator = (const my_ev_MBistUnpack &);
};

class my_ev_MBistCache {
    public:
	my_ev_MBistCache ();
	~my_ev_MBistCache ();

	my_ev_MBistUnpack *Find (int memid, const char *str) const;
	my_ev_MBistUnpack *Alloc (int memid, const char *str, int data_mask, int do_print);
    private:
	VInt2dArray List;

	my_ev_MBistCache (const ev_MBistCache &);			/* So they can't be used */
	my_ev_MBistCache &operator = (const ev_MBistCache &);
};

//extern newBitmap *bitmaps;
//extern int numBitmaps;

class TIMbistDataND_noBMP : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIMbistDataND_noBMP( void );
      ~TIMbistDataND_noBMP( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      ev_multi_evc_ArrayId                BistData;
      EV_String                           Bitmap;
        //BaseSymbol*                         Bitmap;
      EV_String                           RepairInfoFile;
      EV_String                           DataFilterFormat;
      int                                 DataFilterMemNum;
      int                                 MaxFailToLog;
      int                                 XAddrOffset;
      int                                 YAddrOffset;
      tr_float_t                          Timeout;
      int                                 MemAddrStart;
      int                                 MemAddrEnd;
        //boolean                             TWDatalog;
}; // class TIMbistDataND_noBMP */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIMbistDataND_noBMP_ARGUMENT_ARRAYS \

#endif // _TIMBISTDATAND_NOBMP_HXX_

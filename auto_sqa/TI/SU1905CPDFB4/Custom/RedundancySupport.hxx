// ****************************************************************************
// * LTX FUSION VX250 Memory Test Program - V1.0
// * Suported in enVision R10.8.3.1  - released in Kfab 1/30/2002
// *
// * TI PROPRIETARY - The code whithin this file is the property of 
// * Texas Instruments, Incorporated  - Sat Jan 19 12:05:03 CST 2002
// *
// * TESTER MODEL: LTX FUSION VX250 250 MHz
// * TESTER FILE: JALA35B4/PUTFILENAMEHERE.cxx
// *
// * Functions Declared:
// * Functions called:
// * Globals used:
// * Dependencies:
// * Comments:
// *
// *
// * PLEASE BE COURTEOUS TO YOUR COLLEAGUES, please log any changes here, 
// * and add the same comments when you check the file in.  There are
// * scripts running that use these comments.  Thanks.
// *
// * Revision History:
// * SivaP       1/19/2002       Created for TI By Siva Paramanandam. 
// * SivaP       3/02/2002       Modified EV_MemoryInfo to support removing the 
// *				 scrambling from C code, and into a lookup table.
// * SivaP       3/02/2002       Added support for adding bitmap name to redun. container
#if !defined(REDUNDANCY_SUPPORT)
#define REDUNDANCY_SUPPORT
#include <tr_typedefs.h>
#include <VirtArray.hxx>
#include <MemoryBitMap.hxx>


enum EV_RedunSolType {
	EVM_RowSoln,
	EVM_ColSoln 
};

enum EV_RepResult {
        EV_Nominal,
        EV_Repairable,
        EV_NonRepairable,
        EV_Error,
	EV_Unknown
};
enum EV_BitRepType {
	EV_RowOriented,
	EV_ColOriented, 
	EV_LargestFail 
};


struct EV_RedunSolnRec {
	EV_RedunSolType Type;
	int32 Value;
	int32 Domain;
	EV_RedunSolnRec &operator = (const EV_RedunSolnRec &other) {
	  Type = other.Type;
	  Value = other.Value;
	  Domain = other.Domain;
	  return *this;
	}
};

struct EV_MemoryInfo {
    char *str;          /* sub string to recognize memory with */
    int (*redsoln_func)(EV_RedunSolType &type, int soln, int &solnout);
};

/* Eventually, the first four elements of this struct to come from memory descriptor - SKPY */
struct ev_MemInfo {
    char *str;          /* sub string to recognize memory with */
    int NumR;
    int NumC;
    char *RedundancyFile;
    boolean (*trans_func)(int mnum, int X, int Y, int D, int &R, int &C);
    int (*redsoln_func)(EV_RedunSolType type, int soln, int &solnout);
    int GetNumberOfMems() {return EV_DIM(this);}
}; 




/*Creates a smaller slice level ev_MemCacheData from an die level ev_MemCacheData */

int ev_ImageFailsBySlice (ev_MemCacheData &Fails, ev_MemCacheData &Data, int MaxFailRows,
      int row_start, int col_start, int row_end, int col_end);

/*********************************************************************************/
/*  evS_RedundancyContainer and evS_VMRedContArray are effectively dynamically   */
/*  sized arrays indexed by BMId (memoryarray) and site respectively.  These two */
/*  arrays are built by first creating an array of ponters to ints.  Then As we  */
/*  need them, cast these pointers to evS_VMRedContArray ans evS_VMRedContSite   */
/*  as neccessary. We overload the '[]' operator to allocate memory for          */
/*  additional elements when needed.  This method to create an array that can be */
/*  sized dynamically at run time.						 */
/*  Alternatively, in evS_VMRedContSite we create an array of Slices 		 */
/*  (Slice = smallest independently repairable section of memory) by allocating  */
/*  it all in one contiguous chunk on the heap, and using '[]' as it was meant   */
/*  to be used.  This is a cleaner implementation, but you need to know how many */
/*  elements you need at allocation time.  					 */
/*********************************************************************************/

class evS_RedunSlice {

    public:
          /* constructors, copy constructor, destructor) */
        evS_RedunSlice(): SliceSolns(NULL), NumRepRows(0), NumRepCols(0), RowDomains(1),
	ColDomains(1), Xstart(0), Xstop(0), Ystart(0), Ystop(0), Result(EV_Unknown) {};
        evS_RedunSlice(const evS_RedunSlice &);
        ~evS_RedunSlice();
        
	int32 GetDomain(int32 num, EV_RedunSolType type);
	void GetSoln(int32 soln, EV_RedunSolType &type, int32 &value); 
	int assign_repcol(int cnum);  
	int assign_reprow(int rnum);  
        boolean redrow_available(int32 rdomn = 0); /* Called without an arg, rdomn */
        boolean redcol_available(int32 cdomn = 0); /* and cdomn default to zero    */
	int Next_Available( EV_RedunSolType type);
	int Next_Available();
	void Config(int32 ystart, int32 ystop, int32 xstart, int32 xstop, int32 reprows, 
		    int32 repcols, int32 rowdomains, int32 coldomains);
	void SetResult(EV_RepResult result) {Result = result;}
	EV_RepResult GetResult() {return Result;}
	void GetSize(int32 &xstart, int32 &xstop, int32 &ystart, int32 &ystop); 
	void CheckAdjacency(int32 elemstocheck, EV_RedunSolType type,
		int32 &assign, ev_MemCacheData &SliceFails) ;
        void ZapSolns();

    private:
	EV_RedunSolnRec *SliceSolns;	
	int32 NumRepRows;
	int32 NumRepCols;
	int32 RowDomains;
	int32 ColDomains;
	int32 Xstart;
	int32 Xstop;
	int32 Ystart;
	int32 Ystop;
	EV_RepResult Result;
};

/* ***************************************************************************** */
class evS_VMRedContSite {

    public:

          /* constructor, copy constructor, destructor) */
        evS_VMRedContSite(); 
	evS_VMRedContSite(const evS_VMRedContSite &other);
        ~evS_VMRedContSite();


	  /*Assigning redundancy parameters: Can pass them in, or load them from a file*/
	  /*If reading from a file, config is automatically called */
	int ReadRedunFile(char *name);
	void Config (int32  numslices, int32 slicecoldim, int32 slicerowdim, int32 reprowsperslice, 
	  int32 repcolsperslice, int32 reprowsize, int32 repcolsize, int32 numarraysolns, 
	  int32 reprowmod, int32 repcolmod, int32 numxslices, int32 numyslices, int32 rowdomains,
	  int32 coldomains, int32 rowevenodd,int32 colevenodd, int32 bmid, EV_RepResult result);

	  /* these functions allow operations of Container level solutions.*/
	  /* Normally, these are just a compilation of the slice level solutions, */
	  /* however, Container level solutions may convert the slice solution */
	  /* values to chip level (incorporate Bid) */
	boolean SetSoln(EV_RedunSolType type, int32 value);
	boolean SetSoln(int32 soln, EV_RedunSolType type, int32 value);
	void GetSoln(int32 soln, EV_RedunSolType &type, int32 &value);
	
	int32 GetRepRow() {return RepRowsPerSlice ;}		/* Added for Efuse by Hai */
	int32 GetRepCol() {return RepColsPerSlice ;}		/* Added for Efuse by Hai */
	int32 GetRowDomain() {return RowDomains ;}		/* Added for Efuse by Hai */
	int32 GetColDomain() {return ColDomains ;}		/* Added for Efuse by Hai */

	int32 GetNumArraySoln() {return NumArraySolns ;}        /* Added for Efuse by Hai */
	int32 GetRepRowMod() {return RepRowMod ;}		/* Added for Efuse by Hai */
	int32 GetRepColMod() {return RepColMod ;}		/* Added for Efuse by Hai */
	int32 GetRepRowSize() {return RepRowSize ;}		/* Added for Efuse by Hai */
	int32 GetRepColSize() {return RepColSize ;}		/* Added for Efuse by Hai */
 		
	int32 GetCol() {return SliceColDim;}		        /* Added for Efuse by John */
	int32 GetRow() {return SliceRowDim;}		        /* Added for Efuse by John */
	int32 Getnumxslices() {return NumXSlices;}		/* Added for Efuse by John */
	int32 Getnumyslices() {return NumYSlices;}		/* Added for Efuse by John */
	int32 GetColPERQuads() {return ColSlicePERQuads;}       /* Added for Efuse by John */
	int32 GetRowPERSect() {return RowSlicePerSect;}		/* Added for Efuse by John */
	
	
	void ZapSolns(EV_RedunSolType type);
	void ZapSolns();	 
	int Largest_assigned (EV_RedunSolType type); /* returns index to largest assigned redundant row/col element */
	int32 Largest_assigned ();			/* returns index to largest assigned redundant element */
	int BuildSolutions ();	/*compile solutions from slice level*/
        int BuildSliceSolutions (int slice);	/*compile solutions from slice level*/
	void SetResult(EV_RepResult result);
	EV_RepResult GetResult() {return Result;}
	void GetRedunInfo(int32 &numslices, int32 &slicecoldim, int32 &slicerowdim, int32 &reprowsperslice,
          int32 &repcolsperslice, int32 &reprowsize, int32 &repcolsize, int32 &reprowmod,
          int32 &repcolmod, int32 &rowdomains, int32 &coldomains, int32 &colspercolrep, 
          int32 &rowsperrowrep , int32 &rowevenodd, int32 &colevenodd  );
	int32 GetNumSlices() {return NumSlices;}
	int32 GetRowEvenOdd() {return RowEvenOdd;}
	int32 GetColEvenOdd() {return ColEvenOdd;}
	
	void GetSliceDim(int32 &slicecoldim, int32 &slicerowdim) {
	  slicecoldim=SliceColDim; slicerowdim=SliceRowDim;}

	  /* These functions allow us to talk directly to the container, but pass request on to*/
	  /* the slice in question */
        boolean redrow_available(int slicenum); //We need to size up a redrow and redcol array in config
        boolean redcol_available(int slicenum);
        int assign_reprow(int slicenum, int rnum);  //Assign the repairable row for this slicenum to this rnum.  
        int assign_repcol(int slicenum, int cnum);  // Same but for cols...
	int32 Largest_Assigned (int slicenum, EV_RedunSolType type);
	void SetResult(int slicenum, EV_RepResult result);
	EV_RepResult GetResult(int32 slicenum) {return Slices[slicenum].GetResult();}
	void GetSize(int32 slicenum,int32 &xstart,int32 &xstop,int32 &ystart,int32 &ystop) ;
	void CheckAdjacency(int32 slicenum, EV_RedunSolType type, int32 &assign, ev_MemCacheData &SliceFails);
	EV_RepResult DoMustCols(int32 slice, ev_MemCacheData &SliceFails);
	EV_RepResult DoMustRows(int32 slice, ev_MemCacheData &SliceFails);
	EV_RepResult DoBitRep(int32 slice, ev_MemCacheData &SliceFails, EV_BitRepType reptype);
	EV_RepResult DoBitRep(int32 slice, ev_MemCacheData &SliceFails);
	boolean CheckForChange () const;
	int32 GetMaxRepairs() {  return MaxRepairs; }
	int32 GetMaxRepableFails() {  return MaxRepairableFails; }
	int32 GetMaxRepFailsPerSlice() {  if (NumSlices) return MaxRepairableFails/NumSlices; return 0;}
	int32  SetMaxRepairs(int32 maxfails);
	int32  SetMaxRepableFails(int32 maxrepablefails);
	void SetBitmapName(char * BMname) {  strcpy (BitmapName, BMname); }
	char * GetBitmapName () { return (BitmapName); }

    private:

	EV_RedunSolnRec		*ArraySolns;
        int32                   NumArraySolns;
 	evS_RedunSlice		*Slices;
        int32                   NumSlices;
	int32			NumXSlices;
	int32			NumYSlices;
        int32                   SliceColDim;
        int32                   SliceRowDim;
        int32                   RepRowsPerSlice;
        int32                   RepColsPerSlice;
        int32                   RepRowSize;
        int32                   RepColSize;
        int32                   RepRowMod;
        int32                   RepColMod;
        int32                   RowDomains;
        int32                   ColDomains;
        int32                   ColsPerColRep;
        int32                   RowsPerRowRep;
        int32                   MaxRepairs;
        int32                   MaxRepairableFails;
        int32                   RowEvenOdd;	            // Added by Tyron
        int32                   ColEvenOdd;	            // Added by Tyron
        int32			BMId;  
        int32			ColSlicePERQuads;           // Added by John
        int32			RowSlicePerSect;           // Added by John
        EV_RepResult            Result; 
        int32                   TimeStamp;
	char			FullPath[1024];
        int                     Configured;
	boolean			ExecuteMustCol;
	boolean			ExecuteMustRow;
	boolean			ExecuteBitRep;
	EV_BitRepType		TypeOfBitrep;
	char			BitmapName[1024];
	
};

/*******************************************************************************/
class evS_VMRedContArray {
    public:
	evS_VMRedContArray ();
	evS_VMRedContArray (const evS_VMRedContArray &);
	~evS_VMRedContArray ();

	evS_VMRedContArray &operator = (const evS_VMRedContArray &);
	evS_VMRedContSite &operator [] (int);

    private:
	VIntArray Arr;
};

/*******************************************************************************/
	
class evS_RedundancyContainer {
    public:
	evS_RedundancyContainer ();
	evS_RedundancyContainer (const evS_RedundancyContainer &other);
	~evS_RedundancyContainer ();

	evS_RedundancyContainer &operator = (const evS_RedundancyContainer &);
	evS_VMRedContArray &operator[] (int memoryarray);
	int32 LargestDefined();

    private:
	VIntArray Arr;
};

#endif

//******************************************************************************
//
//  Module : TIEfuseRepair.hxx
//  Purpose: Header file for TIEfuseRepair
//
// WARNING: IF YOU USE THE METHOD TOOL TO GENERATE OR UPDATE THIS SOURCE, A LARGE 
//	    PORTION OF THIS FILE WILL BE LOST.  SHOULD YOU NEED TO USE THE METHOD TOOL
//	    TO CHANGE SOMETHING ABOUT THIS CUSTOM METHOD (FOR EXAMPLE CHANGING THE 
//	    ARGUMENTS), MAKE A BACKUP OF THIS FILE, AND IMPORT CHANGES THAT METOHD TOOL
//	    MAKES INTO THIS FILE.  
//
//******************************************************************************

#if !defined(_TIEFUSEREPAIR_HXX_)
#define _TIEFUSEREPAIR_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>
#include "RedundancySupport.hxx"

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

#define MAXNUMBITS 512 //Change if NOT 64 bit Die ID register; Also change class TI
#define MAXWORDS MAXNUMBITS/32
#define MAXBLOCKS 4

typedef int32 EfuseThreads;

/*
enum EfuseThreads {
  READ_REG = 0,
  LOAD_REG = 1,
  PROG_REG = 2,
  LOAD_READ_REG = 3
};
*/

struct Element {
        int32 bmid;
        int32 block;
        int32 bits;
        EV_RedunSolType type;
        int32 value;
        int32 orderofenable;

        //Constructor  - clears itself upon declaration
        Element(): bmid(-1), value(-1), bits(0), type(EVM_ColSoln), block(-1), orderofenable(1) { };
 
        //Also we can manually clear it ourselves
        void Zap() {
	  bmid = -1, value = -1; bits=0; type=EVM_ColSoln; block=-1; orderofenable=1;
	};

        //Keep config info, and just clear the assigned soln
        void ClearSoln() {
         value = -1;
        };

};

struct FuseImage {

	//this union Allows access to our FuseImage either by fields 
	//(TIDieIDfields),or bulk - by reading and writing whole 32 bit words.

	int32 Word[MAXWORDS];

        //Methods to get data into and out of a FuseImage 
	//in Bulk (using complete words, not by fields)

        //Constructor  - clears itself
	FuseImage () {
	  for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
	}
       
        int32 NumberOfFuse() {
           int32 NumberOfFusesProgramed =0;
	   for (int ii=0;ii<MAXWORDS;ii++) {
             for (int jj= 0; jj < 32; jj++){
                 if(Word[ii] >> (31-jj) & 0x00000001 == 1){NumberOfFusesProgramed++;}
             }
           }
        return NumberOfFusesProgramed;
        }

	void Write(int32 *intarray, int32 numwords) {
	  if (numwords <= MAXWORDS)
	   for (int ii=0;ii<numwords;ii++)
	     Word[ii]=intarray[ii];
	}
	void Read(int32 *intarray, int32 numwords) {
	  if (numwords <= MAXWORDS)
	   for (int ii=0;ii<numwords;ii++)
	     intarray[ii]=Word[ii];
	}
	void Set(int32 intarray) {
	   for (int ii=0;ii<MAXWORDS;ii++)
	     Word[ii]=intarray;
	}
	void Print() {
	   for (int ii=0;ii<MAXWORDS;ii++) {
	     if (!(ii%2)) fprintf(stdout, "\nWord[%2.2d]:\t ",MAXWORDS - 2 - ii);
	     else fprintf(stdout," | ");
	     for (int jj=0;jj<32;jj++) 
		fprintf(stdout,"%1.1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
	   }
	   fprintf(stdout,"\n");
	}
        void PrintToHexStr(char * str) {
	   char buff[4];
           sprintf(buff,"%x", Word[0]);
           strcpy(str, buff);
           strcat(str,"-");
           for (int ii=1;ii<MAXWORDS;ii++) {
                sprintf(buff,"%x", Word[ii]);
		strcat(str,buff);
                if(ii< MAXWORDS -1) {strcat(str,"-");}
	     }
        }
        void PrintToStr(char * str) {
	   char buff[4];
           for (int ii=0;ii<MAXWORDS;ii++) {
             for (int jj=0;jj<32;jj++) {
                sprintf(buff,"%1.1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
		strcat(str,buff);
	     }
             strcat(str,"-");
           }
        }
	void Clear() {
	  for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
	}
	void SetForDebugSwizzle(int32 numbits) {
	   int ii=0;
	   for (ii=0;ii<(numbits/32);ii++)
	     Word[ii]=0x5555AAAA;

	   /* Wierd OS stuff: shift by 32 returns original word, not zero */
	   int32 mask1 = 0xFFFFFFFF << (32-(numbits%32));
	   if ((32-(numbits%32))==32) mask1 = 0x00000000; 

	   Word[ii]=mask1;
	}

	void Swizzle(int32 NumBits) {

	   if (!NumBits) return;

	   NumBits = MAXNUMBITS - NumBits; /* gives us the swizzle behaviour */

	   int32  mask1 = 0xFFFFFFFF >> (32-(NumBits%32));
	   int32  mask2 = 0xFFFFFFFF << (NumBits%32);

	   int32  other[MAXWORDS];
	   int ii = 0;
	   for (ii = 0 ; ii < MAXWORDS; ii++) 
	     other[ii] = 0;

	   int32 wptr = 0;
	   int32 owptr = 0;
	   for (wptr = (NumBits/32) , owptr = (MAXWORDS - 1); wptr > 0; wptr--, owptr--) 
	   {
	     if (wptr >= MAXWORDS) continue;  /* allows user to request a negative swizzle */
	     other[owptr] |=  ((Word[wptr] >> (32-(NumBits%32))) & mask1);
	     other[owptr] |=  ((Word[wptr-1] << (NumBits%32)) & mask2);
	   }
	     /* One more time */
	   if ((32-(NumBits%32))!=32) 
	     other[owptr] |=  ((Word[wptr] >> (32-(NumBits%32))) & mask1);

	   for (ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
	}

	void Flip() {
	   int32 other[MAXWORDS];
	   int ii=0;
	   for (ii=0;ii<MAXWORDS;ii++) {
	   other[MAXWORDS-ii-1]=0;
	     for (int jj=0;jj<32;jj++) 
		other[MAXWORDS-ii-1] |= (((Word[ii] >> jj) & 0x00000001) << (31-jj));
	   }
	   for (ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
	}
};
// CLASS DECLARATION ***********************************************************

class TIEfuseRepair : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEfuseRepair( void );
      ~TIEfuseRepair( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );

      boolean Wait(float delay_value);
      boolean SetSupply(evc_Pgid Pin, float value) ;
      boolean UpdateSpec(char * Spec, char * value) ;
      boolean RunPat(EfuseThreads Pattern_index, boolean Override_fails = TRUE, int32 Ignore_fail_count = 0) ;
      void split4vecs(int32 *vec, int32 &tmpint) ;
      void join4vecs(int32 *vec, int32 &tmpint) ;
      void split8vecs(int32 *vec, int32 &tmpint) ;
      void join8vecs(int32 *vec, int32 &tmpint) ;
      void CompareImages(FuseImage &Image_golden, FuseImage &Image, int32 &result) ;
      void UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write) ;
      boolean ReadChain(FuseImage &Image, EfuseThreads ReadThread, int32 FirstVector, int32 bitstoswizzle = 0) ;
      boolean DumpVectors(FuseImage &Image, EfuseThreads ThreadToDump, int32 ReferenceVector, int32 FirstVector) ;
      boolean UpdateVectors(FuseImage &Image, EfuseThreads ThreadToUpdate, int32 ReferenceVector, int32 FirstVector) ;
      int32 ParseFuseImageStr();
      int32 ReadFuseChainConfigFile();
      int32 CheckForChange () const;
      int32 FindBitMapId (const char *name);
      boolean ParamCheckPatterns() ;
      boolean AssignRepairElememts(int32 site) ;
      boolean BuildImage(FuseImage &Image) ;


      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      int                             NumberOfBitsInChain;
      char*                           FuseChainConfigFile;
      int                             PatternForRead;
      int                             StartVectorForRead;
      int                             PatternForMarginRead;
      int                             StartVectorForMarginRead;
      int                             PatternForLoad;
      int                             StartVectorForLoad;
      int                             PatternForProg;
      evc_Pgid                        InPin;
      evc_Pgid                        OutPin;
      evc_Pgid                        VddPin;
      evc_Pgid                        VppPin;
      tr_float_t                      MReadVdd;
      tr_float_t                      MReadVpp;
      tr_float_t                      ReadVdd;
      tr_float_t                      ReadVpp;
      tr_float_t                      LoadVdd;
      tr_float_t                      LoadVpp;
      tr_float_t                      ProgVdd;
      tr_float_t                      ProgVpp;
      boolean                         Read_Only;
      boolean                         Data_Log;

      int                             NumCols;
      int                             NumRows;
      int                             NumBitsForColRep;
      int                             NumBitsForRowRep;
      Element                         ElementInfo[MAXNUMBITS];
      int32                           NumElems;
      int32                           MaxColGroup;
      int32                           MaxRowGroup;
      int32			      BId;
      char                    	      FullPath[1024];
      int32                   	      TimeStamp;
      boolean 			      Mem_Repairable;
      boolean			      Mem_Unrepairable;
      int32			      slicecoldim;
      int32			      slicerowdim;
      int32			      colspercolrep;
      int32			      rowsperrowrep;

      //Obsoleted. Need dummy str to keep code, Just in Case...
      char			      ImageStr[512]; 


}; // class TIEfuseRepair */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEfuseRepair_ARGUMENT_ARRAYS \

#endif // _TIEFUSEREPAIR_HXX_

//******************************************************************************
//
//  Module : TIEFAsoftRepair.hxx
//  Purpose: Header file for TIEFAsoftRepair
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIEFASOFTREPAIR_HXX_)
#define _TIEFASOFTREPAIR_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

#define MAXNUMBITS 32 //Change if NOT 64 bit Die ID register; Also change class TI
#define MAXWORDS MAXNUMBITS/32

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
	void Print() {
	   for (int ii=0;ii<MAXWORDS;ii++) {
	     for (int jj=0;jj<32;jj++) 
		fprintf(stdout,"%1.1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
	   }
	}
        
	void Clear() {
	  for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
	}
	void Swizzle() {
	   int32 other[MAXWORDS];
           other[0] = Word[1];
           other[1] = Word[0];
           int32 tmp = ((other[1] >> 2) & 0x3fffffff);
	   other[1] = tmp;
	   for (int ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
	}
	void Flip() {
	   int32 other[MAXWORDS];
	   for (int ii=0;ii<MAXWORDS;ii++) {
	   other[MAXWORDS-ii-1]=0;
	     for (int jj=0;jj<32;jj++) 
		other[MAXWORDS-ii-1] |= (((Word[ii] >> jj) & 0x00000001) << (31-jj));
	   }
	   for (ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
	}
};
// CLASS DECLARATION ***********************************************************

// CLASS DECLARATION ***********************************************************

class TIEFAsoftRepair : public evm_BaseMFMethod
{
   public: 

      enum Caches { Serial_ID_A = 2,
                    Serial_ID_B = 3,
                    Serial_ID_C = 4,
		    D_Cache_C0 = 5,
                    D_Cache_C1 = 6,
                    D_Cache_C2 = 7,
                    D_Cache_C3 = 8,
                    D_Cache_C4 = 9,
                    D_Cache_C5 = 10,
                    D_Cache_C6 = 11,
                    D_Cache_C7 = 12,
                    I_Cache_C0 = 13,
                    I_Cache_C1 = 14,
                    I_Cache_C2 = 15,
                    I_Cache_C3 = 16,
                    I_Cache_C4 = 17,
                    I_Cache_C5 = 18,
                    I_Cache_C6 = 19,
                    I_Cache_C7 = 20,
                    L2_Tag_0 = 21,
                    L2_Tag_1 = 22,
                    L2_Tag_2 = 23,
                    L2_Tag_3 = 24,
                    L2_D_Cache_0 = 25,
                    L2_D_Cache_1 = 26,
                    L2_D_Cache_2 = 27,
                    L2_D_Cache_3 = 28
      }; // enum Caches

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEFAsoftRepair( void );
      ~TIEFAsoftRepair( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );
      void split4vecs(int32 *vec, int32 &tmpint) ;
      void Clear_Cpm(evc_Pgid RowAd, EV_Pgid Dat,  int32 pats, int32 offst, int32 start_vs ) ;
      int32 Offsetvalue(int Instance, int ThreadToUpdate );
      int32 ReadGlobSpec(char *Flag, int value );
      void split8vecs(int32 *vec, int32 &tmpint);
      void join4vecs(int32 *vec, int32 &tmpint);
      int32 ParseImage(FuseImage &Image, int start_bit, int num_bits);
      boolean RunPat(int Pattern_index,boolean override, int32 ignfail);
      boolean ReadDieId(FuseImage &Image, int ReadThread, int FirstVector, EV_Pgid out_pins, int32 Array_loc);
      boolean UpdateVectors(FuseImage &Image, int numpins, int32 Instance, int ThreadToUpdate,int FirstVector, int32 PatternOffset, int Refercelabel, EV_Pgid row_pins, int selected_vec, int Wordcnt);

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      Caches                          Array_ID;
      int                             Pattern_Entry;
      int                             Prog_Label;
      evc_Pgid                        AddrPins;
      evc_Pgid                        DataPins;
}; // class TIEFAsoftRepair */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEFAsoftRepair_ARGUMENT_ARRAYS \

#endif // _TIEFASOFTREPAIR_HXX_

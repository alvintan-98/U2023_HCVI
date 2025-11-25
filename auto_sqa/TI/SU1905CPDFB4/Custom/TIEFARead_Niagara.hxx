//***********************************************************************
//                         SCCS    INFO
//
//         MODULE          : %M%
//         VERSION NO.     : %I%
//         FILE CREATED    : %H% %T%
//         PREVIOUS DELTA  : %G% %U%
//         SCCS FILE       : %P%
//         copyright         Texas Instruments, Inc.
//
// ************************************************************************
// end SCCS header
//******************************************************************************
//
//  Module : TIEFARead_Niagara.hxx
//  Purpose: Header file for TIEFARead_Niagara
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIEFAREAD_HXX_)
#define _TIEFAREAD_HXX_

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

enum EfuseThreads {
	   LOAD_REG = 0,
	   PROG_REG = 1,
	   READ_REG = 2
};

struct FuseImage {



	//this union Allows access to our FuseImage either by fields 
	//(TIDieIDfields),or bulk - by reading and writing whole 32 bit words.

	int32 Word[MAXWORDS];

        //Methods to get data into and out of a FuseImage 
	//in Bulk (using complete words, not by fields)

        //Constructor  - clears itself
	FuseImage () {
	  for ( int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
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
           fflush( stdout );
	}

	  void PrintToStr(char * str) {
	      char buff[4];
	      for (int ii=0;ii<MAXWORDS;ii++) {
	          for (int jj=0;jj<32;jj++) {
		        sprintf(buff,"%1.1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
		        strcat(str,buff);
	          }
	      }
	  }



   	void Set(unsigned32 intval) {
            for (int ii=0;ii<MAXWORDS;ii++)
            Word[ii]=intval;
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
	   for (int ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
	}
};

// CLASS DECLARATION ***********************************************************

class TIEFARead_Niagara : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEFARead_Niagara( void );
      ~TIEFARead_Niagara( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );
      void split4vecs(int32 *vec, int32 &tmpint) ;
      int32 Offsetvalue(int Instance, int ThreadToUpdate );
      void split8vecs(int32 *vec, int32 &tmpint);
      void join4vecs(int32 *vec, int32 &tmpint);
      void join2vecs(int32 *vec, int32 &tmpint);
      int32 ParseImage(FuseImage &Image, int start_bit, int num_bits);
      boolean RunPat(int32 Pattern_index,boolean override, int32 ignfail);
      boolean UpdateGlobSpec(char *spec, char *value);
      boolean ReadDieId(FuseImage &Image, EfuseThreads ReadThread, int FirstVector, evc_Pgid out_pins, int32 Array_loc);
      boolean UpdateVectors(FuseImage &Image, int Instance, int ThreadToUpdate,int RefVec, int FirstVector, int32 PatternOffset, EV_Pgid row_pins, int Selected_vec, int WordCnt); 
      void GetCacheInfo(FuseImage &Image);
   //   int GetCacheInfo(FuseImage &Image);

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      evc_Pgid                        RowAddrPins;
      evc_Pgid                        OutPins;
      int                             ReadPattern_Index;
      int                             Read_Cycle;
      int                             RowAddr_Vec;
      char*                           EFA_RowToRead;
      boolean                         DataLog;
      boolean                         PreRead;
      boolean                         PostRead;
      boolean                         PreRead_1A;
      boolean                         PreRead_1B;
      boolean                         PreRead_0;
      boolean                         PostRead_1A;
      boolean                         PostRead_1B;
      boolean                         PostRead_1N;
      boolean                         PostRead_0;
      boolean                         ReadAttempt_1;      
      boolean                         ReadAttempt_2;      
      boolean                         ReadAttempt_3;      
      boolean                         ReadAttempt_4;
      boolean                         ReadAttempt_5;      

            

}; // class TIEFARead_Niagara */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEFARead_Niagara_ARGUMENT_ARRAYS \

#endif // _TIEFAREAD_HXX_

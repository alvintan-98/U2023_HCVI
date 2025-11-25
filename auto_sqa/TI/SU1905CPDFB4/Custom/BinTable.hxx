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
// * Hait        6/03/2002       Modified the size of EV_BinTableSize = 8 for 256 entries
//******************************************************************************
//
//  Module : BinTable.hxx
//  Purpose: Header file for BinTable
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_BINTABLE_HXX_)
#define _BINTABLE_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#define BUFSIZE   1024

#ifdef  ASSERT_BINTABLE
#       undef  ASSERT_BINTABLE
#endif
#define ASSERT_BINTABLE(exp, file, line, errmsg)           _AssertBin_((exp), file , line, errmsg)

inline void _AssertBin_(boolean exp, const char* file, int line, const char* errmsg)
{
        EV_WARNING3(exp, "BinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - %s", file, line, errmsg);
}


// CLASS DECLARATION ***********************************************************

//Currently support 256 flags (8 words) per binning table entry
const int32 EV_BinTableSize = 8; 
const int32 EV_BinTableWidth = (EV_BinTableSize * 32); 

class EV_BinTableInfo {

   public:

        EV_BinTableInfo();
        ~EV_BinTableInfo();

	boolean Load(unsigned32 *intarray, unsigned32 *maskarray, int32 size) ;
	void Read(char * outstr, int32 size) ;
	boolean Read(int32 * intarray, int32 *maskarray, int32 size) ;
	boolean Match(int32 * intarray, int32 size) ;  
	boolean SetBin(int32 hardbin, int32 softbin) ;
	int32 GetBin() ;
	void GetBin(int32 &hardbin, int32 &softbin) ;
	EVO_Bin* GetBinPtr();
	boolean SetBinPtr(EVO_Bin * binptr);

   private:

	unsigned32 	Word[EV_BinTableSize];
	unsigned32 	Mask[EV_BinTableSize];
	int32	  	HardBin; 
	int32	  	SoftBin; 
	EVO_Bin		*BinPtr;
};

//VIntArray is a dynamically scalable array of int. The int's are used here to store pointers 
//to Allocated EV_BinTableInfo's. Hence, it's used to create a Dynamiclly scalable array of 
//EV_BinTableInfo.  Use this technique when you don't know the size of an array until run time.

class EV_BinTableInfoArray {

   public: 
        EV_BinTableInfoArray ();
        EV_BinTableInfoArray (const EV_BinTableInfoArray &);
        ~EV_BinTableInfoArray ();

        EV_BinTableInfoArray &operator = (const EV_BinTableInfoArray &);

        EV_BinTableInfo &operator [] (int);

    private:
        VIntArray Arr;
};




class BinTable : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );
      int	  	      LoadBinTableFile( void ) ;
      void 		      GetFlagState( int32 *builddata, int32 size ) ;

      // The following functions are coded by the MethodTool in the mid file.
      BinTable( void );
      ~BinTable( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );
      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      EVO_Bin  *FindBinPtr(int32 hardbin, int32 softbin);

      //Doesn't Work.  Makes a great NULL pointer generator.... SivaP 02/28/01
      EVO_Bin  *CreateNewBin(int32 hardbin, int32 softbin, int32 entryno = -1);

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      EV_BinTableInfoArray	      BinTableData;
      char 			      FlagArray[EV_BinTableWidth][BUFSIZE];
      int32                           NumFlags;
      int32                           NumBinEntries;
      int32                           TimeStamp;
      int32                           LineNo;
      int32			      LoadErrors;
      char 			      FullPath[BUFSIZE];

      //Passed in from U-flow tool. MicroFlow Programmer 
      //can use, but not Modify.  
      char*                           BinTableFile;
}; // class BinTable */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define BinTable_ARGUMENT_ARRAYS \

#endif // _BINTABLE_HXX_

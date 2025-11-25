/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIBinTable.h                      ***/
/***                    Description : TIBinTable include file        ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#if !defined(_TIBINTABLE_H_)
#define _TIBINTABLE_H_

#include <Unison.h>
#include <vector>

using namespace std;

// CONSTANT DECLARATION ********************************************************

#define BUFSIZE   1024

#ifdef  ASSERT_BINTABLE
#       undef  ASSERT_BINTABLE
#endif
#define ASSERT_BINTABLE(exp, file, line, errmsg)           _AssertBin_((exp), file , line, errmsg)
char ErrStr[BUFSIZE] = "";

inline void _AssertBin_(bool exp, const char* file, int line, const char* errmsg)
{
  sprintf(ErrStr, "TIBinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - %s", file, line, errmsg);
  ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);

}

// CLASS DECLARATION ***********************************************************

//Currently support 256 flags (8 words) per binning table entry
const int EV_BinTableSize = 8; 
const int EV_BinTableWidth = (EV_BinTableSize * 32); 

class EV_BinTableInfo {

   public:

        EV_BinTableInfo();
        ~EV_BinTableInfo();

	bool Load(unsigned int *intarray, unsigned int *maskarray, int size) ;
	void Read(char * outstr, int size) ;
	bool Read(int * intarray, int *maskarray, int size) ;
	bool Match(int * intarray, int size) ;  
	bool SetBin(int hardbin, int softbin) ;
	int GetBin() ;
	void GetBin(int &hardbin, int &softbin) ;
	Bin GetBinPtr();
	bool SetBinPtr(Bin binptr);

   private:

	unsigned int 	Word[EV_BinTableSize];
	unsigned int 	Mask[EV_BinTableSize];
	int	  	HardBin; 
	int	  	SoftBin; 
	Bin		BinPtr;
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

        EV_BinTableInfo operator [] (int);

    private:
        vector<EV_BinTableInfo> Arr;
       
};

class TIBinTable_Class
{
   public: 

      TIBinTable_Class( void ); 
      TIBinTable_Class( StringS TableFile ); 
      ~TIBinTable_Class( void );
      int  Execute( void );
      bool LoadBinTableFile( void ) ;
      void GetFlagState( int *builddata, int size ) ;
      Bin FindBinPtr(int hardbin, int softbin);

      //Doesn't Work.  Makes a great NULL pointer generator.... SivaP 02/28/01
      Bin *CreateNewBin(int hardbin, int softbin, int entryno = -1);

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      EV_BinTableInfoArray	      BinTableData;
      char 			      FlagArray[EV_BinTableWidth][BUFSIZE];
      int                             NumFlags;
      int                             NumBinEntries;
      int                             TimeStamp;
      int                             LineNo;
      int                             LoadErrors;
      char 			      FullPath[BUFSIZE];

      //Passed in from U-flow tool under enVision
      //Passed in when TIBinTable_Class object is created under Unison function
      StringS                           BinTableFile;
}; // class TIBinTable_Class */



#endif // _TIBINTABLE_HXX_

/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMbistDataND.hxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 03/30/12 08:37:57
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMbistDataND.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMbistDataND.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/06/04    First release of TIMbistDataND       ***/
/***  hho   1.2     03/26/09    Add TWDatalog variable               ***/
/***  lwx   1.3     03/31/09    Add MemAddrStart & MemAddrEnd vars.  ***/
/***  lwx   1.4     03/30/12    Add ev_MBistUnpack & ev_MBistCache   ***/
/***********************************************************************/

//****************************************************************************
//* This program is developed by Siva Paramanandam, LTX software engineer
//*
//* This routine is supported by enVision R12.0.4 OS and later
//* Module : TIMbistDataND.hxx
//* Purpose: Header file for TIMbistDataND
//* 
//* TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / FX1
//*   
//* NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//*       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//*
//* Revision History:
//* HongHo     10/06/04       First release of TIMbistDataND 
//* HongHo     03/26/09       Add TWDatalog variable 
//* L.Wilcox   03/31/09       Add MemAddrStart & MemAddrEnd variables 
//* L.Wilcox   03/30/12       Add ev_MBistUnpack & ev_MBistCache  
//******************************************************************************

#if !defined(_TIMBISTDATAND_HXX_)
#define _TIMBISTDATAND_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <MFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************
class ev_MBistUnpack {
    public:
	ev_MBistUnpack ();
	~ev_MBistUnpack ();

	boolean Match (const char *str) const;
	void SetFormat (const char *str, int data_mask, int do_print);

	boolean Ready (EV_BitMapContainer &BM, BaseSymbol *MemDesc, boolean Accum ) const;

	int Process (EV_BitMapContainer &BMC, int site, int *Arr, int ULen, int MemNum, 
	             int maxfails, tr_float_t timeout, int xoffset, int yoffset, 
	             boolean Print, int &earlyT, int MemAddrStart, int MemAddrEnd) const;
	void Finish (EV_BitMapContainer &BMC);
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
	
	
	ev_MBistUnpack (const ev_MBistUnpack &);		/* So they can't be used */
	ev_MBistUnpack &operator = (const ev_MBistUnpack &);
};

class ev_MBistCache {
    public:
	ev_MBistCache ();
	~ev_MBistCache ();

	ev_MBistUnpack *Find (int memid, const char *str) const;
	ev_MBistUnpack *Alloc (int memid, const char *str, int data_mask, int do_print);
    private:
	VInt2dArray List;

	ev_MBistCache (const ev_MBistCache &);			/* So they can't be used */
	ev_MBistCache &operator = (const ev_MBistCache &);
};

class TIMbistDataND : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIMbistDataND( void );
      ~TIMbistDataND( void );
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
      BaseSymbol*                         Bitmap;
      BaseSymbol*                         MemoryDesc;
      EV_String                           DataFilterFormat;
      int                                 DataFilterMemNum;
      boolean                             AccumRslt;
      int                                 MaxFailToLog;
      int                                 XAddrOffset;
      int                                 YAddrOffset;
      tr_float_t                          Timeout;
      int                                 MemAddrStart;
      int                                 MemAddrEnd;
      boolean                             TWDatalog;
}; // class TIMbistDataND */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIMbistDataND_ARGUMENT_ARRAYS \

#endif // _TIMBISTDATAND_HXX_

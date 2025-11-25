#pragma once
#ifndef _CSCDIRECT_H
#define _CSCDIRECT_H

#include <vector>
#include "CSCDPIN96VMCOpCode.h"
#include "CSCInterSlotAcCalInterface.h"
#include "CSCAcCalInterface.h"
#include "CscDmdApi.h"

//****************************************************************************
//
//   Revision Information:
//
//   $Revision:  $
//   $Date: $
//   $Author: $
//
//****************************************************************************
//
//   $Workfile: CSCDirect.h$
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:       1.0
//
//   Date:          Feb 15th 2006
//
//   Author:        Charles Ko
//
//   Description:  User API
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------

namespace CSC {
  namespace DMD {
    typedef struct
    {
      unsigned long word0;
      unsigned long word1;
      unsigned long word2;
    } CSCDCMRawRecord;
  }
}

//
//=============================================================================
//##ModelId=415D9E9C0134
class CSCDirect
{

public:

   //##ModelId=415D9EA3020B
    ~CSCDirect();

   //##ModelId=415D9EA3020C
    static CSCDirect *getInstance();

    // -------------------------------------------------------------------
    // NAME
    // 
    //     read
    // 
    // SYNOPSIS
    // 
    //         bool read(unsigned long slot, unsigned long address, unsigned long& value, unsigned )
    //                   
    //
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    // 
    //      IN  unsigned long slot: slot number
    //      IN  unsigned long addr: offset address
    //      OUT unsigned long &value: value return from instrument
    // 
    // DESCRIPTIONS:
    // 
    //      This api read data from instrument
    //
    // Note:
    //     This api reads from instrument without paged option
    //     Example: DPIN128, DPS16
    // -------------------------------------------------------------------   
   //##ModelId=415D9EA3020E
    bool read(unsigned long slot, unsigned long address, unsigned long &value);

    // -------------------------------------------------------------------
    // NAME
    // 
    //     write
    // 
    // SYNOPSIS
    // 
    //         bool write(unsigned long slot,
    //                    unsigned long address, unsigned long value, unsigned )
    //                   
    //
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    // 
    //      IN  unsigned long slot: slot number
    //      IN  unsigned long addr: offset address
    //      IN  unsigned long value: value to assign
    // 
    // DESCRIPTIONS:
    // 
    //      This api writes data into board
    //
    // Note:
    //     This api writes to instrument with paged option
    //     Example: DPIN96
    // -------------------------------------------------------------------
   //##ModelId=415D9EA3021D
    bool write(unsigned long slot, unsigned long address, unsigned long value);


    // -------------------------------------------------------------------
    // NAME
    // 
    //     read
    // 
    // SYNOPSIS
    // 
    //         bool read(unsigned long slot, unsigned long address, unsigned long& value, unsigned long ePageSel);
    //
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    // 
    //      IN  unsigned long slot: slot number
    //      IN  unsigned long addr: offset address
    //      OUT unsigned long &value: value return from instrument
    //      IN  unsinged long epageSel: page to select
    // 
    // DESCRIPTIONS:
    // 
    //      This api reads data from instrument
    //
    // Note:
    //     This api reads from instrument with paged option
    //     Example: DPIN96
    // -------------------------------------------------------------------    
   //##ModelId=415D9EA3022E
    bool read(unsigned long slot, unsigned long address, unsigned long &value, unsigned long ePageSel);


    // -------------------------------------------------------------------
    // NAME
    // 
    //     write
    // 
    // SYNOPSIS
    // 
    //         bool write(unsigned long slot,
    //                    unsigned long address, unsigned long value, unsigned 
    //                    long ePageSel);
    //
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    // 
    //      IN  unsigned long slot: slot number
    //      IN  unsigned long addr: offset address
    //      IN  unsigned long value: value to assign
    //      IN  unsinged long epageSel: page to select
    // 
    // DESCRIPTIONS:
    // 
    //      This api writes data into board
    //
    // Note:
    //     This api writes to instrument with paged option
    //     Example: DPIN96
    // -------------------------------------------------------------------
   //##ModelId=415D9EA3024A
    bool write(unsigned long slot, unsigned long address, unsigned long value, unsigned long ePageSel);


    // -------------------------------------------------------------------
    // NAME
    // 
    //     isOnline
    // 
    // SYNOPSIS
    // 
    //       bool isOnline()
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    // 
    //      N/A
    //
    // DESCRIPTIONS:
    // 
    //      This api return true if the current mode is online
    //
    // ------------------------------------------------------------------    
   //##ModelId=415D9EA3026D
    bool isOnline();

    // -------------------------------------------------------------------
    // NAME
    // 

	void getDPIN96VMCInstruction(unsigned long long vmemAddr,
	  enum CSC::DMD::DPIN96VMCOpCode& opCode, unsigned long& operand) const;
	void setDPIN96VMCInstruction(unsigned long long vmemAddr,
				     enum CSC::DMD::DPIN96VMCOpCode opCode, 
				     unsigned long operand,
				     enum CSC::DMD::DPIN96VMCCond cond);

    int getLastUsedJTC();

    void addJTC(int jtcNum, unsigned long addr, unsigned long origAddr, std::string& name,  std::string& patName); 


    // Removes jump-target object, associated with the input memory address. 
    // It calls PatternMemory’s removeJTC method, which delegates action down to CSCPT_JumptTarget objects’ remove.
    // Synopsis 
    //   void removeJTC( unsigned long uiOrigAddr )
    // Parameters:
    //   unsigned long origAddr – address of jump to remove
    // Example:
    //   cscDirect->addJTC( 7, 15, 11, "labelString", "patternName" );
    //   cscDirect->removeJTC( 11 );
    void removeJTC( unsigned long uiOrigAddr );

    // AC cal stuff
    CSCInterSlotAcCalInterface* InterSlotAcCal() const;

    CSCAcCalInterface* AcCal() const;

    // DCM CPU write stuff
    void writeDCM(
		  unsigned long slot,   // 0..29
		  unsigned long mcNum,  // 0..1
		  unsigned long addr,   // 0..16M-1 or 0..32M-1
		  unsigned long size,   // 0..16M/32M // When zero is given, nothing will be written into capture memory
		  enum CSC::DMD::CSCDCMAttr attr, // Only DCM_ATTR_APG is allowed at this moment
		  void* contents, // combination of row/column and data, etc. // CSC::DMD::CSCAPGFailRecord only at this moment
		  unsigned long capCnt,
		  bool          updateCapCnt, // When true, the VMC_CAPTURE_COUNT will be updated to the value given by capCnt
		  unsigned long capCnt_DC,
		  bool          updateCapCnt_DC,// When true, the VMC_CAPTURE_COUNT_DC will be updated to the value given by capCnt_DC
		  unsigned long capCnt_FC,
		  bool          updateCapCnt_FC // When true, the VMC_CAPTURE_COUNT_FC will be updated to the value given by capCnt_FC
		  );

private:
    
    void init();
        
    //##ModelId=415D9EA3027B
    CSCDirect();
    
   //##ModelId=415D9EA301FF
    static CSCDirect *m_pInstance;
    
    //dcm_attr_tag_cyc2words(  ... , unsigned long& word0, unsigned long& word1, unsigned long& word2 );
    //dcm_attr_cyc2words(      ... , unsigned long& word0, unsigned long& word1, unsigned long& word2 );
    void dcm_attr_apg2words(      CSC::DMD::CSCAPGFailRecord& rec, unsigned long& word0, unsigned long& word1, unsigned long& word2 );
    void dcm_attr_nochange2words( CSC::DMD::CSCDCMRawRecord&  rec, unsigned long& word0, unsigned long& word1, unsigned long& word2 );
};

#endif

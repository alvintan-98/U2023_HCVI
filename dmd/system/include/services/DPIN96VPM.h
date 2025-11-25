#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPIN96VPM.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
//
// Author: Charles Ko
//
// Description: 
//  This class is to read/write Instrument Controller VPM. It also supports
//  loading predefined signal during board init and job load signal map and
//  site map.
//            
//              
//
// Revision: 
//
//  02/10/2004: Cko    crate
//  02/25/2004: Cko    add sys_assign() and user_assign()
//
//---------------------------------------------------------------------------------------


#ifndef DPIN96_VPM_H
#define DPIN96_VPM_H


#include "CDPIN96RegDef.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

// This class loads/read  VPM ( virtual pin map) into Instrument Controller.
//##ModelId=4035420B01AF

class CSCDPIN96VPM
{

public:

    // constructor
    //##ModelId=4035420D018F
   CSCDPIN96VPM(LTXC::Core::InstrumentInfo const * instInfo, csc::UINT32 slot, csc::UINT32 brdOffset,
                csc::UINT32 userVPMStart);

    // destructor
    //##ModelId=4035420D01A1
   ~CSCDPIN96VPM();

   // -------------------------------------------------------------------
   // NAME
   // 
   //     init
   // 
   // SYNOPSIS
   //       
   //      bool init( csc::UINT32 brdOffset )
   // 
   // 
   // RETURN VALUE
   // 
   //     bool   
   // 
   // ARGUMENTS
   // 
   //     IN  csc::UINT32 brdOffset   board Offset Number by system init
   // 
   // 
   // 
   // DESCRIPTIONS:
   // 
   //     This api will be called during DPIN96 Board Init time
   //     
   // -------------------------------------------------------------------
   bool init( csc::UINT32 brdOffset );

   // -------------------------------------------------------------------
   // NAME
   // 
   //    assign    
   // 
   // SYNOPSIS
   //       
   //      bool assign(  csc::UINT32 grpNo,csc::UINT32 *value32, const csc::UINT32 dataSize )
   // 
   // 
   // RETURN VALUE
   // 
   //     bool   
   // 
   // ARGUMENTS
   // 
   //     IN  csc::UINT32  grpNo        VPM memory group number
   //     IN  csc::UINT32  *value       value to be set in the memory
   //     IN  csc::UINT32 dataSize      number of byte for input buffer
   // 
   // 
   // 
   // DESCRIPTIONS:
   // 
   //     This api sets the VPM  memory by caller specified  group and data
   //     
   // Note:
   //     This api can access Diamond's system reserved memory and user
   //     space memory
   // -------------------------------------------------------------------
   //##ModelId=4035420D01AE
   bool assign( csc::UINT32 grpNo, csc::UINT32 *value32, const csc::UINT32 dataSize);
 

   //--------------------------------------------------------------------
   // NAME
   // 
   //     user_assign
   // 
   // SYNOPSIS
   //       
   //      bool user_assign(char *arrSigMap, csc::UINT32 width, csc::UINT32 depth)
   // 
   // RETURN VALUE
   // 
   //      bool   
   // 
   // ARGUMENTS    
   //       char   *arrSigMap   pointer to the binary signal map data
   //       UINT32 width        width of the signal map in byte 
   //       UINT32 depth        depth of the signal map
   // 
   // DESCRIPTIONS:
   //      This function will be called during job load process. The funtion
   //      assigns the raw data from RsMap to DPIN96 VPM user space.
   //
   // -------------------------------------------------------------------
   //##ModelId=4035420D01BE
    bool user_Assign( char        *arrSigMap, 
                      csc::UINT32 width, 
                      csc::UINT32 depth            );
                      
 
    bool updateHWPinGrp( char         *arrSigMap,
                         csc::UINT32  uiWidth,
                         csc::UINT32  uiDepth,
                         csc::UINT32  grpID         );
   //--------------------------------------------------------------------
   // NAME
   // 
   //     user_assign
   // 
   // SYNOPSIS
   //       
   //      bool user_assign(char *arrSigMap, csc::UINT32 width, csc::UINT32 depth)
   // 
   // RETURN VALUE
   // 
   //      bool   
   // 
   // ARGUMENTS    
   //       char   *arrSigMap   pointer to the binary signal map data
   //       UINT32 width        width of the signal map in byte 
   //       UINT32 depth        depth of the signal map
   // 
   // DESCRIPTIONS:
   //      This function will be called during job load process. The funtion
   //      assigns the raw data from RsMap to DPIN96 VPM user space.
   //
   // -------------------------------------------------------------------
   //##ModelId=4064B27700A3
   bool siteMap_Assign( char *arrSigMap, csc::UINT32 width, csc::UINT32 depth );

   bool jobSigMap_Assign(char *arrJobSigMap, csc::UINT32 uiWidth, csc::UINT32 uiDepth );

   //--------------------------------------------------------------------
   // NAME
   // 
   //     sys_Assign
   // 
   // SYNOPSIS
   //       
   //      bool sys_Assign();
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
   //      This function will be called during DPIN96 Board Init.
   //
   // -------------------------------------------------------------------
   //##ModelId=4035420D01CD
   bool sys_Assign();

   void setIcVpinMap ( unsigned int address,
		     const std::vector<int>& channels );
		     

   // -------------------------------------------------------------------
   // NAME
   // 
   //     getData()    
   // 
   // SYNOPSIS
   //       
   //      bool getData(const unsigned int grpNo, csc::UINT32 &value32 )
   // 
   // RETURN VALUE
   // 
   //      bool   
   // 
   // ARGUMENTS
   // 
   //    IN    grpNo                   VPM group number
   //    OUT   csc::UINT32 *value32    data value
   // 
   // 
   // 
   // 
   // DESCRIPTIONS:
   // 
   //      This api gets the VPM data
   //    
   // 
   // -------------------------------------------------------------------
 	//##ModelId=4035420D01CE
   bool getData( const csc::UINT32 grpNo, std::vector<csc::UINT32> vec );

    // -------------------------------------------------------------------
    // NAME
    // 
    //      setSlot
    // 
    // SYNOPSIS
    // 
    //      void setSlot()
    // 
    // RETURN VALUE
    //    //     IN  csc::UINT32  *value       value to be set in the memory
   //     IN  csc::UINT32 dataSize      number of byte for input buffer
    //      IN UINT32 slot: slot number to be set
    //    
    // ARGUMENTS
    // 
    //      N/A 
    // 
    // DESCRIPTIONS:
    // 
    //      This api sets the slot number
    // -------------------------------------------------------------------
    //##ModelId=4035420D01EE
   void setSlot(csc::UINT32 slot);

    // -------------------------------------------------------------------
    // NAME
    // 
    //      getSlot
    // 
    // SYNOPSIS
    // 
    //      csc::UINT32 getSlot()
    // 
    // RETURN VALUE
    //   
    //      csc::UINT32
    //    
    // ARGUMENTS
    // 
    //      N/A 
    // 
    // DESCRIPTIONS:
    // 
    //      This api gets the slot number
    // -------------------------------------------------------------------
   //##ModelId=4035420D01F0
   csc::UINT32 getSlot();



   // -------------------------------------------------------------------
   // NAME
   // 
   //      setBrdOffset
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBrdOffset()
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api sets the Board Offset Number 
   // -------------------------------------------------------------------
   //##ModelId=4090500E031E
   void setBrdOffset(csc::UINT32 brdOffset);

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getBrdOffset
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBrdOffset()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api gets the Board Offset Number from data member
   // -------------------------------------------------------------------
   //##ModelId=4035420D01FC
   csc::UINT32 getBrdOffset();


   // -------------------------------------------------------------------
   // NAME
   // 
   //     readDPIN96Reg
   // 
   // SYNOPSIS
   // 
   //      bool readDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, 
   //                          csc::UINT32 &data)
   // 
   // RETURN VALUE
   //   
   //      bool
   //    
   // ARGUMENTS
   // 
   //      OUT  UINT32 pageNum: Page number of DPIN96
   //      OUT  UINT32 addr   : Offset address of DPIN96
   //      OUT   UINT32 &data  : data read from DPIN96     
   // 
   // DESCRIPTIONS:
   // 
   //      This api reads the register access
   // -------------------------------------------------------------------
   //##ModelId=403CFC37016A
   bool readDPIN96Reg( csc::UINT32 chipSelect, csc::UINT32 addr, csc::UINT32 &data);


   // -------------------------------------------------------------------
   // NAME
   // 
   //     writeDPIN96Reg
   // 
   // SYNOPSIS
   // 
   //      bool writeDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, 
   //                          csc::UINT32 &data)
   // 
   // RETURN VALUE
   //   
   //      bool
   //    
   // ARGUMENTS
   // 
   //      OUT  UINT32 pageNum: Page number of DPIN96
   //      OUT  UINT32 addr   : Offset address of DPIN96
   //      IN   UINT32 &data  : data read from DPIN96
   // 
   // DESCRIPTIONS:
   // 
   //      This api writes the register access
   // -------------------------------------------------------------------
   //##ModelId=403CFC370199
   bool writeDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, csc::UINT32 data);



   //##ModelId=40A8E8EA0112
   bool burstWrite(csc::UINT32 pageSel, csc::UINT32 addr, csc::UINT32 nElements, csc::UINT32 *Data); 


   // -------------------------------------------------------------------
   // NAME
   // 
   //      getIO_DiagMapOffset()
   // 
   // SYNOPSIS
   // 
   //      UINT32 getIO_DiagMapOffset()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api returns I/O Diagonal Map Offset VPM index number
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB0194
   csc::UINT32 getIO_DiagMapOffset();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getUtil_DiagMapOffset()
   // 
   // SYNOPSIS
   // 
   //      UINT32 getUtil_DiagMapOffset()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api returns Utility channel Diagonal Map Offset VPM index
   //      number
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB0195
   csc::UINT32 getUtil_DiagMapOffset();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getBoardMapOffset
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBoardMapOffset()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api returns Board Offset VPM index number
   //      
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB0196
   csc::UINT32 getBoardMapOffset();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getBoardEven()
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBoardEven()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api returns Board Even VPM index number
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB01A4
   csc::UINT32 getBoardEven();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getBoardOdd()
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBoardOdd()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api returns Board Odd VPM index number
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB01A5
   csc::UINT32 getBoardOdd();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getBoardAll()
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBoardAll()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api returns Board All VPM index number
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB01A6
   csc::UINT32 getBoardAll();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getBoardUtil()
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBoardUtil()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api returns Board Util VPM index number
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB01A7
   csc::UINT32 getBoardUtil();

   // -------------------------------------------------------------------
   // NAME
   // 
   //      getBoarAllWithUtil()
   // 
   // SYNOPSIS
   // 
   //      UINT32 getBoardAllWithUtil()
   // 
   // RETURN VALUE
   //   
   //      csc::UINT32
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api returns Board All With Util VPM index number
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB01A8
   csc::UINT32 getBoardAllWithUtil();

   // -------------------------------------------------------------------
   // NAME
   // 
   //     dumpSysVpm
   // 
   // SYNOPSIS
   // 
   //      void dumpSysVpm( std::string &fileName )
   //                         
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   //      
   //      IN string fileName: file name of dump file
   // 
   // DESCRIPTIONS:
   // 
   //      This api dumps the content of software bin image to ascii format
   //      
   // Note:
   //      This function helps for debugging purpose
   //
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB01A9
   void dumpSysVpm( std::string &fileName );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     writeVPMChanReg()
   // 
   // SYNOPSIS
   // 
   //     bool writeVPMChanReg( csc::UINT32 chnRegValue )
   //                         
   // 
   // RETURN VALUE
   //   
   //      bool
   //    
   // ARGUMENTS
   //      
   //      IN UINT32 chnRegValue: writer value to channel
   //                             register
   // 
   // DESCRIPTIONS:
   // 
   //      This api writes to channel register
   //      
   // -------------------------------------------------------------------
   //##ModelId=407C995400E3
   bool writeVPMChanReg( csc::UINT32 chnRegValue );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     readVPMChanReg()
   // 
   // SYNOPSIS
   // 
   //     bool readVPMChanReg(csc::UINT32 &chnRegValue )
   //                         
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   //      
   //      IN UINT32 &chRegValue: return value of channel register
   // 
   // DESCRIPTIONS:
   // 
   //      This function read IC VPM Channel Register
   //      
   // -------------------------------------------------------------------
   //##ModelId=407C995400ED
   bool readVPMChanReg( csc::UINT32 &chnRegValue );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     vpmTransfer()
   // 
   // SYNOPSIS
   // 
   //     void vpmTransfer( )
   //                         
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   //      
   //      N/A
   // 
   // DESCRIPTIONS:
   // 
   //      This function transfer IC VPM to OMNI VPM
   //      
   // -------------------------------------------------------------------
   //##ModelId=407C99540101
   void vpmTransfer() ;

   // -------------------------------------------------------------------
   // NAME
   // 
   //     setVPDiagonal_Base
   // 
   // SYNOPSIS
   // 
   //     void setVPDiagonal_Base()
   //                         
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   //      
   //      IN UINT32 regData: data to be set
   // 
   // DESCRIPTIONS:
   // 
   //      This function sets data to IC_VP_DIAGONAL_BASE register
   //      
   // -------------------------------------------------------------------
   //##ModelId=407C9954010B
   void setVPDiagonal_Base(csc::UINT32 regData) ;

   // -------------------------------------------------------------------
   // NAME
   // 
   //     getVPDiagonal_Base
   // 
   // SYNOPSIS
   // 
   //     void getVPDiagonal_Base(
   //                         
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   //      
   //      OUT UINT32 regData: data read from the hardware
   // 
   // DESCRIPTIONS:
   // 
   //      This function gets data from IC_VP_DIAGONAL_BASE register
   //      
   // -------------------------------------------------------------------
   //##ModelId=407C99540115
   void getVPDiagonal_Base(csc::UINT32 &regData) ;


   // -------------------------------------------------------------------
   // NAME
   // 
   //     setVPUtilDiagonal_Base
   // 
   // SYNOPSIS
   // 
   //     setVPUtilDiagonal_Base()
   //                         
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   //      
   //      IN UINT32 regData: data to be set
   // 
   // DESCRIPTIONS:
   // 
   //      This function sets data to IC_VP_UTIL_DIAG_BASE register
   //      
   // -------------------------------------------------------------------
   //##ModelId=407C99540129
   void setVPUtilDiag_Base(csc::UINT32 regData) ;

   // -------------------------------------------------------------------
   // NAME
   //      vpmTransferBusy
   //     
   // 
   // SYNOPSIS
   // 
   //      vpmTransferBusy() 
   // 
   // RETURN VALUE
   //   
   //      void
   //    
   // ARGUMENTS
   // 
   //      N/A 
   // 
   // DESCRIPTIONS:
   // 
   //      This api waits for vpmTransferBusy
   // -------------------------------------------------------------------
   //##ModelId=4090500E033C
   bool vpmTransferBusy();

   // -------------------------------------------------------------------
   // NAME
   //      dummyRead
   //     
   // 
   // SYNOPSIS
   // 
   //      bool dummyRead()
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
   //      This api is dummy Read for DSIM simulation
   // -------------------------------------------------------------------
   //##ModelId=4090500E033D
   bool dummyRead();


   //##ModelId=40A8E8EA0170
   csc::UINT32 getBIInstBuffDepth();

   //##ModelId=40A8E8EA0171
   bool waitCleanBIBuffer();

 
   bool enableMultiSite();

   bool disableMultiSite();
private:

   //##ModelId=40E0648F02A1
    void clear();


    // cpy constructor in private section to avoid caller to call it.
    //##ModelId=4035420D019F
    CSCDPIN96VPM( const CSCDPIN96VPM & param );


    // -------------------------------------------------------------------
    // NAME
    // 
    //     setMapBit
    // 
    // SYNOPSIS
    // 
    //      bool setSysDiagMap() 
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    //      N/A      
    // 
    // DESCRIPTIONS:
    // 
    //      This api sets/generate system predefined diagonal software image
    //      without loading to hardware
    // -------------------------------------------------------------------
    //##ModelId=4058D1CB01B4
    bool setSysDiagMap();

    // -------------------------------------------------------------------
    // NAME
    // 
    //     setMapBit
    // 
    // SYNOPSIS
    // 
    //      bool setSysDiagMap() 
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    //      N/A      
    // 
    // DESCRIPTIONS:
    // 
    //      This api sets/generate system predefined signal software image
    //      without loading to hardware
    //      For example: system even, system odd, system all, etc
    //##ModelId=4058D1CB01B5
    bool setSysDefMap();

    // -------------------------------------------------------------------
    // NAME
    // 
    //     setMapBit
    // 
    // SYNOPSIS
    // 
    //      bool setSysDiagMap() 
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    //      N/A      
    // 
    // DESCRIPTIONS:
    // 
    //      This api sets/generate board predefined signal software image
    //      without loading to hardware
    //      For example: board even, board odd, board all, etc
    //##ModelId=4058D1CB01C3
    bool setBrdDefMap();


    // -------------------------------------------------------------------
    // NAME
    // 
    //     setMapBit
    // 
    // SYNOPSIS
    // 
    //      bool setMapBit(csc::UINT32 uiGroup, csc::UINT32 uiBit, char*pMap) 
    //                         
    // 
    // RETURN VALUE
    //   
    //      bool
    //    
    // ARGUMENTS
    // 
    //      IN  UINT32 uiGroup: group number
    //      IN  UINT32 uiBit  : offset bit to be set
    //  
    // 
    // DESCRIPTIONS:
    // 
    //      This api sets bit for given map
    // -------------------------------------------------------------------
    //##ModelId=4035420D01FD
    bool setMapBit(csc::UINT32 uiGroup, csc::UINT32 uiBit);


   // -------------------------------------------------------------------
   // NAME
   // 
   //      loadSysVPM
   // 
   // SYNOPSIS
   // 
   //      bool loadSysVPM()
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
   //      This api load the content of system VPM image to hardware
   // -------------------------------------------------------------------
   //##ModelId=4058D1CB01C4
    bool loadSysVPM();



    // InstrumentInfo and RegisterBus
    LTXC::Core::InstrumentInfo const * m_pInstInfo;
    LTXC::Core::RegisterBus & m_dmdBus;

    // slot of current board
    //##ModelId=4035420D0142
    csc::UINT32 m_u32Slot;

    // Board Offset of current board
    //##ModelId=4035420D0152
    csc::UINT32 m_uiBrdOffset;


    //##ModelId=4035420D0162
    csc::UINT32 m_uiMaxDiagMapGrpOffset;


   //##ModelId=4058D1CB00D9
    csc::UINT32 m_uiUserVPMStart;

   //##ModelId=4058D1CB00E9
    csc::UINT32 m_uiIODiagSigMap_start;

   //##ModelId=4058D1CB00F9
    csc::UINT32 m_uiUtilDiagSigMap_start;

   //##ModelId=4058D1CB0108
    csc::UINT32 m_uiBrdOffset_start;

   //##ModelId=4058D1CB0117
    char * m_pVPMRamSys[dpin96::MAX_IC_VPM_RAM_NUM];


   //##ModelId=4058D1CB0165
    char * m_pVPMRamUser[dpin96::MAX_IC_VPM_RAM_NUM];

   //##ModelId=40E0648F0283
    bool m_bOneChannel;


};



#endif

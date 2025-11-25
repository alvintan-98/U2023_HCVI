//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  08/04/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCDPIN96DRAMField.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    DRAM field object for DPIN96
//
//--------------------------------------------------------------

#include "CSCDPIN96DRAMField.h"          //    CSCDPIN96DRAMField class
#include "CSCGenericException.h"
using namespace csc;


void CSCDPIN96DRAMField::setBits(
    UINT32* pDRAMRec, 
    const UINT32 uiBitsPerPin, 
    const UINT32 uiChannel_in, 
    const UINT32 uiValue, 
    UINT32* pDRAMRecMasks
)
{ 
    if (uiBitsPerPin == 3)
    {        
        UINT32 uiAddress, uiAddressOffset, uiMask;
        UINT32 uiChannel = uiChannel_in;
        // There are 96 channels in DPIN96
        // The first 48 channel belong to MC 0
        if (uiChannel < 48 ) {
            uiAddressOffset = 0;
        } else {
            // The second 48 channel belong to MC 1
            uiAddressOffset =  CSCDPIN96DRAMField::getLinkedRecSize();
            uiChannel       =  uiChannel - 48;
        }
        
        if (uiChannel < 16)
        {
            uiAddress = 2 + uiAddressOffset;
            uiMask = 1 << (16 + uiChannel);
        }
        else
        {
            uiAddress = 3 + uiAddressOffset;
            uiMask = 1 << (uiChannel - 16);
        }

      //  set port A
      if (uiValue & 0x1)
        {
          pDRAMRec[uiAddress] |= uiMask;
        }
      else
        {
          pDRAMRec[uiAddress] &= ~uiMask;
        }
        
      //set port A mask
      pDRAMRecMasks[uiAddress] |= uiMask;
      
      //  set port C
      if (uiValue & 0x4)
        {
          pDRAMRec[uiAddress + 3] |= uiMask;
        }
      else
        {
          pDRAMRec[uiAddress + 3] &= ~uiMask;
        }
        
      //set port C mask
      pDRAMRecMasks[uiAddress + 3] |= uiMask;
      
      if (uiChannel < 32)
        {
          uiAddress = 4 + uiAddressOffset;
          uiMask = 1 << uiChannel;
        }
      else
        {
          uiAddress = 5 + uiAddressOffset;
          uiMask = 1 << (uiChannel - 32);
        }
      //  set port B
      if (uiValue & 0x2)
        {
          pDRAMRec[uiAddress] |= uiMask;
        }
      else
        {
          pDRAMRec[uiAddress] &= ~uiMask;
        }

        //set port B mask
        pDRAMRecMasks[uiAddress] |= uiMask;
    
    } // uiBit 3
}
//##ModelId=41ACED910265
UINT32 CSCDPIN96DRAMField::getBits(UINT32* pDRAMRec, const UINT32 uiBitsPerPin, 
            const UINT32 uiChannel_in)
{
    UINT32 uiResult = 0;
    if (uiBitsPerPin == 3)
    {
        UINT32 uiAddress, uiAddressOffset, uiMask;
		UINT32 uiChannel = uiChannel_in;
		// There are 96 channels in DPIN96
		// The first 48 channel belong to MC 0
		if (uiChannel < 48 ) {
			uiAddressOffset = 0;
		} else {
			// The second 48 channel belong to MC 1
			uiAddressOffset =  CSCDPIN96DRAMField::getLinkedRecSize();
			uiChannel       =  uiChannel - 48;
		}

        if (uiChannel < 16)
        {
            uiAddress = 2 + uiAddressOffset;
            uiMask = 1 << (16 + uiChannel);
        }
        else
        {
            uiAddress = 3 + uiAddressOffset;
            uiMask = 1 << (uiChannel - 16);
        }
        //  get port A
        if (pDRAMRec[uiAddress] & uiMask)
        {
            uiResult |= 0x1;
        }
        //  get port C
        if (pDRAMRec[uiAddress + 3] & uiMask)
        {
            uiResult |= 0x4;
        }
        if (uiChannel < 32)
        {
            uiAddress = 4 + uiAddressOffset; 
            uiMask = 1 << uiChannel;
        }
        else
        {
            uiAddress = 5 + uiAddressOffset;
            uiMask = 1 << (uiChannel - 32);
        }
        //  get port B
        if (pDRAMRec[uiAddress] & uiMask)
        {
            uiResult |= 0x2;
        }
    }
    return uiResult;
}







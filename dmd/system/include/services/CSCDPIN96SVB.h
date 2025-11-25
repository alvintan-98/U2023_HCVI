#ifndef CSCDPIN96SVB_H_HEADER_INCLUDED
#define CSCDPIN96SVB_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision:  $
//  $Date:   $
//  $Author:    tbabayan $
//
//**************************************************************
//
//  $Workfile:   CSCDPIN96SVB.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:    1.0
//
//  Date:       22/02/06
//
//  Author:     Tigran Babayan
//
//  Description:    SCAN Vector Block for DPIN96 ver 1
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"

//##Documentation
//## SCAN Vector Block for DPIN96 ver 1.
class CSCDPIN96SVB
{
  public:
    //##Documentation
    //## SVB header field type enumeration.
    enum HdrType
    {
        htNop       = 0x00,
        //htReset = 0x01,
		htScanId    = 0x08,
        htStart     = 0x0E,
        htEnd       = 0x0F
    };

    //##Documentation
    //## SVB format enumeration.
    enum HdrFormat
    {
        hfFormat1 = 0x01
    };


    //##Documentation
    //## SVB header tag enumeration
    enum HdrTag
    {
        htgFirst = 0x0,
        htgNext = 0x1,
        htgLast = 0x2,
        htgSkip = 0x3,
        htgMcd = 0x4
    };

//    //##Documentation
//    //## Return number of words to store the data for specified number of chains
//    static csc::UINT32 getSigWords(csc::UINT32 sigCount);

    //##Documentation
    //## Return size in 32 bit words of max required SVB.
    static csc::UINT32 getSize(csc::UINT32 chainNum)
        { return chainNum * 8 + 2; /*1W-header, 1W-footer, 8 words per each chain (72 vectors in each chain)*/}

    //##Documentation
    //## Returns the number of vectors in one SVB
    static csc::UINT32 getVectorSize()
        { return 72; }

    //##Documentation
    //## Set SVB header start signature (hdr_sosvb). Only lower 4 bits are used.
    static void setHeaderStart(csc::UINT32* header, HdrType code)
        { header[0] = (header[0] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return SVB header start signature (hdr_sosvb). Only lower 4 bits are used.
    static HdrType getHeaderStart(csc::UINT32* header)
        { return (HdrType)(header[0] & 0xF); }

    //##Documentation
    //## Set SVB format. Only lower 4 bits are used.
    static void setFormat(csc::UINT32* header, HdrFormat format)
    { header[0] = (header[0] & 0xFFFFFF0F) | ((((csc::UINT32)format) & 0xF) << 4); }

    //##Documentation
    //## Return SVB format. Only lower 4 bits are used.
    static HdrFormat getFormat(csc::UINT32* header)
        { return (HdrFormat)((header[0] >> 4) & 0xF); }

    //##Documentation
    //## Set SCAN chain count. Only lower 8 bits are used.
    static void setChainCount(csc::UINT32* header, csc::UINT32 chainCnt)
        { header[0] = (header[0] & 0xFFFF00FF) | ((chainCnt & 0xFF) << 8); }

    //##Documentation
    //## Return SCAN chain count. Only lower 8 bits are used.
    static csc::UINT32 getChainCount(csc::UINT32* header)
        { return ((header[0] >> 8) & 0xFF); }

    //##Documentation
    //## Set header reserved value. Only lower 16 bits are used.
    static void setHeaderReserved(csc::UINT32* header, csc::UINT32 reserved)
        { header[0] = (header[0] & 0x0000FFFF) | ((reserved & 0xFFFF) << 16); }
    
    //##Documentation
    //## Return header reserved value. Only lower 16 bits are used.
    static csc::UINT32 getHeaderReserved(csc::UINT32* header)
        { return ((header[0] >> 16) & 0xFFFF); }

    //##Documentation
    //## Set SCAN vector tag. Only lower 5 bits are used.
    static void setTag(csc::UINT32* buf, csc::UINT32 wordNumber,  csc::UINT32 chainIndex, HdrTag tag)
        { buf[1+wordNumber + 8*chainIndex] = (buf[1+wordNumber + 8*chainIndex] & 0xFFFFFFE0) | (tag & 0x1F); }

    //##Documentation
    //## Return SCAN vector tag. Only lower 5 bits are used.
    static csc::UINT32 getTag(csc::UINT32* buf, csc::UINT32 wordNumber, csc::UINT32 chainIndex)
        { return (buf[1+wordNumber + 8*chainIndex] & 0x1F); }

    //##Documentation
    //## Set SVB header end signature (hdr_eosvb). Only lower 4 bits are used.
    static void setHeaderEnd(csc::UINT32* footer,csc::UINT32 chainCount, HdrType code)
    { footer[1+chainCount*8] = (footer[1+chainCount*8] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return SVB header end signature (hdr_eosvb). Only lower 4 bits are used.
    static HdrType getHeaderEnd(csc::UINT32* footer,csc::UINT32 chainCount)
        { return (HdrType)(footer[1+chainCount*8] & 0xF); }

    //##Documentation
    //## Set footer reserved value. Only lower 12 bits are used.
    static void setFooterReserved(csc::UINT32* footer, csc::UINT32 chainCount, csc::UINT32 reserved)
        { footer[1+chainCount*8] = (footer[1+chainCount*8] & 0xFFFF000F) | ((reserved & 0xFFF) << 4); }
    
    //##Documentation
    //## Return header reserved value. Only lower 12 bits are used.
    static csc::UINT32 getFooterReserved(csc::UINT32* footer, csc::UINT32 chainCount)
        { return ((footer[1+chainCount*8] >> 4) & 0xFFF); }

    //##Documentation
    //## Set checksum value. Only lower 16 bits are used.
    static void setCRC16(csc::UINT32* footer, csc::UINT32 chainCount, csc::UINT32 crc16)
        { footer[1+chainCount*8] = (footer[1+chainCount*8] & 0x0000FFFF) | ((crc16 & 0xFFFF) << 16); }
    
    //##Documentation
    //## Return checksum value. Only lower 16 bits are used.
    static csc::UINT32 getCRC16(csc::UINT32* footer, csc::UINT32 chainCount)
        { return ((footer[1+chainCount*8] >> 16) & 0xFFFF); }

    //##Documentation
    //## Set SVB Scan data. 
    //## only 3 lower bits of data are used.
    static void setScanData(csc::UINT32* buf, csc::UINT32 chainNum, 
         csc::UINT32 vectorNum, csc::UINT32 data);

};

#endif /* CSCDPIN96SVB_H_HEADER_INCLUDED */


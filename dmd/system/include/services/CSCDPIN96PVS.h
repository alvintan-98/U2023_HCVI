#ifndef CSCDPIN96PVS_H_HEADER_INCLUDED
#define CSCDPIN96PVS_H_HEADER_INCLUDED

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
//  $Workfile:   CSCDPIN96PVS.h $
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
//  Description:    Parallel Vector Set for DPIN96 ver 1
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"

//##Documentation
//## Parallel Vector Set for DPIN96 ver 1.
class CSCDPIN96PVS
{
  public:
    //##Documentation
    //## PVS header signature.
    static const csc::UINT32 SIGNATURE = 0xC5C;

    //##Documentation
    //## PVS header field type enumeration.
    enum HdrType
    {
        htNop = 0x00,
        htReset = 0x01,
        htStart = 0x04,
        htEnd = 0x05
    };

    //##Documentation
    //## PVS format enumeration.
    enum HdrFormat
    {
        hfFormat1 = 0x01
    };

    //##Documentation
    //## Return size in 32 bit words of PVS header and footer.
    static void getSize(csc::UINT32& headerSize, csc::UINT32& footerSize)
        { headerSize = 2; footerSize = 2; }

    //##Documentation
    //## Set PVS header start signature (hdr_sopvs). Only lower 4 bits are used.
    //## buf should be pointing to the word started with hdr_sopvs
    static void setHeaderStart(csc::UINT32* buf, HdrType code)
        { buf[0] = (buf[0] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return PVS header start signature (hdr_sopvs). Only lower 4 bits are used.
    //## buf should be pointing to the word started with hdr_sopvs
    static HdrType getHeaderStart(csc::UINT32* buf)
        { return (HdrType)(buf[0] & 0xF); }

    //##Documentation
    //## Set PVS format. Only lower 4 bits are used.
    //## buf should be pointing to the word started with hdr_sopvs
    static void setFormat(csc::UINT32* buf, HdrFormat format)
        { buf[0] = (buf[0] & 0xFFFFFF0F) | ((((csc::UINT32)format) & 0xF) << 4); }

    //##Documentation
    //## Return PVS format. Only lower 4 bits are used.
    //## buf should be pointing to the word started with hdr_sopvs
    static HdrFormat getFormat(csc::UINT32* buf)
        { return (HdrFormat)((buf[0] >> 4) & 0xF); }
      
    //##Documentation
    //## Set signal count. Only lower 12 bits are used.
    //## buf should be pointing to the word started with hdr_sopvs
    static void setSignalCount(csc::UINT32* buf, csc::UINT32 count)
        { buf[0] = (buf[0] & 0xFFF000FF) | ((count & 0xFFF) << 8); }

    //##Documentation
    //## Return signal count. Only lower 12 bits are used.
    //## buf should be pointing to the word started with hdr_sopvs
    static csc::UINT32 getSignalCount(csc::UINT32* buf)
        { return ((buf[0] >> 8) & 0xFFF); }

    //##Documentation
    //## Set PVS header signature (should be C5C). Only lower 12 bits are used.
    //## buf should be pointing to the word started with hdr_sopvs
    static void setHeaderSigature(csc::UINT32* buf, csc::UINT32 sign)
        { buf[0] = (buf[0] & 0x000FFFFF) | ((sign & 0xFFF) << 20); }
    
    //##Documentation
    //## Return PVS header signature (should be C5C). Only lower 12 bits are used.
    //## buf should be pointing to the word started with hdr_sopvs
    static csc::UINT32 getHeaderSigature(csc::UINT32* buf)
        { return ((buf[0] >> 20) & 0xFFF); }

    //##Documentation
    //## Set PVB count.
    //## buf should be pointing to the word started with hdr_sopvs
    static void setPVBCount(csc::UINT32* buf, csc::UINT32 count)
        { buf[1] = count; }
    
    //##Documentation
    //## Return PVB count. 
    //## buf should be pointing to the word started with hdr_sopvs
    static csc::UINT32 getPVBCount(csc::UINT32* buf)
        { return buf[1]; }

    //##Documentation
    //## Set PVS header end signature (hdr_eopvs). Only lower 4 bits are used.
    //## buf should be pointing to the word started with hdr_eopvs
    static void setHeaderEnd(csc::UINT32* footer, HdrType code)
    { footer[0] = (footer[0] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return PVS header end signature (hdr_eopvs). Only lower 4 bits are used.
    //## buf should be pointing to the word started with hdr_eopvs
    static HdrType getHeaderEnd(csc::UINT32* footer)
        { return (HdrType)(footer[0] & 0xF); }

    //##Documentation
    //## Set reserved value. Only lower 28 bits are used.
    //## buf should be pointing to the word started with hdr_eopvs
    static void setReserved(csc::UINT32* footer, csc::UINT32 reserved)
        { footer[0] = (footer[0] & 0x0000000F) | ((reserved & 0x0FFFFFFF) << 4); }
    
    //##Documentation
    //## Return reserved value. Only lower 28 bits are used.
    //## buf should be pointing to the word started with hdr_eopvs
    static csc::UINT32 getReserved(csc::UINT32* footer)    
        { return ((footer[0] >> 4) & 0x0FFFFFFF); }

    //##Documentation
    //## Set checksum value.
    //## buf should be pointing to the word started with hdr_eopvs
    static void setCRC32(csc::UINT32* footer, csc::UINT32 crc32)
        { footer[1] = crc32; }
    
    //##Documentation
    //## Return checksum value.
    //## buf should be pointing to the word started with hdr_eopvs
    static csc::UINT32 getCRC32(csc::UINT32* footer)
        { return footer[1]; }
};

#endif /* CSCDPIN96PVS_H_HEADER_INCLUDED */


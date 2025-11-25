#ifndef CSCDPIN96SVS_H_HEADER_INCLUDED
#define CSCDPIN96SVS_H_HEADER_INCLUDED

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
//  $Workfile:   CSCDPIN96SVS.h $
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
//  Description:    SCAN Vector Set for DPIN96 ver 1
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"

//##Documentation
//## SCAN Vector Set for DPIN96 ver 1.
class CSCDPIN96SVS
{
  public:
    //##Documentation
    //## SVS header signature.
    static const csc::UINT32 SIGNATURE = 0xC5C;

    //##Documentation
    //## SVS header field type enumeration.
    enum HdrType
    {
        htNop   = 0x00,
       // htReset = 0x01,
        htSCID  = 0x8,
        htStart = 0x0C,
        htEnd   = 0x0D
    };



    //##Documentation
    //## SVS format enumeration.
    enum HdrFormat
    {
        hfFormat1 = 0x01
    };

    //##Documentation
    //## Return size in 32 bit words of SVS header and footer.
	//## Needs the number of scan chains
    static void getSize(csc::UINT32& headerSize, csc::UINT32& footerSize, csc::UINT32 chainNumber)
        { headerSize = 2 + chainNumber; footerSize = 2; }

    //##Documentation
    //## Set SVS header start signature (hdr_sosvs). Only lower 4 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static void setHeaderStart(csc::UINT32* header, HdrType code)
        { header[0] = (header[0] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return SVS header start signature (hdr_sosvs). Only lower 4 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static HdrType getHeaderStart(csc::UINT32* header)
        { return (HdrType)(header[0] & 0xF); }

    //##Documentation
    //## Set SVS format. Only lower 4 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static void setFormat(csc::UINT32* header, HdrFormat format)
        { header[0] = (header[0] & 0xFFFFFF0F) | ((((csc::UINT32)format) & 0xF) << 4); }

    //##Documentation
    //## Return SVS format. Only lower 4 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static HdrFormat getFormat(csc::UINT32* header)
        { return (HdrFormat)((header[0] >> 4) & 0xF); }
      
    //##Documentation
    //## Set signal count. Only lower 8 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static void setChainCount(csc::UINT32* header, csc::UINT32 count)
        { header[0] = (header[0] & 0xFFFF00FF) | ((count & 0xFF) << 8); }

    //##Documentation
    //## Returns chain count. Only lower 8 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static csc::UINT32 getChainCount(csc::UINT32* header)
        { return ((header[0] >> 8) & 0xFF); }

    //##Documentation
    //## Set header reserved value. Only lower 4 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    //static void setHeaderReserved(csc::UINT32* header, csc::UINT32 reserved)
    //    { header[0] = (header[0] & 0xFFF0FFFF) | ((reserved & 0xF) << 16); }

   //##Documentation
    //## Return header reserved value. Only lower 4 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    //static csc::UINT32 getHeaderReserved(csc::UINT32* header)    
    //    { return ((header[0] >> 16) & 0xF); }

    //##Documentation
    //## Set SVS header signature (should be C5C). Only lower 12 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static void setHeaderSigature(csc::UINT32* header, csc::UINT32 sign)
        { header[0] = (header[0] & 0x000FFFFF) | ((sign & 0xFFF) << 20); }
    
    //##Documentation
    //## Return SVS header signature (should be C5C). Only lower 12 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static csc::UINT32 getHeaderSigature(csc::UINT32* header)
        { return ((header[0] >> 20) & 0xFFF); }

    //##Documentation
    //## Set SVB count.
    //## header should be pointing to the word started with hdr_sosvs
    static void setSVBCount(csc::UINT32* header, csc::UINT32 count)
        { header[1] = count; }
    
    //##Documentation
    //## Return SVB count. 
    //## header should be pointing to the word started with hdr_sosvs
    static csc::UINT32 getSVBCount(csc::UINT32* header)
        { return header[1]; }

    //##Documentation
    //## Set SVS header scan chain id tag (hdr_scid). Only lower 4 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static void setChainIdTag(csc::UINT32* header,csc::UINT32 chainNum, HdrType code )
        { header[chainNum+2] = (header[chainNum+2] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return SVS header scan chain id tag (hdr_scid) (hdr_sosvs). Only lower 4 bits are used.
    //## header should be pointing to the word started with hdr_sosvs
    static HdrType getChainIdTag(csc::UINT32* header, csc::UINT32 chainNum)
        { return (HdrType)(header[chainNum +2] & 0xF); }

    //##Documentation
    //## Set Scan Chain ID.
    //## header should be pointing to the word started with hdr_sosvs
    static void setChainId(csc::UINT32* header, csc::UINT32 chainNum, csc::UINT32 chainId)
        { header[chainNum+2] = (header[chainNum+2] & 0xFFFF00FF) | (((csc::UINT32)chainId & 0xFF) << 8); }

    //##Documentation
    //## Return Scan Chain ID of a given chain. 
    //## header should be pointing to the word started with hdr_sosvs
    static csc::UINT32 getChainId(csc::UINT32* header, csc::UINT32 chainNum )
        { return (HdrType)((header[chainNum +2] >> 8) & 0xFF); }

    //##Documentation
    //## Set SVS header end signature (hdr_eosvs). Only lower 4 bits are used.
    //## footer should be pointing to the word started with hdr_eosvs
    static void setHeaderEnd(csc::UINT32* footer, HdrType code)
    { footer[0] = (footer[0] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return SVS header end signature (hdr_eosvs). Only lower 4 bits are used.
    //## footer should be pointing to the word started with hdr_eosvs
    static HdrType getHeaderEnd(csc::UINT32* footer)
        { return (HdrType)(footer[0] & 0xF); }

    //##Documentation
    //## Set reserved value. Only lower 28 bits are used.
    //## footer should be pointing to the word started with hdr_eosvs
    //static void setFooterReserved(csc::UINT32* footer, csc::UINT32 reserved)
     //   { footer[0] = (footer[0] & 0x0000000F) | ((reserved & 0x0FFFFFFF) << 4); }
    
    //##Documentation
    //## Return reserved value. Only lower 28 bits are used.
    //## footer should be pointing to the word started with hdr_eosvs
    //static csc::UINT32 getFooterReserved(csc::UINT32* footer)    
    //    { return ((footer[0] >> 4) & 0x0FFFFFFF); }

    //##Documentation
    //## Set checksum value.
    //## footer should be pointing to the word started with hdr_eosvs
    static void setCRC32(csc::UINT32* footer, csc::UINT32 crc32)
        { footer[1] = crc32; }
    
    //##Documentation
    //## Return checksum value.
    //## footer should be pointing to the word started with hdr_eosvs
    static csc::UINT32 getCRC32(csc::UINT32* footer)
        { return footer[1]; }
};

#endif /* CSCDPIN96SVS_H_HEADER_INCLUDED */


#ifndef UTF8_H
#define UTF8_H
#include <string.h>
/*
Windows code page and description 


OEM code pages
437 MS-DOS United States 
708 Arabic (ASMO 708) 
709 Arabic (ASMO 449+, BCON V4) 
710 Arabic (Transparent Arabic) 
720 Arabic (Transparent ASMO) 
737 Greek (formerly 437G) 
775 Baltic 
850 MS-DOS Multilingual (Latin I) 
852 MS-DOS Slavic (Latin II) 
855 IBM Cyrillic (primarily Russian) 
857 IBM Turkish 
860 MS-DOS Portuguese 
861 MS-DOS Icelandic 
862 Hebrew 
863 MS-DOS Canadian-French 
864 Arabic 
865 MS-DOS Nordic 
866 MS-DOS Russian (former USSR) 
869 IBM Modern Greek 


ANSI and OEM code pages
874 Thai 
932 Japan 
936 Chinese (PRC, Singapore) 
949 Korean 
950 Chinese (Taiwan Region; Hong Kong SAR, PRC)  

ANSI code pages
1200 Unicode (BMP of ISO 10646) 
1250 Windows 3.1 Eastern European  
1251 Windows 3.1 Cyrillic 
1252 Windows 3.1 Latin 1 (US, Western Europe) 
1253 Windows 3.1 Greek 
1254 Windows 3.1 Turkish 
1255 Hebrew 
1256 Arabic 
1257 Baltic 

OEM code pages
1361 Korean (Johab) 

*/

#define vsIsCodePageLoadedAsUTF8(cp)  (cp!=VSCP_ACTIVE_CODEPAGE && cp!=VSCP_EBCDIC_SBCS)

// The following definitions have to match those in the code page table: unitools/codepagemaps.tx1
#define VSCP_ACTIVE_CODEPAGE     0
#define VSCP_FIRST            29999
#define VSCP_EBCDIC_SBCS           29999
#define VSCP_CYRILLIC_KOI8_R  30000
#define VSCP_ISO_8859_1       30001   /* Western European - Latin 1 */
#define VSCP_ISO_8859_2       30002   /* Central and Eastern Europe - Latin 2*/
#define VSCP_ISO_8859_3       30003   /* Esperanto - Latin 3 */
#define VSCP_ISO_8859_4       30004   /* Latin 4 */
#define VSCP_ISO_8859_5       30005   /* Cyrillic */
#define VSCP_ISO_8859_6       30006   /* Arabic */
#define VSCP_ISO_8859_7       30007   /* Greek */
#define VSCP_ISO_8859_8       30008   /* Hebrew */ 
#define VSCP_ISO_8859_9       30009   /* Latin 5 */
#define VSCP_ISO_8859_10      30010   /* Latin 6 */
#define VSCP_ISO_8859_13      30013   /* Latin 7 */
#define VSCP_ISO_8859_14      30014   /* Latin 8 */
#define VSCP_ISO_8859_15      30015   /* Latin 9 */
#define VSCP_ISO_8859_16      30016   /* Latin 10? */

#define VSCP_CYRILLIC_KOI8_U  30100   // Cyrillic

#define VSCP_JIS_0201         30101   // Japanese
#define VSCP_JIS_0208         30102   // Japanese
#define VSCP_JIS_0212         30103   // Japanese
#define VSCP_KSC_5601         30104   // Korean
#define VSCP_TIS_620          30105   // Thai

#define VSCP_GB_1988          30118   // Chinese Simplified
#define VSCP_GB_2312          30119   // Chinese Simplified
#define VSCP_GB_12345         30120   // Chinese Simplified

#define VSCP_EUC_CN           30121   // Chinese Simplified
#define VSCP_EUC_JP           30122   // Japanese
#define VSCP_EUC_KR           30123   // Korean

#define VSCP_SYMBOLS          30200   // Symbols
#define VSCP_DINGBATS         30201   // Dingbats

// Some hardcoded code pages.
#define VSCP_SJIS             932     // Japanese Shift-JIS
#define VSCP_BIG5             936     // Chinese Traditional Big5


#define VSENCODING_AUTOUNICODE         0x1
#define VSENCODING_AUTOXML             0x2
#define VSENCODING_AUTOEBCDIC          0x4
#define VSENCODING_AUTOUNICODE2        0x8
#define VSENCODING_AUTOEBCDIC_AND_UNICODE   (VSENCODING_AUTOEBCDIC|VSENCODING_AUTOUNICODE)
#define VSENCODING_AUTOEBCDIC_AND_UNICODE2   (VSENCODING_AUTOEBCDIC|VSENCODING_AUTOUNICODE2)

#define VSENCODING_UTF8                    70
#define VSENCODING_UTF8_WITH_SIGNATURE     71
#define VSENCODING_UTF16LE                 72
#define VSENCODING_UTF16LE_WITH_SIGNATURE  73
#define VSENCODING_UTF16BE                 74
#define VSENCODING_UTF16BE_WITH_SIGNATURE  75
#define VSENCODING_UTF32LE                 76
#define VSENCODING_UTF32LE_WITH_SIGNATURE  77
#define VSENCODING_UTF32BE                 78
#define VSENCODING_UTF32BE_WITH_SIGNATURE  79
#define VSENCODING_MAX                     100
            
// Flags returned by vsFileDetermineEncoding
#define VSFDE_XML_ENCODING_ERROR         0x1


struct VSUTF8_FILEINFO1 {
   union {
      int fh;
      void *puserdata;
   };
   const char *pBuf;
   const char *pEndBuf;
};
struct VSUTF8_FILEINFO2 {
   union {
      int fh;
      void *puserdata;
   };
   const unsigned short *pBuf;
   const unsigned short *pEndBuf;
};
struct VSUTF8_FILEINFO4 {
   union {
      int fh;
      void *puserdata;
   };
   const unsigned *pBuf;
   const unsigned *pEndBuf;
};

struct OPENENCODINGTAB {
   char *psz;
   char *pszOption;
   int codePage;
#define OEFLAG_REMOVE_FROM_OPEN  0x1
#define OEFLAG_REMOVE_FROM_SAVEAS 0x2
#define OEFLAG_BINARY             0x4
#define OEFLAG_REMOVE_FROM_DIFF   0x8
#define OEFLAG_REMOVE_FROM_NEW    0x10
//#define OEFLAG_KEEP_FOR_APPEND    0x8
   int OEFlags;
};

VSSTATIC inline unsigned short * VSAPI vsUTF16CharRead2(const unsigned short *pwBuf,const unsigned short *pwEndBuf,unsigned &uch)
{
   if (pwBuf>=pwEndBuf) {
      uch= (unsigned)-1;
      return((unsigned short *)pwBuf);
   }
   uch= *pwBuf++;
   if ((uch&0xFC00)!=(unsigned)0xD800) {
      return((unsigned short *)pwBuf);
   }
   if (pwBuf<pwEndBuf && (*pwBuf&0xFC00)==0xDC00) {
      uch=((unsigned)(uch&0x3ff)<<(unsigned)10)+(*pwBuf&(unsigned)0x3ff)+(unsigned)0x10000;
      ++pwBuf;
   }
   return((unsigned short *)pwBuf);
}
/**
 * Reads a multi-byte UTF-8 sequence.  The current byte MUST
 * be >=0x80 and must be readable (i.e. pBuf<pEndBuf).  This
 * function is intended to be used to speed up reading
 * UTF-8 characters.  See example.
 * 
 * @example
 * 
 * <PRE>
 * void printUTF8String(const char *p,int len)
 * {
 *    const char *pend=p+len;
 *    while (p<pend) {
 *       unsigned uch;
 *       if ((unsigned char)*p<=0x7f) {
 *          uch=(unsigned char)*p;
 *          ++p;
 *       } else {
 *          p=vsUTF8CharRead2(p,pend,uch);
 *       }
 *       printf("uch=%d\n",uch);
 *    }
 * }
 * @param pBuf    Pointer to UTF-8 string
 * @param pEndBuf Pointer past end of UTF-8 string
 * @param uch     Ouput character index.  Set to -1 if character
 *                sequence is truncated (premature end of buffer).
 * @return Returns pointer to next character to read.
 */
VSSTATIC inline char *vsUTF8CharRead2(const char *pBuf,const char *pEndBuf,unsigned &uch)
{
   int i= (unsigned char)*pBuf;

   if ((i&0xE0)==0xC0) {   // high bits are 110 
      if (pBuf+1>=pEndBuf) {
         uch= (unsigned)-1;
         return((char *)pBuf+1);
      }
      uch= i&0x1f;   // Take 5 bits
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      return((char *)(++pBuf));
   }
   if ((i&0xF0)==0xE0) {  // high bits are 1110 
      if (pBuf+2>=pEndBuf) {
         uch= (unsigned)-1;
         return((char *)pBuf+1);
      }
      uch= i&0xf;   // Take 4 bits
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      return((char *)(++pBuf));
   }
   if ((i&0xF8)==0xF0) { // high bits are 11110 
      if (pBuf+3>=pEndBuf) {
         uch= (unsigned)-1;
         return((char *)pBuf+1);
      }
      uch= i&0x7;   // Take 3 bits
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      return((char *)(++pBuf));
   }
   if ((i&0xFC)==0xF8) {    // high bits are 111110 
      if (pBuf+4>=pEndBuf) {
         uch= (unsigned)-1;
         return((char *)pBuf+1);
      }
      uch= i&0x3;   // Take 2 bits
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      return((char *)(++pBuf));
   }
   if ((i&0xFE)==0xFC) {   // high bits are 1111110 
      if (pBuf+5>=pEndBuf) {
         uch= (unsigned)-1;
         return((char *)pBuf+1);
      }
      uch= i&0x1;   // Take 1 bits
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      uch<<=6;
      ++pBuf;
      uch|= (unsigned char)(*pBuf)&0x3f;
      return((char *)(++pBuf));
   }
   uch= (unsigned)-1;
   return((char *)(++pBuf));
}

/**
 * Converts a UTF-32 character range 0x0-0x7fffffff to
 * UTF-8.  The caller must handle converting UTF-16
 * (windows UNICODE) surrogates into the UTF-32 character
 * equivalent.  That is, the caller must convert
 * 0xD800,0x0DC00 to 0x10000.
 * 
 * @param wch    UTF-32 character in range 0x0-0x7fffffff.
 * @param pdest  Pointer to UTF-8 destination buffer
 * @return Returns number of UTF-8 bytes required to encode
 *         the UTF-32 character given.  0 is returned if the UTF-32
 *         character is too large (above 0x7fffffff).
 * @see vsUTF8CharWrite2
 */
VSSTATIC inline int vsUTF8CharWrite(unsigned wch,char *pdest)
{
   if (wch<=0x7f) {
      pdest[0]=(char)wch;
      return(1);
   }
   if (wch<=0x7ff) {
      pdest[1]=(char)(wch&0x3f)|0x80;
      pdest[0]=(char)(wch>>6)|0xC0;
      return(2);
   }
   if (wch<=0xffff) {
      pdest[2]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[1]=(char)(wch&0x3f)|0x80;
      pdest[0]=(char)(wch>>6)|0xE0;
      return(3);
   }
   if (wch<=0x1fffff) {
      pdest[3]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[2]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[1]=(char)(wch&0x3f)|0x80;
      pdest[0]=(char)(wch>>6)|0xF0;
      return(4);
   }
   if (wch<=0x3ffffff) {
      pdest[4]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[3]=(char)(wch&0x3f)|0x80;
      wch=wch>>6;
      pdest[2]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[1]=(char)(wch&0x3f)|0x80;
      pdest[0]=(char)(wch>>6)|0xF8;
      return(5);
   }
   // Above 31 bits not supported
   if (wch<=0x7fffffff) {
      pdest[5]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[4]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[3]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[2]=(char)(wch&0x3f)|0x80;
      wch>>=6;
      pdest[1]=(char)(wch&0x3f)|0x80;
      pdest[0]=(char)((wch>>6)&0x1)|0xFC;
      return(6);
   }
   return(0);
}


EXTERN_C_BEGIN
char * VSAPI vsUTF8CharRead(const char *pBuf,const char *pEndBuf,unsigned &ich,
                            VSUTF8_FILEINFO1 *pfile=0,
                            int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0);
#if BIGENDIAN
   #define vsUTF8ConvertUTF16ToUTF8  vsUTF8ConvertUTF16BEToUTF8
   #define vsUTF8ConvertUTF8ToUTF16  vsUTF8ConvertUTF8ToUTF16BE
   #define vsUTF8ConvertUTF8ToUTF32  vsUTF8ConvertUTF8ToUTF32BE
#else   
   #define vsUTF8ConvertUTF16ToUTF8  vsUTF8ConvertUTF16LEToUTF8
   #define vsUTF8ConvertUTF8ToUTF16  vsUTF8ConvertUTF8ToUTF16LE
   #define vsUTF8ConvertUTF8ToUTF32  vsUTF8ConvertUTF8ToUTF32LE
#endif   
unsigned short * VSAPI vsUTF8ConvertUTF16LEToUTF8(
                                                    const unsigned short *pwBuf,const unsigned short *pwEndBuf,
                                                    char *pDest,int destLen,
                                                    unsigned *pNofBytesWritten=0,
                                                    int *pstatus=0,
                                                    VSUTF8_FILEINFO2 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO2 *pfile,const unsigned short *pCurrentPos)=0,
                                                    int *pXlatError=0);
unsigned * VSAPI vsUTF8ConvertUTF32LEToUTF8(
                                              const unsigned *pwBuf,const unsigned *pwEndBuf,
                                              char *pDest,int destLen,
                                              unsigned *pNofBytesWritten=0,
                                              int *pstatus=0,
                                              VSUTF8_FILEINFO4 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO4 *pfile,const unsigned *pCurrentPos)=0,
                                              int *pXlatError=0);
unsigned short * VSAPI vsUTF8ConvertUTF16BEToUTF8(
                                                    const unsigned short *pwBuf,const unsigned short *pwEndBuf,
                                                    char *pDest,int destLen,
                                                    unsigned *pNofBytesWritten=0,
                                                    int *pstatus=0,
                                                    VSUTF8_FILEINFO2 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO2 *pfile,const unsigned short *pCurrentPos)=0,
                                                    int *pXlatError=0);
unsigned * VSAPI vsUTF8ConvertUTF32BEToUTF8(
                                              const unsigned *pwBuf,const unsigned *pwEndBuf,
                                              char *pDest,int destLen,
                                              unsigned *pNofBytesWritten=0,
                                              int *pstatus=0,
                                              VSUTF8_FILEINFO4 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO4 *pfile,const unsigned *pCurrentPos)=0,
                                              int *pXlatError=0);
char * VSAPI vsUTF8ConvertUTF8ToUTF16LE(
                                          const char *pBuf,const char *pEndBuf,
                                          unsigned short *pwDest,int wDestLen,
                                          unsigned *pNofCharsWritten,
                                          int *pstatus=0,
                                          VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                          int *pXlatError=0);
char * VSAPI vsUTF8ConvertUTF8ToUTF32LE(
                                          const char *pBuf,const char *pEndBuf,
                                          unsigned *pwDest,int wDestLen,
                                          unsigned *pNofCharsWritten,
                                          int *pstatus=0,
                                          VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                          int *pXlatError=0);
char * VSAPI vsUTF8ConvertUTF8ToUTF16BE(
                                          const char *pBuf,const char *pEndBuf,
                                          unsigned short *pwDest,int wDestLen,
                                          unsigned *pNofCharsWritten,
                                          int *pstatus=0,
                                          VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                          int *pXlatError=0);
char * VSAPI vsUTF8ConvertUTF8ToUTF32BE(
                                          const char *pBuf,const char *pEndBuf,
                                          unsigned *pwDest,int wDestLen,
                                          unsigned *pNofCharsWritten,
                                          int *pstatus=0,
                                          VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                          int *pXlatError=0);
void VSAPI vsUTF8Upcase(char *p,int buflen);
void VSAPI vsUTF8Lowcase(char *p,int buflen);
    
char * VSAPI vsUTF8ConvertUTF8ToMultiByte(int codePage,
                                         const char *pBuf,const char *pEndBuf,
                                         char *pDest,int DestLen,
                                         unsigned *pNofBytesWritten=0,
                                         int *pstatus=0,
                                         VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                          int *pXlatError=0);
char * VSAPI vsUTF8ConvertMultiByteToUTF8(int codePage,
                                         const char *pBuf,const char *pEndBuf,
                                         char *pDest,int DestLen,
                                         unsigned *pNofBytesWritten=0,
                                         int *pstatus=0,
                                         VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                          int *pXlatError=0);
int VSAPI vsFileDetermineEncoding(int filehandle,int &encoding);
int VSAPI vsUTF8FileRead(
   int filehandle,void *pbuf,int bufsize,int encoding,
   int readFirstBuffer,
   int *pXlatError=0);
int VSAPI vsGetACP();
char * VSAPI vsUTF8CharNext(const char *pBuf,const char *pEndBuf);

char * VSAPI vsUTF8CharReadPrev(const char *pLine,const char *pCurrent, unsigned &uch);
char * VSAPI vsUTF8CharPrev(const char *pLine,const char *pCurrent);

char * VSAPI vsMultiByteToUTF8(const char *pBuf,int BufLen=-1,int *pDestLen=0,int i=0,int codePage=VSCP_ACTIVE_CODEPAGE);
char * VSAPI vsUTF8ToMultiByte(const char *pBuf,int BufLen=-1,int *pDestLen=0,int i=0,int codePage=VSCP_ACTIVE_CODEPAGE);
unsigned short * VSAPI vsUTF8ToUTF16(const char *pBuf,int BufLen=-1,int *pDestLen=0,int i=0);
char * VSAPI vsUTF16ToUTF8(const unsigned short *pBuf,int BufLen=-1,int *pDestLen=0,int i=0);
unsigned * VSAPI vsUTF8ToUTF32(const char *pBuf,int BufLen=-1,int *pDestLen=0,int i=0);
unsigned short * VSAPI vsMultiByteToUTF16(const char *pBuf,int BufLen,int *pDestLen=0,int i=0,int codePage=0);
char * VSAPI vsUTF16ToMultiByte(const unsigned short *pBuf,int BufLen=-1,int *pDestLen=0,int i=0,int codePage=0);
//int VSAPI vsUTF8BufXlatRequired(int wid);
int VSAPI vsIsCodePageAvailable(int codePage);
int VSAPI vsIsCodePage(int encoding);
//int VSAPI vsUTF8UTF32CharMaybeTrailChar(unsigned uch);
char * VSAPI vsUTF8CharBegin(const char *pBuf,int BufLen,
                             const char *pCurrent,
                             int *pCharLen=0,int beginComposite=1);
char * VSAPI vsUTF8CharBegin2(const char *pBuf,int BufLen,const char *pCurrent);
char * VSAPI vsUpcase(char *pString,int StringLen= -1,int utf8= -1);
char * VSAPI vsLowcase(char *pString,int StringLen= -1,int utf8= -1);
unsigned short * VSAPI vsUTF16CharRead(const unsigned short *pwBuf,const unsigned short *pwEndBuf,unsigned &uch,
                            VSUTF8_FILEINFO2 *pfile=0,
                            int (VSAPI *pfnRead)(VSUTF8_FILEINFO2 *pfile,const unsigned short *pCurrentPos)=0);
unsigned short * VSAPI vsUTF16CharNext(const unsigned short *pCurrent,const unsigned short *pEndBuf);
unsigned short * VSAPI vsUTF16CharReadPrev(const unsigned short *pLine,const unsigned short *pCurrent, unsigned &uch);
unsigned short * VSAPI vsUTF16CharPrev(const unsigned short *pLine,const unsigned short *pCurrent);
int VSAPI vsUTF8IsAlpha(const char *p,const char *pend,int *plen);
int VSAPI vsUTF8IsUpper(const char *p,const char *pend,int *plen);
int VSAPI vsUTF8IsLower(const char *p,const char *pend,int *plen);


char * VSAPI vsMultiByteConvertMultiByteToUTF16LE(int codePage,
                                       const char *pBuf,const char *pEndBuf,
                                       unsigned short *pwDest,int wDestLen,
                                       unsigned *pNofCharsWritten=0,
                                       int *pstatus=0,
                                       VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                                  int *pXlatError=0);
char * VSAPI vsMultiByteConvertMultiByteToUTF16BE(int codePage,
                                       const char *pBuf,const char *pEndBuf,
                                       unsigned short *pwDest,int wDestLen,
                                       unsigned *pNofCharsWritten=0,
                                       int *pstatus=0,
                                       VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                       int *pXlatError=0);
char * VSAPI vsMultiByteConvertMultiByteToUTF32BE(int codePage,
                                       const char *pBuf,const char *pEndBuf,
                                       unsigned *pwDest,int wDestLen,
                                       unsigned *pNofCharsWritten=0,
                                       int *pstatus=0,
                                       VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                       int *pXlatError=0);
char * VSAPI vsMultiByteConvertMultiByteToUTF32LE(int codePage,
                                       const char *pBuf,const char *pEndBuf,
                                       unsigned *pwDest,int wDestLen,
                                       unsigned *pNofCharsWritten=0,
                                       int *pstatus=0,
                                       VSUTF8_FILEINFO1 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
                                       int *pXlatError=0);
#if BIGENDIAN
   #define vsMultiByteConvertUTF16ToMultiByte vsMultiByteConvertUTF16BEToMultiByte
#else
   #define vsMultiByteConvertUTF16ToMultiByte vsMultiByteConvertUTF16LEToMultiByte
#endif
char * VSAPI vsMultiByteConvertUTF16ToMultiByte(
   int codePage,
   const unsigned short *pBuf,const unsigned short *pEndBuf,
   char *pDest,int destLen,
   unsigned *pNofBytesWritten=0,
   int *pstatus=0,
   VSUTF8_FILEINFO2 *pfile=0,int (VSAPI *pfnRead)(VSUTF8_FILEINFO2 *pfile,const unsigned short *pCurrentPos)=0,
   int *pXlatError=0);
char * VSAPI vsMultiByteFillBuf(
   int destEncoding,
   int codePage,
   int writeFirstBuffer,
   void *pDest,int DestLen,
   const char *pSrc,const char *pSrcEnd,
   unsigned *pNofBytesWritten=0,int *pstatus=0,
   VSUTF8_FILEINFO1 *pfile=0,
   int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
   int *pXlatError=0
   );
char * VSAPI vsUTF8FillBuf(
   int encoding,
   int writeFirstBuffer,
   void *pDest,int DestLen,
   const char *pSrc,const char *pSrcEnd,
   unsigned *pNofBytesWritten=0,int *pstatus=0,
   VSUTF8_FILEINFO1 *pfile=0,
   int (VSAPI *pfnRead)(VSUTF8_FILEINFO1 *pfile,const char *pCurrentPos)=0,
   int *pXlatError=0
   );

int VSAPI vsUTF8PositionToUTF16(char *pBuf,int BufLen,int index);
int VSAPI vsUTF8PositionToUTF32(char *pBuf,int BufLen,int index);
void VSAPI vsUTF16SafeCpy(unsigned short *pszDest,unsigned short *pszSrc,int DestLen);
int VSAPI vsUTF8();

// For Visual SlickEdit use only.
unsigned VSAPI vsUTF32ToUpper(unsigned u);
unsigned VSAPI vsUTF32ToLower(unsigned u);
char * VSAPI vsUTF8CharName(unsigned u);
EXTERN_C
int VSAPI vsUTF8ReadEntireFile(int filehandle,int encoding,
                               char *&pszBuf,int &BufLen,
                               int reuseCurrentPointer=0,
                               int *pXlatError=0);

int VSAPI vsUTF8StrCmp(const char *p1,const char *p2,int len1=-1,int len2=-1);
int VSAPI vsUTF8StrICmp(const char *p1, const char *p2,int len1=-1,int len2=-1);

void VSAPI vsEBCDICToASCII(const char *pSrcBuf,char *pDestBuf,int SrcBufLen=-1);
void VSAPI vsASCIIToEBCDIC(const char *pSrcBuf,char *pDestBuf,int SrcBufLen=-1);
/**
 * Case insensitive compare.  Characters are compared
 * by character value and not using any Unicode
 * standard.
 * 
 * @param pBuf1   Pointer to UTF-8 buffer 1
 * @param pBuf2   Pointer to UTF-8 buffer 2
 * @param len     Number of bytes to compare
 * @return <PRE>
 * 0     Strings are equal
 * >0    pBuf1>pBuf2
 * <0    pBuf1<pBuf2
 * </PRE>
 */
VSSTATIC inline int vsUTF8MemICmp(const char *pBuf1,const char *pBuf2,int len)
{
   const char *pBufEnd1=pBuf1+len;
   const char *pBufEnd2=pBuf2+len;
   for (;;) {
      if (pBuf1>=pBufEnd1) {
         return(0);
      }
      unsigned uch1;
      unsigned uch2;
      if ((unsigned char )*pBuf1<=0x7f) {
         uch1=(unsigned char)*pBuf1++;
         if ((unsigned char )*pBuf2<=0x7f) {
            uch2=(unsigned char)*pBuf2++;
         } else {
            return(-1);
         }
      } else {
         pBuf1=vsUTF8CharRead2(pBuf1,pBufEnd1,uch1);
         if ((unsigned char )*pBuf2<=0x7f) {
            return(1);
         } else {
            pBuf2=vsUTF8CharRead2(pBuf2,pBufEnd2,uch2);
         }
      }
      int diff=vsUTF32ToLower(uch1)-vsUTF32ToLower(uch2);
      if (diff) {
         return(diff);
      }
   }
   return(0);
}
/**
 * Case insensitive compare.  Characters are compared
 * by character value and not using any Unicode
 * standard.
 * 
 * @param pBuf1   Pointer to UTF-8 buffer 1
 * @param pBuf2   Pointer to UTF-8 buffer 2
 * @param BufLen1 Number of bytes in buffer 1.  Use -1 if pBuf1
 *                is a NULL terminated string.
 * @param BufLen2 Number of bytes in buffer 2.  Use -1 if pBuf2
 *                is a NULL terminated string.
 * @return <PRE>
 * 0     Strings are equal
 * >0    pBuf1>pBuf2
 * <0    pBuf1<pBuf2
 * </PRE>
 */
VSSTATIC inline int vsUTF8StrICmpQuick(const char *pBuf1,const char *pBuf2,int BufLen1=-1,int BufLen2=-1)
{
   const char *pBufEnd1=pBuf1+((BufLen1<0)?strlen(pBuf1):BufLen1);
   const char *pBufEnd2=pBuf2+((BufLen2<0)?strlen(pBuf2):BufLen2);
   for (;;) {
      if (pBuf1>=pBufEnd1) {
         return((pBuf2>=pBufEnd2)?0:-1);
      }
      if (pBuf2>=pBufEnd2) {
         return(1);
      }
      unsigned uch1;
      unsigned uch2;
      if ((unsigned char )*pBuf1<=0x7f) {
         uch1=*pBuf1++;
         if ((unsigned char )*pBuf2<=0x7f) {
            uch2=*pBuf2++;
         } else {
            return(-1);
         }
      } else {
         pBuf1=vsUTF8CharRead2(pBuf1,pBufEnd1,uch1);
         if ((unsigned char )*pBuf2<=0x7f) {
            return(1);
         } else {
            pBuf2=vsUTF8CharRead2(pBuf2,pBufEnd2,uch2);
         }
      }
      int diff=vsUTF32ToLower(uch1)-vsUTF32ToLower(uch2);
      if (diff) {
         return(diff);
      }
   }
   return(0);
}
/**
 * Case sensitive compare.  Characters are compared
 * by character value and not using any Unicode
 * standard.
 * 
 * @param pBuf1   Pointer to UTF-8 buffer 1
 * @param pBuf2   Pointer to UTF-8 buffer 2
 * @param BufLen1 Number of bytes in buffer 1.  Use -1 if pBuf1
 *                is a NULL terminated string.
 * @param BufLen2 Number of bytes in buffer 2.  Use -1 if pBuf2
 *                is a NULL terminated string.
 * @return <PRE>
 * 0     Strings are equal
 * >0    pBuf1>pBuf2
 * <0    pBuf1<pBuf2
 * </PRE>
 */
VSSTATIC inline int vsUTF8StrCmpQuick(const char *pBuf1,const char *pBuf2,int BufLen1,int BufLen2)
{
   const char *pBufEnd1=pBuf1+((BufLen1<0)?strlen(pBuf1):BufLen1);
   const char *pBufEnd2=pBuf2+((BufLen2<0)?strlen(pBuf2):BufLen2);
   for (;;) {
      if (pBuf1>=pBufEnd1) {
         return((pBuf2>=pBufEnd2)?0:-1);
      }
      if (pBuf2>=pBufEnd2) {
         return(1);
      }
      if (*pBuf1!=*pBuf2) {
         return((unsigned char)*pBuf1-(unsigned char)*pBuf2);
      }
      ++pBuf1;++pBuf2;
   }
   return(0);
}
int VSAPI vsUTF8GetOpenEncodingTable(OPENENCODINGTAB * & table, unsigned int & entryCount);
int VSAPI vsUTF8InitCodePageMaps(const char * vsRootDir);

int VSAPI vsUTF8IsInitialized();
EXTERN_C_END
#endif

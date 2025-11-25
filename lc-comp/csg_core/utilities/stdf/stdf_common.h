#ifndef _STDF_COMMON_H_INCLUDED
#define _STDF_COMMON_H_INCLUDED


/*----------------------------------------------------------------------
 *  Copyright (C) 1994-1995 Credence Systems Corporation.
 *  Copyright (C) 2013 LTX-Credence Corporation.
 *  All rights reserved.
 *
 *  Modified by Andrew Gilligan, 6 Sept. 1999, converted to C++ classes
 *  for the kalos datalogging sub-system.
 *
 *  This file was converted from "stdf_extend.h"
 *
 *----------------------------------------------------------------------
 */
#include <string>
#include <vector>
#include <ostream>
#include <fcntl.h>
#include "endian_convert.h"
#include "stdf_defs.h"
#include <cstdint>

typedef char            Cx1;
typedef unsigned char   Bx1;
typedef uint8_t         Ux1;
typedef uint16_t        Ux2;
typedef uint32_t        Ux4;

typedef int8_t          Ix1;
typedef int16_t         Ix2;
typedef int32_t         Ix4;

typedef float           Rx4;
typedef double          Rx8;

typedef unsigned char   Nx1; // Nibble data, unfinished niibles to be on BYTE boundary


#define CnShow(a, b)       _CnShow(a, #b, b)
#define Cx1Show(a, b)      _Cx1Show(a, #b, b)
#define Ux1Show(a, b)      _Ux1Show(a, #b, b)
#define Bx1Show(a, b)      _Bx1Show(a, #b, b)
#define Ix1Show(a, b)      _Ix1Show(a, #b, b)
#define Nx1Show(a, b)      _Nx1Show(a, #b, b)
#define Ux2Show(a, b)      _Ux2Show(a, #b, b)
#define Ix2Show(a, b)      _Ix2Show(a, #b, b)
#define Ux4Show(a, b)      _Ux4Show(a, #b, b)
#define Ux4TimeShow(a, b)  _Ux4TimeShow(a, #b, b)
#define Ix4Show(a, b)      _Ix4Show(a, #b, b)
#define Rx4Show(a, b)      _Rx4Show(a, #b, b)
#define Rx8Show(a, b)      _Rx8Show(a, #b, b)
#define showFlags(a, b)    _showFlags(a, #b, b)

#define Ux1VecShow(a, b)   _Ux1VecShow(a, #b, b)
#define Ux2VecShow(a, b)   _Ux2VecShow(a, #b, b)
#define Nx1VecShow(a, b)   _Nx1VecShow(a, #b, b)
#define Rx4VecShow(a, b)   _Rx4VecShow(a, #b, b)
#define CnVecShow(a, b)    _CnVecShow(a, #b, b)


#ifdef STDF_USE_FDS
#define STDF_USE_FD_IN
#define STDF_USE_FD_OUT
#endif

#ifdef STDF_USE_FD_IN
#define STDF_INSTREAM int
#else
#define STDF_INSTREAM std::istream &
#endif

#ifdef STDF_USE_FD_OUT
#define STDF_OUTSTREAM int
#else
#define STDF_OUTSTREAM std::ostream &
#endif



/*
 * Base level class for all records.
 */

class CstdfOptions {
private:
    bool m_isBinary;
    CendianConvert m_eConv;
public:
    CstdfOptions() : m_isBinary(false) {}
    CstdfOptions(bool isBinary) : m_isBinary(isBinary) {}


	CstdfOptions &optRef(void) { return *this; }
	CstdfOptions *optPtr(void) { return this; }

    bool   isBinary(void) { return m_isBinary; }
    inline CendianConvert& convert(void) { return m_eConv; }

	const std::string& stdf_time_str(Ux4 tval, std::string& inStr, const std::string& timeFormat = "%b %d %Y %H:%M:%S") {
		char y2k_time[256];
		inStr = "";

		strftime(y2k_time, 255, timeFormat.c_str(), localtime(((time_t *)&tval)));

		inStr = y2k_time;
        return inStr;
    }

   
	bool get_scale_val(double value, Rx4& out_val, Ix1& out_scale)
{
  int exp;
  double sign, mantissa, exponent;


  /* normalize and determine exponent */
  exponent = 1.0; exp = 0;
  if (value == 0.0)
  { /*  zero */
          out_val = (Rx4)value;
          out_scale = 0;
          return true;
  }

 /* normalize in engineering notation */

  /* determine and save sign - use to get absolute values later */
  value < 0.0 ? sign = -1 : sign = 1.0;

  while ((((mantissa = (sign * exponent * value))) <= 1.0) && exp < 15 )
    {
      exponent = exponent * 1.0e+3;
      exp += 3;
    }
  while ((((mantissa = (sign * exponent * value))) >= 1000.0) && exp > -9 )
    {
      exponent = exponent * 1.0e-3;
      exp -= 3;
    }

  out_val   = (Rx4)(mantissa * sign);
  out_scale = exp;

  return true;
}


};

class rec_header : public CstdfOptions {
private:
	std::string m_id;        // Not Part of the Record, stored for Data display.
  Ux2         rec_len;        // Bytes of data following header
  Ux1         rec_typ;        // Record type
  Ux1         rec_sub;        // Record sub type
        bool m_goodStream;

  protected:
    void set_header(Ux2 len, Ux1 type, Ux1 sub) {
		m_id = "";
        rec_len = len;
        rec_typ = type;
        rec_sub = sub;
    }

	inline const std::string& id(const std::string& s) { m_id = s; return m_id;}
	inline const std::string& id(void) { return m_id;}

	inline Ux2 set_len(Ux2 len)     { rec_len = len;  return rec_len;  }
    inline Ux1 set_type(Ux1 type)   { rec_typ = type; return rec_typ;  }
    inline Ux1 set_sub(Ux1 sub)     { rec_sub = sub;  return rec_sub;  }

    rec_header& record_header(void) { return (*this); }

  public:
    rec_header() {
        rec_len = 0; rec_typ = 0; rec_sub = 0;
        m_goodStream = true;
    }

	rec_header(rec_header& rh) : CstdfOptions(rh.optRef()) {
        rec_len = rh.rec_len; rec_typ = rh.rec_typ; rec_sub = rh.rec_sub;
        m_goodStream = rh.m_goodStream;
    }

    rec_header(CstdfOptions &sopts) : CstdfOptions(sopts) {
        rec_len = 0; rec_typ = 0; rec_sub = 0;
        m_goodStream = true;
    }
    virtual ~rec_header() {}

    inline Ux2 len(void)        { return rec_len;  }
    inline Ux1 type(void)       { return rec_typ;  }
    inline Ux1 sub(void)        { return rec_sub;  }
    inline bool good(void)      { return m_goodStream; }

	inline unsigned int record(void)    const    { return REC_GEN_MASK(rec_typ, rec_sub);  }

	int rec_delta(std::string& dest, const std::string& src) {
		size_t bLen = dest.length();
		size_t eLen = dest.length();
		if (bLen > 255) bLen = 255;
		if (eLen > 255) eLen = 255;
		dest = src;
		int delta = (int)eLen - (int)bLen; // Rec delta, difference in two string lenghts.
		rec_len += delta;
		return delta;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		Ux2Write(stream, rec_len);
		Ux1Write(stream, rec_typ);
		Ux1Write(stream, rec_sub);
		return stream;
	}

	std::ostream& show(std::ostream &stream, const std::string& id) {
		m_id = id;
		return show(stream);
	}

	std::ostream& show(std::ostream &stream) {
		stream << std::endl;
		stream << "REC_LEN (" << (unsigned int)rec_len << ")\t";
		stream << "REC_TYP (" << (unsigned int)rec_typ << ")\t";
		stream << "REC_SUB (" << (unsigned int)rec_sub << ")";
        stream << std::endl;
        return stream;
    }

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		rec_len = rec_typ = rec_sub = 0;
        unsigned int rdCnt = 0;
        _rawRead(stream, (char *)&(rec_len), 2, rdCnt);
        _rawRead(stream, (char *)&(rec_typ), 1, rdCnt);
        _rawRead(stream, (char *)&(rec_sub), 1, rdCnt);

        if (!rec_typ) { // Only two have type zero, FAR & ATR
                      // FAR is fixed length, so we can check for conversion
                      // requirement.
            if (rec_sub == 10) { // FAR has fixed length of 2
                if (rec_len != 2) convert().set_endian_convert(true);
                else convert().set_endian_convert(false);
            }

        }

        convert().eConv(rec_len);

        return stream;
	}

        inline STDF_OUTSTREAM rawWrite(STDF_OUTSTREAM stream, const char *data, unsigned int len) {
            stream.write(data, len);
            return stream;
        }

	STDF_OUTSTREAM CnWrite(STDF_OUTSTREAM stream, const std::string& str) {
		int len = (str.length() < 255 ?  (int) str.length() : 255);
		int Ux1_len = (Ux1) len;
		
		rawWrite(stream, (char *)&Ux1_len, sizeof(Ux1));
		rawWrite(stream, (char *)str.substr(0, len).c_str(), len);
		
		return stream;
	}

	STDF_OUTSTREAM Cx1Write(STDF_OUTSTREAM stream, Cx1 c) {
		rawWrite(stream, &c, 1);
		return stream;
	}

	STDF_OUTSTREAM Ux1Write(STDF_OUTSTREAM stream, Ux1 c) {
		rawWrite(stream, (char *)&(c), 1);
		return stream;
	}

	STDF_OUTSTREAM Bx1Write(STDF_OUTSTREAM stream, Bx1 c) {
		rawWrite(stream, (char *)&(c), 1);
		return stream;
	}

	STDF_OUTSTREAM Ix1Write(STDF_OUTSTREAM stream, Ix1 c) {
		rawWrite(stream, (char *)&(c), 1);
		return stream;
	}

	STDF_OUTSTREAM Nx1Write(STDF_OUTSTREAM stream, Nx1 c) {
		rawWrite(stream, (char *)&(c), 1);
		return stream;
	}

	STDF_OUTSTREAM Ux2Write(STDF_OUTSTREAM stream, Ux2 c) {
		rawWrite(stream, (char *)&(c), 2);
		return stream;
	}


	STDF_OUTSTREAM Ix2Write(STDF_OUTSTREAM stream, Ix2 c) {
		rawWrite(stream, (char *)&(c), 2);
		return stream;
	}

	STDF_OUTSTREAM Ux4Write(STDF_OUTSTREAM stream, Ux4 c) {
		rawWrite(stream, (char *)&(c), 4);
		return stream;
	}

	STDF_OUTSTREAM Ix4Write(STDF_OUTSTREAM stream, Ix4 c) {
		rawWrite(stream, (char *)&(c), 4);
		return stream;
	}

	STDF_OUTSTREAM Rx4Write(STDF_OUTSTREAM stream, Rx4 c) {
		rawWrite(stream, (char *)&(c), 4);
		return stream;
	}

	STDF_OUTSTREAM Rx8Write(STDF_OUTSTREAM stream, Rx8 c) {
		rawWrite(stream, (char *)&(c), 8);
		return stream;
	}


	STDF_OUTSTREAM CnWrite(STDF_OUTSTREAM stream, std::vector<std::string>& v) {
		size_t idx = 0;
		for (idx = 0; idx < v.size(); idx++) {
		    int len = (v[idx].length() < 255 ?  (int) v[idx].length() : 255);
		    int Ux1_len = (Ux1) len;
		
		    rawWrite(stream, (char *)&Ux1_len, sizeof(Ux1));
		    rawWrite(stream, (char *)v[idx].substr(0, len).c_str(), len);
		}
		
		return stream;
	}

	STDF_OUTSTREAM Ux1VecWrite(STDF_OUTSTREAM stream, std::vector<Ux1>& v, bool writeLen = false) {
		Ux2 len = (Ux2) v.size();
		if (writeLen) rawWrite(stream, (char *)&(len), 2);
		rawWrite(stream, (char *)&(v[0]), sizeof(Ux1)*len);

		return stream;
	}

	STDF_OUTSTREAM Nx1VecWrite(STDF_OUTSTREAM stream, std::vector<Nx1>& v, bool writeLen = false) {
		Ux2 len = (Ux2) v.size();
		if (writeLen) rawWrite(stream, (char *)&(len), 2);
                Ux2 idx = 0;
                do {
                   Ux1 n = 0;
                   n |= (v[idx] & 0x0F);
                   idx++;
                   if (idx < len) {
                       idx++;
                       n |= ((v[idx] << 4) & 0xF0);
                   }
		   rawWrite(stream, (char *)&(n), 1);
                } while (idx < len);

		return stream;
	}

	STDF_OUTSTREAM Ux2VecWrite(STDF_OUTSTREAM stream, std::vector<Ux2>& v, bool writeLen = false) {
		Ux2 len = (Ux2) v.size();
		if (writeLen) rawWrite(stream, (char *)&(len), 2);
		rawWrite(stream, (char *)&(v[0]), sizeof(Ux2)*len);

		return stream;
	}

	STDF_OUTSTREAM Rx4VecWrite(STDF_OUTSTREAM stream, std::vector<Rx4>& v, bool writeLen = false) {
		Ux2 len = (Ux2) v.size();
		if (writeLen) rawWrite(stream, (char *)&(len), 2);
		rawWrite(stream, (char *)&(v[0]), sizeof(Rx4)*len);

		return stream;
	}

	STDF_OUTSTREAM CnVecWrite(STDF_OUTSTREAM stream, std::vector<std::string>& v, bool writeLen = false) {
                Ux2 len = (Ux2) v.size();
		if (writeLen) rawWrite(stream, (char *)&(len), 2);
		if (v.size()) {
			for (size_t idx = 0; idx < v.size(); idx++) CnWrite(stream, v[idx]);
		}

		return stream;
	}


	std::ostream& showMember(std::ostream& stream, const std::string &member, const std::string& assignment = "=", int mode = 0) {
		stream << m_id << ".";
		stream.width(12);
		stream.flags(std::ios::left);
		if (member.substr(0, 2).compare("m_") == 0) stream << member.substr(2);
		else                                        stream << member;
		stream << assignment << " ";
		return stream;
	}

	std::ostream& _CnShow(std::ostream &stream, const std::string &member, std::string& s) {
		showMember(stream, member);
		size_t len = (s.length() < 255 ?  s.length() : 255);
		stream << s.substr(0, len) << std::endl;
		return stream;
	}

	std::ostream& _Cx1Show(std::ostream &stream, const std::string &member, Cx1 c) {
		showMember(stream, member);
		stream << "'" << c << "'" << std::endl;
		return stream;
	}

	std::ostream& _Ux1Show(std::ostream &stream, const std::string &member, Ux1 c) {
		showMember(stream, member);
		stream << (unsigned int) c << std::endl;

		return stream;
	}

	std::ostream& _Bx1Show(std::ostream &stream, const std::string &member, Bx1 c) {
		showMember(stream, member);
		stream.flags(std::ios::right | std::ios::hex | std::ios::showbase);
		stream << (unsigned int) c;
		stream.flags(std::ios::dec);
		stream << std::endl;

		return stream;
	}

	std::ostream& _Ix1Show(std::ostream &stream, const std::string &member, Ix1 c) {
		showMember(stream, member);
		stream << (int) c << std::endl;

		return stream;
	}

	std::ostream& _Nx1Show(std::ostream &stream, const std::string &member, Nx1 c) {
		return _Bx1Show(stream, member, c);
	}

	std::ostream& _Ux2Show(std::ostream &stream, const std::string &member, Ux2 c) {
		showMember(stream, member);
		stream << (unsigned int) c << std::endl;

		return stream;
	}

	std::ostream& _Ix2Show(std::ostream &stream, const std::string &member, Ix2 c) {
		showMember(stream, member);
		stream << (int) c << std::endl;

		return stream;
	}

	std::ostream& _Ux4Show(std::ostream &stream, const std::string &member, Ux4 c) {
		showMember(stream, member);
		stream << (unsigned int) c << std::endl;

		return stream;
	}

	std::ostream& _Ux4TimeShow(std::ostream &stream, const std::string &member, Ux4 c) {
		showMember(stream, member);
		std::string strBuf("");
		stream << (unsigned int) c << "\t" << stdf_time_str(c, strBuf) << std::endl;

		return stream;
	}

	std::ostream& _Ix4Show(std::ostream &stream, const std::string &member, Ix4 c) {
		showMember(stream, member);
		stream << (int) c << std::endl;

		return stream;
	}

	std::ostream& _Rx4Show(std::ostream &stream, const std::string &member, Rx4 c) {
		showMember(stream, member);
		stream << (float) c << std::endl;

		return stream;
	}

	std::ostream& _Rx8Show(std::ostream &stream, const std::string &member, Rx8 c) {
		showMember(stream, member);
		stream << (double) c << std::endl;

		return stream;
	}


	std::ostream& _showFlags(std::ostream& stream, const std::string &member, Ux1 flags) {
		return _Bx1Show(stream, member, flags);
	}

	std::ostream& _CnVecShow(std::ostream &stream, const std::string &member, std::vector<std::string>& v) {
		showMember(stream, member);
		stream << (unsigned int) v.size() << std::endl;
		unsigned int idx = 0;
		for (idx = 0; idx < v.size(); idx++) {
		    stream.width(10);
		    stream.flags(std::ios::right);
			stream << idx << " = ";
		    stream.flags(std::ios::left);
		    size_t len = (v[idx].length() < 255 ?  v[idx].length() : 255);
		    stream << v[idx].substr(0, len) << std::endl;
		}

		return stream;
	}

	std::ostream& _Ux1VecShow(std::ostream &stream, const std::string &member, std::vector<Ux1>& v) {
		showMember(stream, member);
		stream << (unsigned int) v.size() << std::endl;
		unsigned int idx = 0;
		for (idx = 0; idx < v.size(); idx++) {
		    stream.width(10);
		    stream.flags(std::ios::right);
			stream << idx << " = ";
		    stream.flags(std::ios::left);
			stream << (unsigned int) v[idx] << std::endl;;
		}

		return stream;
	}

	std::ostream& _Ux2VecShow(std::ostream &stream, const std::string &member, std::vector<Ux2>& v) {
		showMember(stream, member);
		stream << (unsigned int) v.size() << std::endl;
		unsigned int idx = 0;
		for (idx = 0; idx < v.size(); idx++) {
		    stream.width(10);
		    stream.flags(std::ios::right);
			stream << idx << " = ";
		    stream.flags(std::ios::left);
			stream << (unsigned int) v[idx] << std::endl;;
		}

		return stream;
	}

	std::ostream& _Nx1VecShow(std::ostream &stream, const std::string &member, std::vector<Nx1>& v) {
		showMember(stream, member);
		stream << (unsigned int) v.size() << std::endl;
		unsigned int idx = 0;
		for (idx = 0; idx < v.size(); idx++) {
		    stream.width(10);
			stream.flags(std::ios::right);
			stream << idx << " = ";
		    stream.flags(std::ios::left | std::ios::hex | std::ios::showbase);
			stream << v[idx] << std::endl;;
		    stream.flags(std::ios::dec);
		}

		return stream;
	}

	std::ostream& _Rx4VecShow(std::ostream &stream, const std::string &member, std::vector<Rx4>& v) {
		showMember(stream, member);
		stream << (unsigned int) v.size() << std::endl;
		unsigned int idx = 0;
		for (idx = 0; idx < v.size(); idx++) {
		    stream.width(10);
		    stream.flags(std::ios::right);
			stream << idx << " = ";
		    stream.flags(std::ios::left);
			stream << v[idx] << std::endl;;
		}

		return stream;
	}


	inline STDF_INSTREAM flush(STDF_INSTREAM stream) {
#ifdef STDF_USE_FD_IN
            int flgs = 0;
            if ((flgs = fcntl(stream, F_GETFL, 0)) < 0) return stream;
            flgs |= O_NONBLOCK;
            
            if (fcntl(stream, F_SETFL, flgs) < 0) return stream;

            unsigned int blkSize = 4096;
            char buffer[blkSize];

            while (::read(stream, buffer, blkSize) > 0) {}

            flgs &= ~O_NONBLOCK;

            fcntl(stream, F_SETFL, flgs);
#else
#endif
            
            return stream;
        }

private:

	inline STDF_INSTREAM _rawRead(STDF_INSTREAM stream, char *c, int rdLen, unsigned int &rdCnt) {
        rdCnt = 0;
        int thisRead = 0;
        m_goodStream = true;
        do {
#ifdef STDF_USE_FD_IN
            thisRead = ::read(stream, c+rdCnt, rdLen); // stream is now a file pointer
            if (thisRead < 1) {
                if (EINTR != errno) m_goodStream = false;
            }
            else if (thisRead > rdLen) {
                m_goodStream = false;
            }
            else rdCnt += thisRead;
#else
		    stream.read(c+rdCnt, rdLen);
            thisRead = stream.gcount();
            if ((m_goodStream = stream.good())) rdCnt += thisRead;
#endif
            rdLen -= rdCnt;
        } while (m_goodStream && (rdLen > 0));
        return stream;
	}
public:

	inline STDF_INSTREAM rawRead(STDF_INSTREAM stream, char *c, unsigned int rdLen, unsigned int &hdrLen) {
        int maxRd = rec_len - hdrLen;
        if (maxRd < 1) return stream;
        if (rdLen > (unsigned int) maxRd) rdLen = (unsigned int) maxRd; // don't go beyond the record.
        if (rdLen) {
            unsigned int rdCnt = 0;
            _rawRead(stream, c, rdLen, rdCnt);
		    hdrLen+=rdCnt;
		}
        return stream;
	}

	STDF_INSTREAM CnRead(STDF_INSTREAM stream, std::string& str, unsigned int &hdrLen) {
    	str = "";
		if (hdrLen < rec_len) {
    		char t[260], c = 0;
            unsigned int len;

            memset(t, 0, sizeof(t)); // insures null termination
            rawRead(stream, &c, 1, hdrLen);
            len = (unsigned int) (c);
            if (len > 255) len = 255; // Error realy
		    if (len) rawRead(stream, t, len, hdrLen);

            str = t;
		}
    
        return stream;
    }

	STDF_INSTREAM Cx1Read(STDF_INSTREAM stream, Cx1& c, unsigned int &hdrLen) {
		return rawRead(stream, &c, 1, hdrLen);
	}

	STDF_INSTREAM Ux1Read(STDF_INSTREAM stream, Ux1& c, unsigned int &hdrLen) {
		return rawRead(stream, (char *)&(c), 1, hdrLen);
	}

	STDF_INSTREAM Bx1Read(STDF_INSTREAM stream, Bx1& c, unsigned int &hdrLen) {
		return rawRead(stream, (char *)&(c), 1, hdrLen);
	}

	STDF_INSTREAM Ix1Read(STDF_INSTREAM stream, Ix1& c, unsigned int &hdrLen) {
		return rawRead(stream, (char *)&(c), 1, hdrLen);
	}

	STDF_INSTREAM Nx1Read(STDF_INSTREAM stream, Nx1& c, unsigned int &hdrLen) {
		return rawRead(stream, (char *)&(c), 1, hdrLen);
	}

	STDF_INSTREAM Ux2Read(STDF_INSTREAM stream, Ux2& c, unsigned int &hdrLen) {
		rawRead(stream, (char *)&(c), 2, hdrLen);
		convert().eConv(c);
		return stream;
	}


	STDF_INSTREAM CnVecRead(STDF_INSTREAM stream, unsigned int nElems, std::vector<std::string>& v, unsigned int &hdrLen) {
		v.resize(nElems);
		if (nElems) {
			for (unsigned int idx = 0; idx < nElems; idx++) CnRead(stream, v[idx], hdrLen);
		}

		return stream;
	}

	STDF_INSTREAM CnVecRead(STDF_INSTREAM stream, std::vector<std::string>& v, unsigned int &hdrLen) {
		Ux2 len = 0;
		Ux2Read(stream, len, hdrLen);

		return CnVecRead(stream, len, v, hdrLen);

		return stream;
	}



	STDF_INSTREAM Ix2Read(STDF_INSTREAM stream, Ix2& c, unsigned int &hdrLen) {
		rawRead(stream, (char *)&(c), 2, hdrLen);
		convert().eConv(c);
		return stream;
	}

	STDF_INSTREAM Ux4Read(STDF_INSTREAM stream, Ux4& c, unsigned int &hdrLen) {
		rawRead(stream, (char *)&(c), 4, hdrLen);
		convert().eConv(c);
		return stream;
	}

	STDF_INSTREAM Ix4Read(STDF_INSTREAM stream, Ix4& c, unsigned int &hdrLen) {
		rawRead(stream, (char *)&(c), 4, hdrLen);
		convert().eConv(c);
		return stream;
	}

	STDF_INSTREAM Rx4Read(STDF_INSTREAM stream, Rx4& c, unsigned int &hdrLen) {
		rawRead(stream, (char *)&(c), 4, hdrLen);
		convert().eConv(c);
		return stream;
	}

	STDF_INSTREAM Rx8Read(STDF_INSTREAM stream, Rx8& c, unsigned int &hdrLen) {
		rawRead(stream, (char *)&(c), 8, hdrLen);
		convert().eConv(c);
		return stream;
	}



	STDF_INSTREAM Ux1VecRead(STDF_INSTREAM stream, unsigned int nElems, std::vector<Ux1>& v, unsigned int &hdrLen) {
		v.resize(nElems);
		if (nElems) {
		    rawRead(stream, (char *)&(v[0]), sizeof(Ux1)*nElems, hdrLen);
		}

		return stream;
	}

	STDF_INSTREAM Ux1VecRead(STDF_INSTREAM stream, std::vector<Ux1>& v, unsigned int &hdrLen) {
		Ux2 len = 0;
		Ux2Read(stream, len, hdrLen);

		return Ux1VecRead(stream, len, v, hdrLen);

		return stream;
	}

	STDF_INSTREAM Ux2VecRead(STDF_INSTREAM stream, unsigned int nElems, std::vector<Ux2>& v, unsigned int &hdrLen) {
		v.resize(nElems);
		if (nElems) {
		    rawRead(stream, (char *)&(v[0]), sizeof(Ux2)*nElems, hdrLen);
			Ux2 idx;
			for (idx = 0; idx < nElems; idx++) convert().eConv(v[idx]);
		}

		return stream;
	}

	STDF_INSTREAM Ux2VecRead(STDF_INSTREAM stream, std::vector<Ux2>& v, unsigned int &hdrLen) {
		Ux2 len = 0;
		Ux2Read(stream, len, hdrLen);

		return Ux2VecRead(stream, len, v, hdrLen);

		return stream;
	}

	STDF_INSTREAM Nx1VecRead(STDF_INSTREAM stream, unsigned int nElems, std::vector<Nx1>& v, unsigned int &hdrLen) {
		v.resize(nElems);
		if (nElems) {
                    unsigned int idx = 0;
                    do {
                        Ux1 n = 0;
		        rawRead(stream, (char *)&(n), 1, hdrLen);
                        v[idx] = (n & 0x0F);
                        idx++;
                        if (idx < nElems) {
                            v[idx] = ((n >> 4) & 0x0F);
                            idx++;
                        }
                    } while (idx < nElems);
		}

		return stream;
	}

	STDF_INSTREAM Nx1VecRead(STDF_INSTREAM stream, std::vector<Nx1>& v, unsigned int &hdrLen) {
		Ux2 len = 0;
		Ux2Read(stream, len, hdrLen);

		return Nx1VecRead(stream, len, v, hdrLen);

		return stream;
	}

	STDF_INSTREAM Rx4VecRead(STDF_INSTREAM stream, unsigned int nElems, std::vector<Rx4>& v, unsigned int &hdrLen) {
		v.resize(nElems);
		if (nElems) {
		    rawRead(stream, (char *)&(v[0]), sizeof(Rx4)*nElems, hdrLen);
			Ux2 idx;
			for (idx = 0; idx < nElems; idx++) convert().eConv(v[idx]);
		}

		return stream;
	}

	STDF_INSTREAM Rx4VecRead(STDF_INSTREAM stream, std::vector<Rx4>& v, unsigned int &hdrLen) {
		Ux2 len = 0;
		Ux2Read(stream, len, hdrLen);

		return Rx4VecRead(stream, len, v, hdrLen);

		return stream;
	}




    friend std::ostream& operator<<(std::ostream& stream, rec_header &data) {
		return data.show(stream);
	}

    STDF_INSTREAM skipRecord(STDF_INSTREAM stream) {
        static const int blockSize = 4096;
        char t[blockSize];
        int remainLen = (int) rec_len;
        unsigned int hdrRd = 0;

        while ((remainLen >0) && good()) {
            int thisRead = ((remainLen > blockSize) ? blockSize : remainLen);
            rawRead(stream, (char *)t, (unsigned int) thisRead, hdrRd);
            remainLen -= thisRead;
        }

        return stream;
    }
};

/*
 *     File Attributes Record (FAR), common to version 3 and 4 STDF.
 */

class far_data : public rec_header {
  unsigned int rl;
  unsigned int base_size;

  Ux1         m_cpu_type       ;/* Cpu type that wrote this file */
  Ux1         m_stdf_ver       ;/* Stdf version number */

  void commonInit(void) {
    m_stdf_ver = STDF4_VERSION;
    m_cpu_type = TARGET_CPU_TYPE;
    set_header((Ux2)(sizeof(m_cpu_type) + sizeof(m_stdf_ver)), REC_TYP_FAR, REC_SUB_FAR);
  }

public:

  far_data() {
	  commonInit();
  }

  far_data(CstdfOptions& sopts) : rec_header(sopts) {
	  commonInit();
  }

  far_data(int ver, rec_header& rh) : rec_header(rh) {
    commonInit();
    m_stdf_ver = ver;
  }

  far_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
	  read(stream);
  }

  far_data(int ver) {
    commonInit();
    m_stdf_ver = ver;
  }

  far_data(int ver, CstdfOptions& sopts) : rec_header(sopts) {
    commonInit();
    m_stdf_ver = ver;
  }

  Ux1 cpu_type(Ux1 t) { m_cpu_type = t; return m_cpu_type; }
  Ux1 stdf_ver(Ux1 v) { m_stdf_ver = v; return m_stdf_ver; }

  Ux1 cpu_type(void) { return m_cpu_type; }
  Ux1 stdf_ver(void) { return m_stdf_ver; }

  void read_len(unsigned int l) {rl = l;}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);
        Ux1Write(stream, m_cpu_type);
        Ux1Write(stream, m_stdf_ver);
        return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
        unsigned int readLen = 0;
		Ux1Read(stream, m_cpu_type, readLen);
		Ux1Read(stream, m_stdf_ver, readLen);
		convert().setConvert(m_cpu_type);
        return stream;
	}

	std::ostream& show(std::ostream &stream) {
		rec_header::show(stream, "Far");
		Ux1Show(stream, m_cpu_type);
		Ux1Show(stream, m_stdf_ver);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, far_data &data) {
		return data.show(stream);
    }
};

#endif  // _STDF_COMMON_H_INCLUDED


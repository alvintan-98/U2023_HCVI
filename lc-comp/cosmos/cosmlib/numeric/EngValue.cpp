/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "EngValue.h" // Assure can build standalone
#include <iostream>
#include <iomanip>

#include <math.h>
#include <cstdlib> // For compatibility with GCC 4.3 (strtod declaration)
#define TestNan(v)    isnan(v) != 0
#ifdef isfinite
#define TestFinite(v) isfinite(v) != 0
#else
#define TestFinite(v) (isnan(v) == 0 && isinf(v) == 0)
#endif

using LTXC::Cosmos::BaseEngValue;

bool BaseEngValue::isFinite() const {
	return TestFinite(_val);
}
bool BaseEngValue::isNan() const { 
	return TestNan(_val);
}
bool BaseEngValue::isInf() const {
	return !isFinite() && !isNan();
}
bool BaseEngValue::isZero() const {
	return (_val < 1e-18) && (_val > -1e-18);
}

void BaseEngValue::print(std::ostream &str) const
{ 
	// Get print width for the whole output: -xxx.yyyTC
	int pwidth(str.width());
	int usize(_unit.size());
	if (!isFinite()) {
		if (isNan()) {
			if (pwidth<4) str<<"NAN";
			else {
				pwidth -= usize;
				str<<std::setw(pwidth)<<"NAN ";
				pwidth += usize;
				pwidth -= 4;
				if (pwidth > 0) str<<std::setw(pwidth)<<" ";
			}
		}
		else if (pwidth<5) 
			str<<((_val<0)?"-Inf":"+Inf");
		else {
			pwidth -= usize;
			str<<std::setw(pwidth)<<((_val<0)?"-Inf ":"+Inf ");
			pwidth += usize;
			pwidth -= 5;
			if (pwidth > 0) str<<std::setw(pwidth)<<" ";
		}
		return;
	}
	// See how many digits to print. 
	//    Pos == total digits.
	//   Zero == no decimal point, forces 3 digits convert.
	//    Neg == digits to right of decimal point += 3digit convert
	int numdigs(str.precision());
	int cvtdigs(numdigs>3?numdigs:3);
	if (numdigs<0) 
		cvtdigs -= numdigs; // Add num factional digits.
	if (cvtdigs > 15) cvtdigs = 15;	// Limit to 15 digits.

	char cbuf[32];
	int dpos(1), spos(0);
	double tval(_val);
	if (tval < 0.0) tval = -tval; // handle negative value
	if (tval <= zeroPrecision()) { // handle zero value, anyting <= precision value is considered zero
		int i(0);
		while(i<cvtdigs) cbuf[i++] = '0';
		cbuf[i] = 0;
	}
	else 
		ecvt_r(_val, cvtdigs, &dpos, &spos, cbuf, sizeof(cbuf));

	int lftdig(3+(dpos%3));		// Numdigs to left of decimal needed.
	if (lftdig>3) lftdig-=3;	// LeftDig in range 1-3.
	int prtdig(lftdig);
	if (numdigs>prtdig) prtdig =numdigs; // Set to desired width.
	else if (numdigs<0) prtdig-=numdigs; // Add on factional digits.
	
	while(prtdig < cvtdigs) { // Round off unwanted digits from convert buffer.
		char c(cbuf[--cvtdigs]);
		cbuf[cvtdigs]=0; //eliminate rounded off digit.
		int rndi(cvtdigs);
		while((rndi>0) && (c>='5')) {
			c = (cbuf[--rndi]);
			if (c == '9')
				cbuf[rndi]='0'; // Round up and carry to next digit.
			else {
				cbuf[rndi]+=1; // Round up.
				break;			// Rounding done
			}
		}
		if (c == '9') { // Fell off end, need to shift and add '1'
			cbuf[0] = '1'; // re-adjust printed digits.
			lftdig++; // left digits and decimal buffer position increase by 1.
			dpos++;
			if (lftdig > 3) lftdig -= 3;
			prtdig = lftdig;
			if (numdigs>prtdig) prtdig =numdigs; // Set to desired width.
			else if (numdigs<0) prtdig-=numdigs; // Add on factional digits.
			while (prtdig > cvtdigs) 
				cbuf[cvtdigs++]='0'; // Increase converted digits 
			cbuf[cvtdigs]=0; // Maintain terminator.
		}
	}
	int aidx(((dpos>0)?(dpos-1):(dpos-3))/3);

	int needSpc(usize+1+spos+prtdig); // Min need space is 
	if (prtdig>lftdig) needSpc++; // Include decimal point.

	// start printout:
	if (needSpc < pwidth) str<<std::setw(pwidth-needSpc)<<" "; // Output leading spaces
	str<<std::setw(1);
	if (spos) str<<'-';
	int i(0);
	for(; i<lftdig; ++i) str<<cbuf[i];
	if (prtdig > lftdig) {
		str<<'.';		
		for(; i<prtdig; ++i) str<<cbuf[i];
	}
	if      (aidx < -6) str<<"e-"<<aidx*3;
	else if (aidx >  4) str<<"e"<<aidx*3;
	else if (aidx != 0) {
		const char *codes("afpnum kMGT");
		str<<codes[aidx+6];
	}
	str<<_unit;
	if (aidx == 0) str<<' '; // 1e0 values use same spacing as other values, but add space after type char.

	// restore default settings.
	str<<std::setw(1);
	str<<std::setprecision(6);
}

std::string BaseEngValue::str() const
{
    std::stringstream ss;
    print(ss);
    return ss.str();
}

namespace {
	char getC(const std::string &str, int idx) {
		if (idx >= (int) str.size()) return 0;
		return str[idx];
	}
}

BaseEngValue::BaseEngValue(const std::string &sval, double dflt, unsigned int *offs, const std::string &unit):
	_val(dflt), _unit(unit)
{
	unsigned int idx(0);
	if (!sval.empty()) {
		const char *cptr(sval.c_str());
		char *eptr(0);
		double pval(strtod(cptr, &eptr));
		idx = eptr - sval.c_str(); // Find num parsed characters.
		bool err(idx>sval.size());
		if (!err && (idx<sval.size())) {
			unsigned int lastIdx(idx);
			char c(0);
			while (isspace(c=getC(sval,idx++)));
			switch(c) {
			case 'P': pval *= 1e+15; c = getC(sval,lastIdx=idx++); break;
			case 'T': pval *= 1e+12; c = getC(sval,lastIdx=idx++); break;
			case 'G': pval *= 1e+9;  c = getC(sval,lastIdx=idx++); break;
			case 'M': pval *= 1e+6;  c = getC(sval,lastIdx=idx++); break;
			case 'k': pval *= 1e+3;  c = getC(sval,lastIdx=idx++); break;
			case 'm': pval *= 1e-3;  c = getC(sval,lastIdx=idx++); break;
			case 'u': pval *= 1e-6;  c = getC(sval,lastIdx=idx++); break;
			case 'n': pval *= 1e-9;  c = getC(sval,lastIdx=idx++); break;
			case 'p': pval *= 1e-12; c = getC(sval,lastIdx=idx++); break;
			case 'f': pval *= 1e-15; c = getC(sval,lastIdx=idx++); break;
			case 'a': pval *= 1e-18; c = getC(sval,lastIdx=idx++); break;
			default: break;
			}
			while(isspace(c))
				c=getC(sval,idx++);
			if (c != 0) {
				unsigned int j(0);
				while ((j<_unit.size()) && (c == _unit[j])) {
					c = getC(sval,idx++); 
					++j;
				}
				if (j == _unit.size())
					lastIdx = idx;
				else 
					c = _unit[0];
			}
			while(isspace(c))
				c=getC(sval,idx++);

			// If the string has other characters, point back to last character consumed.
			if (c != 0) idx = lastIdx;
			else --idx;			// Backup to end of string marker.
		}
		// if no offs given for parse return we must consume entire string to be valid.
		err |= (!offs && (idx < sval.size()));
		if (err) idx = 0;
		else _val = pval;
	}
	if (offs) *offs = idx;
}

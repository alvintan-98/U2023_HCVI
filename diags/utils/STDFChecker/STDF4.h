#ifndef _STDF4_H_INCLUDED

#include <fstream>

#define  REC_TYP_FILE   0
#define  REC_TYP_FAR REC_TYP_FILE
#define  REC_TYP_ATR REC_TYP_FILE
#define  REC_SUB_FAR 10
#define  REC_SUB_ATR 20

#define  REC_TYP_PART   5
#define  REC_TYP_PIR REC_TYP_PART
#define  REC_TYP_PRR REC_TYP_PART
#define  REC_SUB_PIR 10
#define  REC_SUB_PRR 20

#define  REC_TYP_EXEC   15
#define  REC_TYP_PTR REC_TYP_EXEC
#define  REC_TYP_MPR REC_TYP_EXEC
#define  REC_TYP_FTR REC_TYP_EXEC
#define  REC_SUB_PTR 10
#define  REC_SUB_MPR 15
#define  REC_SUB_FTR 20



#define  REC_GEN_MASK(x , y)	((x<<8) | y)
#define  REC_PIR		REC_GEN_MASK(REC_TYP_PIR, REC_SUB_PIR)
#define  REC_PRR		REC_GEN_MASK(REC_TYP_PRR, REC_SUB_PRR)
#define  REC_PTR		REC_GEN_MASK(REC_TYP_PTR, REC_SUB_PTR)
#define  REC_MPR		REC_GEN_MASK(REC_TYP_MPR, REC_SUB_MPR)

#define TARGET_CPU_TYPE 2
#define STDF4_VERSION   4

typedef unsigned char   Ux1;
typedef unsigned short	Ux2;
typedef unsigned long	Ux4;

typedef char            Ix1;
typedef short			Ix2;
typedef long			Ix4;

typedef float			Rx4;
typedef double			Rx8;

typedef unsigned char   Nx1; // Nibble data, unfinished niibles to be on BYTE boundary

/*----------------------------------------------------------------------
 *
 * The Bx1 class is an "unsigned char" with extra control for binary/ascii
 * input output used by STDF formating and some control for bit masking.
 *
 *----------------------------------------------------------------------
 */

 
class	Bx1 {
private:
	unsigned char c;

public:
	Bx1() {c = '\0';}
	Bx1(unsigned char ch) {c = ch;}
	Bx1(char ch) {c = (unsigned char)ch;}
	Bx1(const Bx1 &p) {c = p.c;}

	friend ostream &operator<<(ostream &stream, Bx1 &p) 
	{ stream.write((char *)&(p.c), sizeof(unsigned char)); return stream; }


//	friend ostream_withassign &operator<<(ostream_withassign &stream, Bx1 &p)
//	{ stream << hex((unsigned int)(p.c)); return stream; }

	// error C2664: 'std::basic_istream<_Elem,_Traits>::read' : cannot convert parameter 1 from 'unsigned char *' to 'char *'
	friend istream &operator>>(istream &stream, Bx1 &p)
	//{ stream.read(&(p.c), 1); return stream; }
	{ stream.read(reinterpret_cast<char*>(&(p.c)), 1); return stream; }


	Bx1 operator=(Bx1 &p)           {Bx1 t(p.c); c = p.c;   return t;}
	Bx1 operator=(char ch)          {c = (unsigned char)ch; return *this; }
	Bx1 operator=(unsigned char ch) {c = ch;                return *this; }
	Bx1 operator=(int i)            {c = (unsigned char)i;  return *this; }
	Bx1 operator=(unsigned int i)   {c = (unsigned char)i;  return *this; }

	Bx1 operator+(Bx1 &p)           {Bx1 t; t.c = c+p.c; return t; }
	Bx1 operator+(char ch)          {Bx1 t; t.c = c+(unsigned char)ch; return t; }
	Bx1 operator+(unsigned char ch) {Bx1 t; t.c = c+ch; return t; }
	friend Bx1 operator+(unsigned char ch, Bx1 &p) {Bx1 t; t.c = ch+p.c; return t;}
	friend Bx1 operator+(Bx1 &p, unsigned char ch) {Bx1 t; t.c = p.c+ch; return t;}

	Bx1 operator-(Bx1 &p) {Bx1 t; t.c = c-p.c; return t; }
	Bx1 operator-(unsigned char ch) {Bx1 t; t.c = c-ch; return t; }
	friend Bx1 operator-(unsigned char ch, Bx1 &p) {Bx1 t; t.c = ch-p.c; return t;}
	friend Bx1 operator-(Bx1 &p, unsigned char ch) {Bx1 t; t.c = p.c-ch; return t;}

	int operator==(Bx1 &p) {return (c == p.c);}
	int operator!=(Bx1 &p) {return (c != p.c);}
	int operator< (Bx1 &p) {return (c <  p.c);}
	int operator> (Bx1 &p) {return (c >  p.c);}
	int operator<=(Bx1 &p) {return (c <= p.c);}
	int operator>=(Bx1 &p) {return (c >= p.c);}

	int operator==(unsigned char ch) {return (c == ch);}
	int operator!=(unsigned char ch) {return (c != ch);}
	int operator< (unsigned char ch) {return (c <  ch);}
	int operator> (unsigned char ch) {return (c >  ch);}
	int operator<=(unsigned char ch) {return (c <= ch);}
	int operator>=(unsigned char ch) {return (c >= ch);}

	Bx1 operator&(Bx1 &p) {Bx1 t; t=c&p.c; return t;}
	Bx1 operator&(unsigned char ch) {Bx1 t; t=c&ch; return t;}
	Bx1 operator&=(Bx1 &p) {c&=p.c; return *this;}
	Bx1 operator&=(unsigned char ch) {c&=ch; return *this;}

	Bx1 operator|(Bx1 &p) {Bx1 t; t=c|p.c; return t;}
	Bx1 operator|(unsigned char ch) {Bx1 t; t=c|ch; return t;}
	Bx1 operator|=(Bx1 &p) {c|=p.c; return *this;}
	Bx1 operator|=(unsigned char ch) {c|=ch; return *this;}

	Bx1 operator^(Bx1 &p) {Bx1 t; t=c^p.c; return t;}
	Bx1 operator^(unsigned char ch) {Bx1 t; t=c^ch; return t;}
	Bx1 operator^=(Bx1 &p) {c^=p.c; return *this;}
	Bx1 operator^=(unsigned char ch) {c^=ch; return *this;}

	operator unsigned char () {return c;}
};

//
// The Cn class is a string with the first element of the class containing
// size of the string.
//

class Cn {
	Ux1       n_chars;
	char *    str;
	int       d;

public:
	Cn(char *s);
	Cn();
	Cn(const Cn &p);   // Copy constructor

	void del(void) {if (str != NULL) delete [] str; str = NULL; d = n_chars = 0; }
    ~Cn() {del();}

	friend ostream &operator<<(ostream &stream, Cn &p);
	friend istream &operator>>(istream &stream, Cn &p);

	istream & read(istream &stream);


	Cn operator=(Cn &p);
	Cn operator=(char *s);
    Cn operator=(const char *s);

	Cn operator+(Cn &p);
	Cn operator+(char *s);
	friend Cn operator+(char *s, Cn &p);

	int operator==(Cn &p) {return !strcmp(str, p.str);}
	int operator!=(Cn &p) {return strcmp(str, p.str);}
	int operator<(Cn &p)  {return strcmp(str, p.str) < 0;}
	int operator>(Cn &p)  {return strcmp(str, p.str) > 0;}
	int operator<=(Cn &p) {return strcmp(str, p.str) <= 0; }
	int operator>=(Cn &p) {return strcmp(str, p.str) >= 0; }

	int operator==(char *s) {return !strcmp(str, s); }
	int operator!=(char *s) {return strcmp(str, s);}
	int operator<(char *s)  {return strcmp(str, s) < 0;}
	int operator>(char *s)  {return strcmp(str, s) > 0;}
	int operator<=(char *s) {return strcmp(str, s) <= 0; }
	int operator>=(char *s) {return strcmp(str, s) >= 0; }

	int strsize() { return n_chars; }
	int recsize() { return ((int)n_chars + sizeof(unsigned char));}

	operator char *() {return str;}

	int delta(void) { return d; }
};


bool get_scale_val(double value, Rx4 *out_val, Ix1 *out_scale);

class rec_header {
  Ux2         rec_len;        // Bytes of data following header
  Ux1         rec_typ;        // Record type
  Ux1         rec_sub;        // Record sub type

  protected:


    void set_header(Ux2 len, Ux1 type, Ux1 sub)
            {rec_len = len; rec_typ = type; rec_sub = sub; }

    void set_len(Ux2 len)    { rec_len = len;   }
    void set_type(Ux1 type)  { rec_typ = type;  }
    void set_sub(Ux1 sub)    { rec_sub = sub;   }

	rec_header record_header(void)      { return (*this); }

  public:
	rec_header() { rec_len = 0; rec_typ = 0; rec_sub =0;}
	int rec_delta(int d)     { rec_len += d; return d; }

    Ux2 get_len(void)        { return rec_len;  }
    Ux1 get_type(void)       { return rec_typ;  }
    Ux1 get_sub(void)        { return rec_sub;  }

	friend ostream &operator<<(ostream &stream, rec_header &data);
	friend istream &operator>>(istream &stream, rec_header &p)
	//{ stream.read((char *)&(p.rec_len), 2); stream.read((char *)&(p.rec_typ), 1); stream.read(&(p.rec_sub), 1); return stream; }
	{ stream.read((char *)&(p.rec_len), 2); stream.read((char *)&(p.rec_typ), 1); stream.read((char*)&(p.rec_sub), 1); return stream; }

};

/*
 *     File Attributes Record (FAR), common to version 3 and 4 STDF.
 */

class far_data : private rec_header {
  Ux1         cpu_type       ;/* Cpu type that wrote this file */
  Ux1         stdf_ver       ;/* Stdf version number */

public:
  far_data(int ver);
  far_data();

  friend ostream &operator<<(ostream &stream, far_data &data);
  friend istream &operator>>(istream &stream, far_data &p)
	//{ stream.read(&(p.cpu_type), 1); stream.read(&(p.stdf_ver), 1); return stream; }
	{ stream.read((char*)&(p.cpu_type), 1); stream.read((char*)&(p.stdf_ver), 1); return stream; }

  Ux1 get_cpu_type() { return cpu_type; }
  Ux1 get_stdf_ver() { return stdf_ver; }

};

/*
 *     Part Information Record (PIR V4)
 */

class pir4_data : private rec_header {
  Ux1         head_num       ;/* Test head number */
  Ux1         site_num       ;/* Test site number */

public:
	pir4_data(int sn, int hn = 1);
	pir4_data();
	friend ostream &operator<<(ostream &stream, pir4_data &d) 
	{ rec_header hdr = d.record_header(); stream << hdr << d.head_num << d.site_num; return stream; }

	friend istream &operator>>(istream &stream, pir4_data &p)
	{stream.read((char*)&(p.head_num), 1); stream.read((char*)&(p.site_num), 1); return stream;}

	Ux1 get_site_num() { return site_num; }
};

/*
 *     Part Results Record (PRR V4)
 */

class prr4_data : private rec_header {
  Ux1         head_num       ;/* Test head number */
  Ux1         site_num       ;/* Test site number */
  Bx1         part_flg       ;/* Part information flag */
  Ux2         hard_bin       ;/* Hardware bin number */
  Ux2         soft_bin       ;/* Software bin number */
  Ix2         x_coord        ;/* X coordinate (wafer) */
  Ix2         y_coord        ;/* Y coordinate (wafer) */

  Ux2         num_test       ;/* Number of tests executed */
  Ux4         test_t         ;/* Elapsed test time (ms) */
  Cn          part_id        ;/* Ptr to Part identification string */
  Cn          part_txt       ;/* Ptr to Part description string */
  Bx1        *part_fix       ;/* Ptr to Part repair information array */

public:
	//prr4_data(int sn, int hb, int sb, bool pf, Ix2 x = (1<<((sizeof(Ix2)*8)-1)), Ix2 y = (1<<((sizeof(Ix2)*8)-1)));
	prr4_data(int sn, int hb, int sb, bool pf, Ix2 x = (1<<((sizeof(Ix2)*8)-1)), Ix2 y = (1<<((sizeof(Ix2)*8)-1)));

	prr4_data();
    ~prr4_data();
	friend ostream &operator<<(ostream &stream, prr4_data &d);

	friend istream &operator>>(istream &stream, prr4_data &p);

    void set_head_site(Ux1 site, Ux1 head) { site_num = site; head_num = head; }

	int tests(int t) {num_test = (Ux2)t; return t; }
	int x(int x) {x_coord = (Ix2)x; return x; }
	int y(int y) {y_coord = (Ix2)y; return y; }
	Ux4 ttime(Ux4 t) { test_t = t; return t; }
//	Ux4 ttime(unsigned long t) { test_t = (Ux4) t; return t; }
	void part_num(int n) {char str[32]; sprintf(str, "%d", n) ; part_id = str ; rec_delta(part_id.delta()); } 

};

/*
 *     Parametric Test Result Record (PTR V4)
 */

class ptr4_data : private rec_header {
  Ux4         test_num       ;/* Test number */
  Ux1         head_num       ;/* Test head number */
  Ux1         site_num       ;/* Test site number */
  Cn          test_txt       ;/* Ptr to Test description text or label string */
  Cn          alarm_id       ;/* Ptr to Name of alarm string */
  Cn          units          ;/* Ptr to Test units string */
  Cn          c_resfmt       ;/* Ptr to ANSI C result format string */
  Cn          c_llmfmt       ;/* Ptr to ANSI C result format string */
  Cn          c_hlmfmt       ;/* Ptr to ANSI C result format string */
  Bx1         test_flg       ;/* Test flags (fail */
  Bx1         parm_flg       ;/* Parametric test flags (drift */
  Rx4         result         ;/* Test result */
  Bx1         opt_flag       ;/* Optional data flag */
  Ix1         res_scal       ;/* Test results scaling exponent */
  Ix1         llm_scal       ;/* Low limit scaling exponent */
  Ix1         hlm_scal       ;/* Hi  limit scaling exponent */
  Rx4         lo_limit       ;/* Low test limit value */
  Rx4         hi_limit       ;/* Hi  test limit value */
  Rx4         lo_spec        ;/* Low specification limit value */
  Rx4         hi_spec        ;/* Hi  specification limit value */


public:
	ptr4_data(int tnum, int site=1);
	ptr4_data();
	friend ostream &operator<<(ostream &stream, ptr4_data &d);

	friend istream &operator>>(istream &stream, ptr4_data &p);
	char *set_test_txt(char *s) {test_txt=s; rec_delta(test_txt.delta()); return s;}
	char *set_units(char *s) {units=s; rec_delta(units.delta()); return s;}

    void set_head_site(Ux1 site, Ux1 head) { site_num = site; head_num = head; }
	void pass(bool pass)  { test_flg &= 0x05; if (!pass) test_flg |= 0x80; } 
    void lolim(double v)  { opt_flag &= 0xAF; float x; get_scale_val(v, &x, &llm_scal); lo_limit = (float)v;}
    void hilim(double v)  { opt_flag &= 0x5F; float x; get_scale_val(v, &x, &hlm_scal); hi_limit = (float)v;}
    void res(double v)    { test_flg &= 0xC0; opt_flag &= 0xFE ; float x; get_scale_val(v, &x,   &res_scal); result = (float)v;}

	Ux4 get_test_num() { return test_num; }
	Ux1 get_site_num() { return site_num; }
	Cn  get_test_txt() { return test_txt; }
	Rx4 get_lo_limit() { return lo_limit; }
	Rx4 get_hi_limit() { return hi_limit; }
};

/*
 *     Multiple-Result Parametric Record (MPR V4)
 */

class mpr4_data : private rec_header {
  Ux4         test_num       ;/* Test number */
  Ux1         head_num       ;/* Test head number */
  Ux1         site_num       ;/* Test site number */
  Bx1         test_flg       ;/* Test flags (fail */
  Bx1         parm_flg       ;/* Parametric test flags (drift */
  Ux2         rtn_icnt       ;/* Count of PMR indices */
  Ux2         rslt_cnt       ;/* Count of returned results */
  Nx1        *rtn_stat       ;/* Ptr to Array of returned states nibble array */
  Rx4        *rtn_rslt       ;/* Ptr to Array of returned results array */
  Cn          test_txt       ;/* Ptr to Descriptive test text or label string */
  Cn          alarm_id       ;/* Ptr to Name of alarm string */
  Bx1         opt_flag       ;/* Optional data flag */
  Ix1         res_scal       ;/* Test results scaling exponent */
  Ix1         llm_scal       ;/* Low limit scaling exponent */
  Ix1         hlm_scal       ;/* Hi  limit scaling exponent */
  Rx4         lo_limit       ;/* Low test limit value */
  Rx4         hi_limit       ;/* Hi  test limit value */
  Rx4         start_in       ;/* Starting input value (condition) */
  Rx4         incr_in        ;/* Increment of input value (condition) */
  Ux2        *rtn_indx       ;/* Ptr to Array of PMR indices array */
  Cn          units          ;/* Ptr to Returned result units string */
  Cn          units_in       ;/* Ptr to Input condition units string */
  Cn          c_resfmt       ;/* Ptr to ANSI C result format string */
  Cn          c_llmfmt       ;/* Ptr to ANSI C result format string */
  Cn          c_hlmfmt       ;/* Ptr to ANSI C result format string */
  Rx4         lo_spec        ;/* Low specification limit value */
  Rx4         hi_spec        ;/* Hi  specification limit value */

public:
	mpr4_data(int tnum);
	mpr4_data();
	friend ostream &operator<<(ostream &stream, mpr4_data &d);

	friend istream &operator>>(istream &stream, mpr4_data &p);

	Ux4 get_test_num() { return test_num; }
	Ux1 get_site_num() { return site_num; }
	Cn  get_test_txt() { return test_txt; }
	Rx4 get_lo_limit() { return lo_limit; }
	Rx4 get_hi_limit() { return hi_limit; }
	Ux2 get_rtn_icnt() { return rtn_icnt; }
	Ux2 get_rtn_indx(Ux2 i) { return rtn_indx[i]; }

};

#define _STDF4_H_INCLUDED
#endif  // _STDF4_H_INCLUDED

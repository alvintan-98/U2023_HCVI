#include <iostream>
#include <fstream>
using namespace std;
#include "STDF4.h"


/*----------------------------------------------------------------------
 * Functions for operating on the rec_header class.
 *----------------------------------------------------------------------
 */


ostream &operator<<(ostream &stream, rec_header &data)
{

	stream.write((char *)&(data.rec_len), sizeof(Ux2));
	stream << data.rec_typ << data.rec_sub;

	return stream;
}



/*----------------------------------------------------------------------
 * Functions for operating on the Cn class.
 *----------------------------------------------------------------------
 */

//
// The Cn class is a string with the first element of the class containing
// size of the string.
//

Cn::Cn() {

	d = 0;
	n_chars = 0;
	str = new char[1];

	if (!str){
		cerr << "Cn Allocation error\n";
		exit(1);
	}
	str[0] = '\0';
}

Cn::Cn(char *s) {

	n_chars = strlen(s);

/*	if (n_chars > 255) {
		cerr << "Cn string too large, truncating\n";
		n_chars = 255;
	}*/

	d = n_chars;

	str = new char[n_chars+1];

	if (!str){
		cerr << "Cn Allocation error\n";
		exit(1);
	}

	strncpy(str, s, n_chars);
	str[n_chars] = '\0';

}

Cn::Cn(const Cn &p) {

	n_chars = p.n_chars;
	d = n_chars;

	str = new char[n_chars+1];

	if (!str){
		cerr << "Cn Allocation error\n";
		exit(1);
	}

	strcpy(str, p.str);
}



ostream &operator<<(ostream &stream, Cn &p)
{

	stream << p.n_chars;

	if (p.n_chars) stream << p.str;

	return stream;
}


istream &operator>>(istream &stream, Cn &p)
{
    char t[256];
    int len, i;

    for(len=0; len < 255; len++) {
	    stream.get(t[len]);
	    if ((t[len]=='\n')||(t[len]=='\r')||(t[len]=='\0')) break;
	    if (t[len]=='\b') { // backspace, so ignore
		    if (len) {
		  	    len--;
			    cout << "'\b'";
			}
		}
	}

    t[len] ='\0';

	i=p.n_chars;

    if (len > p.n_chars) {
	    delete p.str;
	    p.str = new char[len+1];
 	    if (!p.str) {
		   cerr << "Cn >> : Allocation error\n";
		   exit(1);
		}
	}

    p.n_chars = len;

	p.d = len - i;

    strcpy(p.str, t);


	return stream;
}


istream &Cn::read(istream &stream)
{
    char t[256];
    unsigned char c;
    int len, i;

	stream.read((char*)&c, 1);
	len = c;

	if (len) stream.read(t, len);

    t[len] ='\0';

	i=n_chars;

    if (len > n_chars) {
	    delete [] str;
	    str = new char[len+1];
 	    if (!str) {
		   cerr << "Cn >> : Allocation error\n";
		   exit(1);
		}
	}

    n_chars = len;
	d = len - i;
    strcpy(str, t);
	return stream;
}


Cn Cn::operator=(Cn &p) {

	int i;
	Cn temp(p.str);

	i = n_chars;

    if (p.n_chars > n_chars) {
	    delete str;
	    str = new char[p.n_chars+1];
 	    if (!str) {
		   cerr << "Cn = Cn : Allocation error\n";
		   exit(1);
		}
	}

	n_chars = p.n_chars;
	d = n_chars - i;

	strcpy(str, p.str);

	return temp;
}

Cn Cn::operator=(char *s) {
    int i;
	int len = strlen(s);

	if (len > 255) {
		cerr << "Cn = char * : string too large, truncating\n";
		len = 255;
	}

    i = n_chars;

    if (len > n_chars) {
	    delete str;
	    str = new char[len+1];
 	    if (!str) {
		   cerr << "Cn = char *: Allocation error\n";
		   exit(1);
		}
	}

	n_chars = len;

	d = n_chars - i;

	strncpy(str, s, len);

	str[len] = '\0';

	return *this;
} 

Cn Cn::operator=(const char *s) {
    int i;
	int len = strlen(s);

	if (len > 255) {
		cerr << "Cn = char * : string too large, truncating\n";
		len = 255;
	}

    i = n_chars;

    if (len > n_chars) {
	    delete str;
	    str = new char[len+1];
 	    if (!str) {
		   cerr << "Cn = char *: Allocation error\n";
		   exit(1);
		}
	}

	n_chars = len;

	d = n_chars - i;

	strncpy(str, s, len);

	str[len] = '\0';

	return *this;
} 


Cn Cn::operator+(Cn &p) {

	int len;
	Cn  temp;

	delete temp.str;

	len = n_chars + p.n_chars;

// We do length checking and truncating at the end of the function.

	temp.str = new char[len+1];
    if (!temp.str) {
		cerr << "Cn + Cn : Allocation error\n";
		exit(1);
	}

	strcpy(temp.str, str);
	strcat(temp.str, p.str);

//
// Do length checking, STDF only allows a max of 255 chars for Cn
//
	if (len > 255) {
		cerr << "Cn + Cn : string too large, truncating\n";
		len = 255;
		temp.str[len] = '\0';
	}

	temp.n_chars = len;
	temp.d = len;

	return temp;
}


Cn Cn::operator+(char *s) {

	int len;
	Cn  temp;

	delete temp.str;

	len = n_chars + strlen(s);

// We do length checking and truncating at the end of the function.

	temp.str = new char[len+1];
    if (!temp.str) {
		cerr << "Cn + Cn : Allocation error\n";
		exit(1);
	}

	strcpy(temp.str, str);
	strcat(temp.str, s);

//
// Do length checking, STDF only allows a max of 255 chars for Cn
//
	if (len > 255) {
		cerr << "Cn + char * : string too large, truncating\n";
		len = 255;
		temp.str[len] = '\0';
	}

	temp.n_chars = len;
	temp.d = len;

	return temp;
}


Cn operator+(char *s, Cn &p) {

	int len;
	Cn  temp;

	delete temp.str;

	len = p.n_chars + strlen(s);

// We do length checking and truncating at the end of the function.

	temp.str = new char[len+1];
    if (!temp.str) {
		cerr << "Cn + Cn : Allocation error\n";
		exit(1);
	}

	strcpy(temp.str, s);
	strcat(temp.str, p.str);

//
// Do length checking, STDF only allows a max of 255 chars for Cn
//
	if (len > 255) {
		cerr << "Cn + char * : string too large, truncating\n";
		len = 255;
		temp.str[len] = '\0';
	}

	temp.n_chars = len;
	temp.d = len;

	return temp;
}



void CN_READ( rec_header rec, Cn &data, istream &stream )
{
	data.read(stream);
	rec.rec_delta(data.delta());
}


/*----------------------------------------------------------------------
 * Functions for operating on the far_data class.
 *----------------------------------------------------------------------
 */

/*
 *     File Attributes Record (FAR), common to version 3 and 4 STDF.
 */

far_data::far_data(int ver)
{
	Ux2 ds = 0;


	ds = sizeof(cpu_type) + sizeof(stdf_ver);

	cpu_type = TARGET_CPU_TYPE;
	stdf_ver = ver;

	set_header(ds, REC_TYP_FAR, REC_SUB_FAR);
}

far_data::far_data()
{
	Ux2 ds = 0;

	ds = sizeof(cpu_type) + sizeof(stdf_ver);

	cpu_type = TARGET_CPU_TYPE;
	stdf_ver = STDF4_VERSION;

	set_header(ds, REC_TYP_FAR, REC_SUB_FAR);
}

ostream &operator<<(ostream &stream, far_data &data)
{
	rec_header hdr = data.record_header();
	stream << hdr;

    stream << data.cpu_type << data.stdf_ver;

	return stream;
}

/*
 *     Part Information Record (PIR V4)
 */


pir4_data::pir4_data(int sn, int hn)
{
	Ux2 ds = 0;
    	

	ds = sizeof(head_num) + sizeof(site_num);

	head_num = hn;
	site_num = sn;

	set_header(ds, REC_TYP_PIR, REC_SUB_PIR);

}



pir4_data::pir4_data()
{
	Ux2 ds = 0;
    	

	ds = sizeof(head_num) + sizeof(site_num);

	head_num = 1;
	site_num = 1;

	set_header(ds, REC_TYP_PIR, REC_SUB_PIR);

}

/*
 *     Part Results Record (PRR V4)
 */


prr4_data::prr4_data(int sn, int hb, int sb, bool pf, Ix2 x, Ix2 y)
{

	Ux2 ds = 0;

	head_num = 1;
	site_num = sn;
//	part_flg = (pf ? 0x03 : 0x0B);
	part_flg = (pf ? 0x00 : 0x08);
	num_test = 0;
	hard_bin = hb;
	soft_bin = sb;
	x_coord  = x;
	y_coord  = y;
	test_t   = 0;
	part_fix = new Bx1[1]; part_fix[0] = 0;

   	

	ds = sizeof(head_num) + sizeof(site_num) + sizeof(part_flg) +
		 sizeof(num_test) + sizeof(hard_bin) + sizeof(soft_bin) +
		 sizeof(x_coord)  + sizeof(y_coord)  + sizeof(test_t) +
		 part_id.recsize() +
		 part_txt.recsize() +
		 sizeof(Bx1);


	set_header(ds, REC_TYP_PRR, REC_SUB_PRR);

}



prr4_data::prr4_data()
{
	Ux2 ds = 0;

	head_num = 1;
	site_num = 1;
	part_flg = 0x04; // Mark as fail as we don't know if the part passed.
	num_test = 0;
	hard_bin = 0;
	soft_bin = 0xFFFF;
	x_coord  = (Ix2)(1<<((sizeof(Ix2)*8)-1));
	y_coord  = (Ix2)(1<<((sizeof(Ix2)*8)-1));
	test_t   = 0;
	part_fix = new Bx1[1]; part_fix[0] = 0;

   	

	ds = sizeof(head_num) + sizeof(site_num) + sizeof(part_flg) +
		 sizeof(num_test) + sizeof(hard_bin) + sizeof(soft_bin) +
		 sizeof(x_coord)  + sizeof(y_coord)  + sizeof(test_t) +
		 part_id.recsize() +
		 part_txt.recsize() +
		 sizeof(Bx1);


	set_header(ds, REC_TYP_PRR, REC_SUB_PRR);

}

prr4_data::~prr4_data()
{

    if (part_fix != NULL) delete [] part_fix;

}

ostream &operator<<(ostream &stream, prr4_data &d)
{

	rec_header hdr = d.record_header();
	stream << hdr;

	stream << d.head_num << d.site_num << d.part_flg;

	stream.write((char *)&(d.num_test), sizeof(d.num_test));
	stream.write((char *)&(d.hard_bin), sizeof(d.hard_bin));
	stream.write((char *)&(d.soft_bin), sizeof(d.soft_bin));
	stream.write((char *)&(d.x_coord), sizeof(d.x_coord));
	stream.write((char *)&(d.y_coord), sizeof(d.y_coord));
	stream.write((char *)&(d.test_t), sizeof(d.test_t));

	stream << d.part_id << d.part_txt;

	if (d.part_fix[0]) stream.write((char *)(d.part_fix), (unsigned int)(d.part_fix+1));
	else stream << d.part_fix[0];

	return stream;
}


istream &operator>>(istream &stream, prr4_data &d)
{
    char *t1, t2;

	stream.read((char *)&(d.head_num), sizeof(d.head_num));
	stream.read((char *)&(d.site_num), sizeof(d.site_num));
	stream.read((char *)&(d.part_flg), sizeof(d.part_flg));


	stream.read((char *)&(d.num_test), sizeof(d.num_test));
	stream.read((char *)&(d.hard_bin), sizeof(d.hard_bin));
	stream.read((char *)&(d.soft_bin), sizeof(d.soft_bin));
	stream.read((char *)&(d.x_coord), sizeof(d.x_coord));
	stream.read((char *)&(d.y_coord), sizeof(d.y_coord));
	stream.read((char *)&(d.test_t), sizeof(d.test_t));

	CN_READ(d, d.part_id, stream);
	CN_READ(d, d.part_txt, stream);

	stream.read((char *)&(t2), 1);
	if ((int)t2) {
		t1 = new char [(int)t2];
		stream.read(t1, (int)t2);
		delete [] t1; // Need to add to structure first.
	}

	return stream;
}


/*
 *     Parametric Test Result Record (PTR V4)
 */

ptr4_data::ptr4_data(int tnum, int site)
{
	Ux2 ds = 0;

	test_num = tnum;
	head_num = 1;
	site_num = site;
	test_flg = 0x56;
	parm_flg = 0x00;
	result   = 0.0;
	opt_flag = 0xFF;
	res_scal = 0;
	llm_scal = 0;
	hlm_scal = 0;
	lo_limit = 0.0;
	hi_limit = 0.0;
	lo_spec  = 0.0;
	hi_spec  = 0.0;

	ds = sizeof(test_num) +
		 sizeof(head_num) +
		 sizeof(site_num) +
		 sizeof(test_flg) +
		 sizeof(parm_flg) +
		 sizeof(result) +
		 test_txt.recsize() +
		 alarm_id.recsize() +
		 sizeof(opt_flag) +
		 sizeof(res_scal) +
		 sizeof(llm_scal) +
		 sizeof(hlm_scal) +
		 sizeof(lo_limit) +
		 sizeof(hi_limit) +
		 units.recsize() +
		 c_resfmt.recsize() +
		 c_llmfmt.recsize() +
		 c_hlmfmt.recsize() +
		 sizeof(lo_spec) +
		 sizeof(hi_spec);

	set_header(ds, REC_TYP_PTR, REC_SUB_PTR);
}

ptr4_data::ptr4_data()
{
	Ux2 ds = 0;

	test_num = 0;
	head_num = 1;
	site_num = 1;
	test_flg = 0x56;
	parm_flg = 0x00;
	result   = 0.0;
	opt_flag = 0xFF;
	res_scal = 0;
	llm_scal = 0;
	hlm_scal = 0;
	lo_limit = 0.0;
	hi_limit = 0.0;
	lo_spec  = 0.0;
	hi_spec  = 0.0;

	ds = sizeof(test_num) +
		 sizeof(head_num) +
		 sizeof(site_num) +
		 sizeof(test_flg) +
		 sizeof(parm_flg) +
		 sizeof(result) +
		 test_txt.recsize() +
		 alarm_id.recsize() +
		 sizeof(opt_flag) +
		 sizeof(res_scal) +
		 sizeof(llm_scal) +
		 sizeof(hlm_scal) +
		 sizeof(lo_limit) +
		 sizeof(hi_limit) +
		 units.recsize() +
		 c_resfmt.recsize() +
		 c_llmfmt.recsize() +
		 c_hlmfmt.recsize() +
		 sizeof(lo_spec) +
		 sizeof(hi_spec);

	set_header(ds, REC_TYP_PTR, REC_SUB_PTR);
}

ostream &operator<<(ostream &stream, ptr4_data &d)
{

	rec_header hdr = d.record_header();
	stream << hdr;

	stream.write((char *)&(d.test_num), sizeof(d.test_num));
	stream << d.head_num << d.site_num << d.test_flg << d.parm_flg;
	stream.write((char *)&(d.result), sizeof(d.result));
	stream << d.test_txt << d.alarm_id << d.opt_flag;
	stream.write((char *)&(d.res_scal), sizeof(d.res_scal));
	stream.write((char *)&(d.llm_scal), sizeof(d.llm_scal));
	stream.write((char *)&(d.hlm_scal), sizeof(d.hlm_scal));
	stream.write((char *)&(d.lo_limit), sizeof(d.lo_limit));
	stream.write((char *)&(d.hi_limit), sizeof(d.hi_limit));
	stream << d.units << d.c_resfmt << d.c_llmfmt << d.c_hlmfmt;
	stream.write((char *)&(d.lo_spec), sizeof(d.lo_spec));
	stream.write((char *)&(d.hi_spec), sizeof(d.hi_spec));


	return stream;
}

istream &operator>>(istream &stream, ptr4_data &d)
{

	stream.read((char *)&(d.test_num), sizeof(d.test_num));

	stream.read((char *)&(d.head_num), sizeof(d.head_num));
	stream.read((char *)&(d.site_num), sizeof(d.site_num));
	stream.read((char *)&(d.test_flg), sizeof(d.test_flg));
	stream.read((char *)&(d.parm_flg), sizeof(d.parm_flg));

	stream.read((char *)&(d.result), sizeof(d.result));

	CN_READ(d, d.test_txt, stream);
	CN_READ(d, d.alarm_id, stream);

		stream >> d.opt_flag;

	stream.read((char *)&(d.res_scal), sizeof(d.res_scal));
	stream.read((char *)&(d.llm_scal), sizeof(d.llm_scal));
	stream.read((char *)&(d.hlm_scal), sizeof(d.hlm_scal));
	stream.read((char *)&(d.lo_limit), sizeof(d.lo_limit));
	stream.read((char *)&(d.hi_limit), sizeof(d.hi_limit));

	CN_READ(d, d.units, stream);
	CN_READ(d, d.c_resfmt, stream);
	CN_READ(d, d.c_llmfmt, stream);
	CN_READ(d, d.c_hlmfmt, stream);

	stream.read((char *)&(d.lo_spec), sizeof(d.lo_spec));
	stream.read((char *)&(d.hi_spec), sizeof(d.hi_spec));


	return stream;
}






/*
 *     Multiple-Result Parametric Record (MPR V4)
 */

mpr4_data::mpr4_data(int tnum)
{
	Ux2 ds = 0;

	test_num = tnum;
	head_num = 1;
	site_num = 1;
	test_flg = 0x56;
	parm_flg = 0x00;

	rtn_icnt = 0;
	rslt_cnt = 0;

	opt_flag = 0xFF;
	res_scal = 0;
	llm_scal = 0;
	hlm_scal = 0;
	lo_limit = 0.0;
	hi_limit = 0.0;

	start_in = 0.0;
	incr_in  = 0.0;

	lo_spec  = 0.0;
	hi_spec  = 0.0;

	ds = sizeof(test_num) +
		 sizeof(head_num) +
		 sizeof(site_num) +
		 sizeof(test_flg) +
		 sizeof(parm_flg) +

		 sizeof(rtn_icnt) +
		 sizeof(rslt_cnt) +

		 test_txt.recsize() +
		 alarm_id.recsize() +

		 sizeof(opt_flag) +
		 sizeof(res_scal) +
		 sizeof(llm_scal) +
		 sizeof(hlm_scal) +
		 sizeof(lo_limit) +
		 sizeof(hi_limit) +

		 sizeof(start_in) +
		 sizeof(incr_in) +

		 units.recsize() +

		 units_in.recsize() +

		 c_resfmt.recsize() +
		 c_llmfmt.recsize() +
		 c_hlmfmt.recsize() +
		 sizeof(lo_spec) +
		 sizeof(hi_spec);
	set_header(ds, REC_TYP_MPR, REC_SUB_MPR);
}


mpr4_data::mpr4_data()
{
	Ux2 ds = 0;
	test_num = 0;
	head_num = 1;
	site_num = 1;
	test_flg = 0x56;
	parm_flg = 0x00;

	rtn_icnt = 0;
	rslt_cnt = 0;

	opt_flag = 0xFF;
	res_scal = 0;
	llm_scal = 0;
	hlm_scal = 0;
	lo_limit = 0.0;
	hi_limit = 0.0;

	start_in = 0.0;
	incr_in  = 0.0;

	lo_spec  = 0.0;
	hi_spec  = 0.0;

	ds = sizeof(test_num) +
		 sizeof(head_num) +
		 sizeof(site_num) +
		 sizeof(test_flg) +
		 sizeof(parm_flg) +

		 sizeof(rtn_icnt) +
		 sizeof(rslt_cnt) +

		 test_txt.recsize() +
		 alarm_id.recsize() +

		 sizeof(opt_flag) +
		 sizeof(res_scal) +
		 sizeof(llm_scal) +
		 sizeof(hlm_scal) +
		 sizeof(lo_limit) +
		 sizeof(hi_limit) +

		 sizeof(start_in) +
		 sizeof(incr_in) +

		 units.recsize() +

		 units_in.recsize() +

		 c_resfmt.recsize() +
		 c_llmfmt.recsize() +
		 c_hlmfmt.recsize() +
		 sizeof(lo_spec) +
		 sizeof(hi_spec);
	set_header(ds, REC_TYP_MPR, REC_SUB_MPR);
}

ostream &operator<<(ostream &stream, mpr4_data &d)
{

	rec_header hdr = d.record_header();
	stream << hdr;


	stream.write((char *)&(d.test_num), sizeof(d.test_num));
	stream << d.head_num << d.site_num << d.test_flg << d.parm_flg;

	stream.write((char *)&(d.rtn_icnt), sizeof(d.rtn_icnt));
	stream.write((char *)&(d.rslt_cnt), sizeof(d.rslt_cnt));

	if (d.rtn_icnt) {
		int i = (d.rtn_icnt >> 1);
		if (d.rtn_icnt%2) i++;

		stream.write((char *)(d.rtn_stat), sizeof(Nx1)*i);
	}

	if (d.rslt_cnt) {

		stream.write((char *)(d.rtn_rslt), sizeof(Rx4)*(d.rslt_cnt));
	}
	
	stream << d.test_txt << d.alarm_id << d.opt_flag;
	stream.write((char *)&(d.res_scal), sizeof(d.res_scal));
	stream.write((char *)&(d.llm_scal), sizeof(d.llm_scal));
	stream.write((char *)&(d.hlm_scal), sizeof(d.hlm_scal));
	stream.write((char *)&(d.lo_limit), sizeof(d.lo_limit));
	stream.write((char *)&(d.hi_limit), sizeof(d.hi_limit));

	stream.write((char *)&(d.start_in), sizeof(d.start_in));
	stream.write((char *)&(d.incr_in), sizeof(d.incr_in));

	if (d.rtn_icnt) {
		stream.write((char *)(d.rtn_indx), sizeof(Ux2)*(d.rtn_icnt));
	}

	stream << d.units << d.units_in;
	stream << d.c_resfmt << d.c_llmfmt << d.c_hlmfmt;
	stream.write((char *)&(d.lo_spec), sizeof(d.lo_spec));
	stream.write((char *)&(d.hi_spec), sizeof(d.hi_spec));

	return stream;
}

istream &operator>>(istream &stream, mpr4_data &d)
{
	int rii, ri = d.rtn_icnt, i = 0;
	int rc = d.rslt_cnt;

	rii = ri >> 1; if (ri%2) rii++;

	if (d.rtn_icnt) delete [] d.rtn_stat;
	if (d.rslt_cnt != 0) {
		delete [] d.rtn_rslt;
		delete [] d.rtn_indx;
	}


	stream.read((char *)&(d.test_num), sizeof(d.test_num));

	stream.read((char *)&(d.head_num), sizeof(d.head_num));
	stream.read((char *)&(d.site_num), sizeof(d.site_num));
	stream.read((char *)&(d.test_flg), sizeof(d.test_flg));
	stream.read((char *)&(d.parm_flg), sizeof(d.parm_flg));

	stream.read((char *)&(d.rtn_icnt), sizeof(d.rtn_icnt));
	stream.read((char *)&(d.rslt_cnt), sizeof(d.rslt_cnt));

	if (d.rtn_icnt) {
		i = (d.rtn_icnt >> 1);
		if (d.rtn_icnt%2) i++;
		d.rtn_stat = new Nx1[i];

		stream.read((char *)(d.rtn_stat), sizeof(Nx1)*i);
	}
	d.rec_delta((i-rii));

	if (d.rslt_cnt) {
		d.rtn_rslt = new Rx4[d.rslt_cnt];

		stream.read((char *)(d.rtn_rslt), sizeof(Rx4)*(d.rslt_cnt));
	}
	d.rec_delta(((d.rslt_cnt-rc)*sizeof(Rx4)));
	
	CN_READ(d, d.test_txt, stream);
	CN_READ(d, d.alarm_id, stream);
	stream >> d.opt_flag;

	stream.read((char *)&(d.res_scal), sizeof(d.res_scal));
	stream.read((char *)&(d.llm_scal), sizeof(d.llm_scal));
	stream.read((char *)&(d.hlm_scal), sizeof(d.hlm_scal));
	stream.read((char *)&(d.lo_limit), sizeof(d.lo_limit));
	stream.read((char *)&(d.hi_limit), sizeof(d.hi_limit));

	stream.read((char *)&(d.start_in), sizeof(d.start_in));
	stream.read((char *)&(d.incr_in), sizeof(d.incr_in));

	if (d.rtn_icnt) {
		d.rtn_indx = new Ux2[d.rtn_icnt];

		stream.read((char *)(d.rtn_indx), sizeof(Ux2)*(d.rtn_icnt));
	}
	d.rec_delta(((d.rtn_icnt-ri)*sizeof(Ux2)));

	CN_READ(d, d.units, stream);
	CN_READ(d, d.units_in, stream);
	CN_READ(d, d.c_resfmt, stream);
	CN_READ(d, d.c_llmfmt, stream);
	CN_READ(d, d.c_hlmfmt, stream);

	stream.read((char *)&(d.lo_spec), sizeof(d.lo_spec));
	stream.read((char *)&(d.hi_spec), sizeof(d.hi_spec));

	return stream;
}


bool get_scale_val(double value, Rx4 *out_val, Ix1 *out_scale)
{
  int exp;
  double sign, mantissa, exponent;


  /* normalize and determine exponent */
  exponent = 1.0; exp = 0;
  if (value == 0.0)
  { /*  zero */
	  *out_val = (Rx4)value;
	  *out_scale = 0;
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

  *out_val   = (Rx4)(mantissa * sign);
  *out_scale = exp;

  return true;
}


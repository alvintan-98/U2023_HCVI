// ****************************** Unison ***************************************
// Time.cpp
// Source for faproc communication functions
// ****************************** Unison ***************************************


#include <VarSupport.h> // This picks up Unison.h
#include <FaprocIF.h> 
#include <Profiler/ProfilerTimer.hxx>
#include <mtplib/faproc_client.hxx>
#include <UTL_TracerExtensions.h>

using namespace UTL;

namespace UTL {
  UTL_FAPROC FAPROC; // useless since all methods are static be still define for completeness
}

extern bool  LtxUnitTestProgram;  // UnitTest flag.

// unit test class
// Need the same APIs as /vobs/ltx_mtp/mtplib/faproc_client.hxx
// that are used in the BIF functions below.
class faprocbif_ut : public FAPROC_CLIENT
{
public:
    faprocbif_ut(char *testerName, int headNum, STS &sts);
    ~faprocbif_ut() {}
    void invoke(const std::string &Command, STS &sts);
    void invoke(const std::string &Command, const unsigned int site, STS &sts);
    void invoke(const std::string &Command, const std::string &Param, STS &sts);
    void invoke(const std::string &Command, const std::string &Param, const unsigned int site, STS &sts);
    void set(const std::string &Token, const signed int Value, STS &sts);
    void set(const std::string &Token, const signed int Value, const unsigned int site, STS &sts);
    void set(const std::string &Token, const std::string &Value, STS &sts);
    void set(const std::string &Token, const std::string &Value, const unsigned int site, STS &sts);
    void get(const std::string &Token, std::string &Value, STS &sts);
    void get(const std::string &Token, const unsigned int site, std::string &Value, STS &sts);
    void get(const std::string &Token, signed int &Value, STS &sts);
    void get(const std::string &Token, const unsigned int site, signed int &Value, STS &sts);
    void get_equipment_list(std::vector<std::string> &equipList, STS &sts);
    void set_server_connection(const EVX_FAPROC_SERVER_CONNECTION connection, STS &sts);
    void load_user_library(const std::string &libName, const int priority, STS &sts);
    void unload_user_library(const std::string &libName, STS &sts);
    void get_user_library_list(std::vector<std::string> &libList, STS &sts);
    void send_command(const std::string &command, const std::string &s_param1, const unsigned int l_param2, const bool b_param3, STS &sts);

private:
    std::string TokenStr;
    signed int TokenLong;
    std::vector<std::string> TokenStrArr;
    std::vector<signed int> TokenLongArr;
    int TimerInt;

    faprocbif_ut();
    faprocbif_ut(const faprocbif_ut &other);
};

faprocbif_ut::faprocbif_ut(char *testerName, int headNum, STS &sts) : FAPROC_CLIENT(testerName, headNum, sts), TokenStr(""), TokenLong(0), TimerInt(2)
{
    TokenStrArr.resize(5, "value1");
    TokenLongArr.resize(5, 1);
    sts.clear();
}

void faprocbif_ut::invoke(const std::string &, STS &sts)
{
    sts.clear();
}

void faprocbif_ut::invoke(const std::string &, const unsigned int , STS &sts)
{
    sts.clear();
}

void faprocbif_ut::invoke(const std::string &, const std::string &, STS &sts)
{
    sts.clear();
}

void faprocbif_ut::invoke(const std::string &, const std::string &, const unsigned int , STS &sts)
{
    sts.clear();
}

void faprocbif_ut::set(const std::string &Token, const signed int Value, STS &sts)
{
    if (Token.compare(0, 8, "UnitTest") == 0) {
	TokenLong = Value;
    }
    sts.clear();
}

void faprocbif_ut::set(const std::string &Token, const signed int Value, const unsigned int site, STS &sts)
{
    if (Token.compare(0, 8, "UnitTest") == 0) 
    {
	TokenLongArr[site] = Value;
    }
    sts.clear();
}

void faprocbif_ut::set(const std::string &Token, const std::string &Value, STS &sts)
{
    if (Token.compare(0, 8, "UnitTest") == 0) {
	TokenStr = Value;
    }
    sts.clear();
}

void faprocbif_ut::set(const std::string &Token, const std::string &Value, const unsigned int site, STS &sts)
{
    if (Token.compare(0, 8, "UnitTest") == 0) 
    {
	TokenStrArr[site] = Value;
    }
    sts.clear();
}

void faprocbif_ut::get(const std::string &Token, std::string &Value, STS &sts)
{
    if (Token.compare(0, 8, "UnitTest") == 0) 
    {
	Value = TokenStr;
    }
    sts.clear();
}

void faprocbif_ut::get(const std::string &Token, const unsigned int site, std::string &Value, STS &sts)
{
    if (Token.compare(0, 8, "UnitTest") == 0) 
    {
	Value = TokenStrArr[site];
    }
    sts.clear();
}

void faprocbif_ut::get(const std::string &Token, signed int &Value, STS &sts)
{
    if (Token.compare(0, 8, "UnitTest") == 0) 
    {
	Value = TokenLong;
    }
    else if (Token.compare(0, 15, "UT Timer Result") == 0) {
	Value = TimerInt;
    }
    sts.clear();
}

void faprocbif_ut::get(const std::string &Token, const unsigned int site, signed int &Value, STS &sts)
{
    if (Token.compare(0, 8, "UnitTest") == 0) 
    {
	Value = TokenLongArr[site];
    }
    else if (Token.compare(0, 15, "UT Timer Result") == 0) {
	Value = TimerInt;
    }
    sts.clear();
}

void faprocbif_ut::get_equipment_list(std::vector<std::string> &equipList, STS &sts)
{
    sts.clear();
}

void faprocbif_ut::set_server_connection(const EVX_FAPROC_SERVER_CONNECTION connection, STS &sts)
{
    sts.clear();
}

void faprocbif_ut::load_user_library(const std::string &libName, const int priority, STS &sts)
{
    sts.clear();
}

void faprocbif_ut::unload_user_library(const std::string &libName, STS &sts)
{
    sts.clear();
}

void faprocbif_ut::get_user_library_list(std::vector<std::string> &libList, STS &sts)
{
    sts.clear();
}

void faprocbif_ut::send_command(const std::string &command, const std::string &s_param1, const unsigned int l_param2, const bool b_param3, STS &sts)
{
    sts.clear();
}

// ***************************************************************************** 
FAPROC_CLIENT* faclient = NULL;


static FAPROC_CLIENT *GetFaproc()
{
    if (faclient == NULL) {
	STS sts;
	sts.clear();
	if (!LtxUnitTestProgram) {
	    faclient = new FAPROC_CLIENT(tr_sp->tester_name, tr_sp->test_head+1, sts);
	}
	else {
	    faclient = new faprocbif_ut(tr_sp->tester_name, tr_sp->test_head+1, sts);
	}
	if (!sts.ok())
	{
	    delete faclient;
	    faclient = NULL;
	}
    }
    return faclient;
}



// ***************************************************************************** 

UTL_FAPROC::UTL_FAPROC()
{
}

UTL_FAPROC::~UTL_FAPROC()
{
}

BoolS UTL_FAPROC::Invoke(const StringS &Command)
{
    UTL_TRACE_BIFS_SSITE();
    STS sts;
    BoolS Result = false;
    std::string cmd = (const char*)Command;
    if (GetFaproc() != NULL) {
	faclient->invoke(cmd, sts);  
	if (sts.ok()) {
	    Result = true;
	}
    }
    return Result;
}

BoolM UTL_FAPROC::Invoke(const StringM &Command)
{
    UTL_TRACE_BIFS_MSITE();
    STS sts;
    BoolM Result = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	std::string cmd = (const char*)Command[*si1];
	unsigned int site = *si1;
	if (GetFaproc() != NULL) {
	    faclient->invoke(cmd, site, sts);  
	    if (sts.ok()) {
		Result[*si1] = true;
	    }
	}	
    }
    return Result;
}


BoolS UTL_FAPROC::Invoke(const StringS &Command, const StringS &Param)
{
    UTL_TRACE_BIFS_SSITE();
    STS sts;
    BoolS Result = false;
    std::string cmd = (const char*)Command;
    std::string prm = (const char*)Param;
    if (GetFaproc() != NULL) {
	faclient->invoke(cmd, prm, sts);  
	if (sts.ok()) {
	    Result = true;
	}
    }
    return Result;
}


BoolM UTL_FAPROC::Invoke(const StringM &Command, const StringM &Param) 
{
    UTL_TRACE_BIFS_MSITE();
    STS sts;
    BoolM Result = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	std::string cmd = (const char*)Command[*si1];
	std::string prm = (const char*)Param[*si1];
	unsigned int site = *si1;
	if (GetFaproc() != NULL) {
	    faclient->invoke(cmd, prm, site, sts);  
	    if (sts.ok()) {
		Result[*si1] = true;
	    }
	}	
    }
    return Result;
}


BoolS UTL_FAPROC::Set(const StringS &Token, const IntS &Value)
{
    UTL_TRACE_BIFS_SSITE();
    STS sts;
    BoolS Result = false;
    std::string tkn = (const char*)Token;
    signed int val = (int)Value;
    if (GetFaproc() != NULL) {
	faclient->set(tkn, val, sts);  
	if (sts.ok()) {
	    Result = true;
	}
    }
    return Result;
}

BoolM UTL_FAPROC::Set(const StringM &Token, const IntM &Value)
{
    UTL_TRACE_BIFS_MSITE();
    STS sts;
    BoolM Result = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	std::string tkn = (const char*)Token[*si1];
	signed int val = (int)Value[*si1];
	unsigned int site = *si1;
	if (GetFaproc() != NULL) {
	    faclient->set(tkn, val, site, sts);  
	    if (sts.ok()) {
		Result[*si1] = true;
	    }
	}	
    }
    return Result;
}


BoolS UTL_FAPROC::Set(const StringS &Token, const StringS &Value)
{
    UTL_TRACE_BIFS_SSITE();
    STS sts;
    BoolS Result = false;
    std::string tkn = (const char*)Token;
    std::string val = (const char*)Value;
    if (GetFaproc() != NULL) {
	faclient->set(tkn, val, sts);  
	if (sts.ok()) {
	    Result = true;
	}
    }
    return Result;
}

BoolM UTL_FAPROC::Set(const StringM &Token, const StringM &Value)
{
    UTL_TRACE_BIFS_MSITE();
    STS sts;
    BoolM Result = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	std::string tkn = (const char*)Token[*si1];
	std::string val = (const char*)Value[*si1];
	unsigned int site = *si1;
	if (GetFaproc() != NULL) {
	    faclient->set(tkn, val, site, sts);  
	    if (sts.ok()) {
		Result[*si1] = true;
	    }
	}
    }
    return Result;
}


BoolS UTL_FAPROC::Get(const StringS &Token, StringSRef Value)
{
    UTL_TRACE_BIFS_SSITE();
    STS sts;
    BoolS Result = false;
    std::string tkn = (const char*)Token;
    std::string val("");
    if (GetFaproc() != NULL) {
	faclient->get(tkn, val, sts); 
	if (sts.ok()) {
	    Value = val.c_str();
	    Result = true;
	}
    }
    return Result;
}


BoolM UTL_FAPROC::Get(const StringM &Token, StringMRef Value)
{
    UTL_TRACE_BIFS_MSITE();
    STS sts;
    BoolM Result = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	std::string tkn = (const char*)Token[*si1];
	std::string val("");
	unsigned int site = *si1;
	if (GetFaproc() != NULL) {
	    faclient->get(tkn, site, val, sts);  
	    if (sts.ok()) {
		Value[*si1] = val.c_str();
		Result[*si1] = true;
	    }
	}
    }
    return Result;
}


BoolS UTL_FAPROC::Get(const StringS &Token, IntSRef Value)
{
    UTL_TRACE_BIFS_SSITE();
    STS sts;
    BoolS Result = false;
    std::string tkn = (const char*)Token;
    signed int val = 0;
    if (GetFaproc() != NULL) {
	faclient->get(tkn, val, sts);  
	if (sts.ok()) {
	    Value = val;
	    Result = true;
	}
    }
    return Result;
}


BoolM UTL_FAPROC::Get(const StringM &Token, IntMRef Value)
{
    UTL_TRACE_BIFS_MSITE();
    STS sts;
    BoolM Result = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	std::string tkn = (const char*)Token[*si1];
	signed int val = 0;
	unsigned int site = *si1;
	if (GetFaproc() != NULL) {
	    faclient->get(tkn, site, val, sts);  
	    if (sts.ok()) {
		Value[*si1] = val;
		Result[*si1] = true;
	    }
	}
    }
    return Result;
}

BoolS UTL_FAPROC::SendCommand(const StringS &Command, const StringS &SVal, const IntS &IVal, const BoolS BVal)
{
    UTL_TRACE_BIFS_SSITE();
    STS sts;
    BoolS Result = false;
    std::string cmd = (const char*)Command;
    std::string s_param1 = (const char*)SVal;
    signed int l_param2 = (int)IVal;
    bool b_param3 = (bool)BVal;
    if (GetFaproc() != NULL) {
	faclient->send_command(cmd, s_param1, l_param2, b_param3, sts);  
	if (sts.ok()) {
	    Result = true;
	}
    }
    return Result;
}


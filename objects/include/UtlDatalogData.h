#pragma once

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
#include <boost/container/flat_map.hpp>

class UTLDatalogData 
{
public:
    UTLDatalogData();
    virtual ~UTLDatalogData();

    const UTL::Sites &GetDlogSites() const;
    const UTL::StringS &GetTestName() const;
    const UTL::StringS &GetBlockName() const;
    const time_t GetDatalogTime() const;

private:
    UTLDatalogData(const UTLDatalogData &);	//< Not implemented.
    UTLDatalogData &operator=(const UTLDatalogData &);	//< Not implemented. 

	UTL::Sites DlogSites;
	UTL::StringS TestName;
	UTL::StringS BlockName;
        time_t DatalogTime;
};

// ***************************************************************************** 
// TSR support

struct UTLTsrNode {
    int TestNum;
    std::string TestText;
    std::string PinName;

    UTLTsrNode() : TestNum(-1)
    {
    }
    void Set(int test_num, const char *text_text)
    {
	TestNum = test_num;
	TestText = text_text;
    }
    void Set(int test_num, const char *text_text, const char *pin_name)
    {
	TestNum = test_num;
	TestText = text_text;
	PinName = pin_name;
    }
};

struct UTLTsrStat {
    unsigned int NumTested;
    unsigned int NumFails;
    UTL::TM_RESULT LastResult;

    UTLTsrStat() : NumTested(0), NumFails(0), LastResult(UTL::TM_NOTEST)		{ };
    void AddResult(UTL::TM_RESULT result)
    {
	NumTested++;
	if (result != UTL::TM_PASS && result != UTL::TM_NOTEST)
	    NumFails++;
	LastResult = result;
    }
    UTLTsrStat &operator = (const UTLTsrStat &ot)
    {
	NumTested = ot.NumTested;
	NumFails = ot.NumFails;
	LastResult = ot.LastResult;
	return *this;
    }
    void Reset()
    {
	NumTested = NumFails = 0;
	LastResult = UTL::TM_NOTEST;
    }
    void ResetLastResult()
    {
	LastResult = UTL::TM_NOTEST;
    }
};

struct UTLTsrValues {
    double Min;
    double Max;
    double Sum;
    double SumOfSquare;
    double LastValue;

    UTLTsrValues()
    { 
	Reset(); 
    }
    void AddValue(double val);
    void Reset()
    {
	Min = 1e32;
 	Max = -1e32;
	Sum = SumOfSquare = LastValue = 0.0;
    }
    UTLTsrValues &operator=(const UTLTsrValues &ot)
    {
	Min = ot.Min;
	Max = ot.Max;
	Sum = ot.Sum;
	SumOfSquare = ot.SumOfSquare;
	LastValue = ot.LastValue;
	return *this;
    }
};

// ***************************************************************************** 

class UTLTsrBase {
public:
    enum TSRRecType {
	PTR,
	FTR,
	MPR,
	None
    };
    UTLTsrBase(TSRRecType type);
    UTLTsrBase(const UTLTsrBase &);
    virtual ~UTLTsrBase();
    UTLTsrBase &operator = (const UTLTsrBase &);

    TSRRecType GetType() const					{ return Type; }
    void AddResult(UTL::TM_RESULT res)				{ Stat.AddResult(res); }
    void Reset()						{ Stat.Reset(); }
    void ResetLastResult()					{ Stat.ResetLastResult(); }

    const UTLTsrStat &GetStatusRec() const			{ return Stat; }
private:
    TSRRecType Type;
    UTLTsrStat Stat;

    UTLTsrBase();					// disable default
};

// ***************************************************************************** 
// PTR information for a single site

class UTLPtrData : public UTLTsrBase {
public:
    UTLPtrData();
    UTLPtrData(const UTLPtrData &);
    ~UTLPtrData();
    UTLPtrData &operator = (const UTLPtrData &);

    void AddResult(UTL::TM_RESULT res, double val);

    const UTLTsrValues &GetValues() const			{ return Vals; }
private:
    UTLTsrValues Vals;
};

// ***************************************************************************** 
// MPR information for a single site

class UTLMprData : public UTLTsrBase {
public:
    UTLMprData();
    UTLMprData(const UTLMprData &);
    ~UTLMprData();
    UTLMprData &operator = (const UTLMprData &);


    void SetPins(int npins, int *pins);
    
    void AddResult(int pin, UTL::TM_RESULT res, double val);
    void AddResults(int npins, const int *pins, const UTL::TM_RESULT *res, const double *vals);

    
    int GetNumPins() const;
    const UTLTsrStat &GetPinStat(int index) const;
    const UTLTsrValues &GetPinValues(int index) const;
    
    const UTLTsrValues &GetOverallValues() const		{ return OverallValues; }
private:
    UTLTsrValues OverallValues;
    boost::container::flat_map<int, int> PinLookup;
    std::vector<UTLTsrStat> PinStats;
    std::vector<UTLTsrValues> PinValues;
};

// ***************************************************************************** 
// FTR information for a single site

class UTLFtrData : public UTLTsrBase {
public:
    UTLFtrData();
    UTLFtrData(const UTLFtrData &);
    ~UTLFtrData();
    UTLFtrData &operator = (const UTLFtrData &);
private:
};

// ***************************************************************************** 
// Per site database

class UTLTsrSiteDatabase {
public:
    UTLTsrSiteDatabase();
    UTLTsrSiteDatabase(const UTLTsrSiteDatabase &);
    ~UTLTsrSiteDatabase();
    UTLTsrSiteDatabase &operator = (const UTLTsrSiteDatabase &);

    void ResetLastResults();
    void AddResult(int index, const UTL::TMResultS &res);
    void AddResult(int index, const UTL::TMResultS &res, const UTL::FloatS &val);
    void AddResult(int index, const UTL::TMResultS &res, const UTL::IntS &val);
    void AddResult(int index, const UTL::TMResultS &res, const UTL::UnsignedS &val);
    void AddResult(int index, const UTL::PinML &pins, const UTL::TMResultS1D &res, const UTL::FloatS1D &val);
    void AddResult(int index, const UTL::PinML &pins, const UTL::TMResultS1D &res, const UTL::IntS1D &val);
    void AddResult(int index, const UTL::PinML &pins, const UTL::TMResultS1D &res, const UTL::UnsignedS1D &val);

    void AddResult(int index, const UTL::TM_RESULT &res);
    void AddResult(int index, const UTL::TM_RESULT &res, const double &val);
    void AddResult(int index, const UTL::TM_RESULT &res, const int &val);
    void AddResult(int index, const UTL::TM_RESULT &res, const unsigned int &val);
    void AddResult(int index, const int *pins, int npins, const UTL::TM_RESULT *res, int nres, const double *values, int nvals);
    void AddResult(int index, const int *pins, int npins, const UTL::TM_RESULT *res, int nres, const int *values, int nvals);
    void AddResult(int index, const int *pins, int npins, const UTL::TM_RESULT *res, int nres, const unsigned int *values, int nvals);

    const UTLTsrBase *GetSiteRec(int index) const;
private:
    bool Resize(int len);
    std::vector<UTLTsrBase *> Recs;
    template<class T>
    inline void AddResultImpl(int index, const UTL::PinML &pins, const UTL::TMResultS1D &res, const T & val);

};

// ***************************************************************************** 
// Head of the TSR database

class UTLTsrDatabase {
public:
    UTLTsrDatabase();
    UTLTsrDatabase(const UTLTsrDatabase &);
    ~UTLTsrDatabase();
    UTLTsrDatabase &operator = (const UTLTsrDatabase &);

    void Reset();					// reset all data
    void ResetLastResults();
    void AddResult(const UTL::IntS &test_num, const UTL::StringS &test_text, const UTL::TMResultM &res);
    void AddResult(const UTL::IntS &test_num, const UTL::StringS &test_text, const UTL::TMResultM &res, const UTL::FloatM &val);
    void AddResult(const UTL::IntS &test_num, const UTL::StringS &test_text, const UTL::TMResultM &res, const UTL::IntM &val);
    void AddResult(const UTL::IntS &test_num, const UTL::StringS &test_text, const UTL::TMResultM &res, const UTL::UnsignedM &val);
    void AddResult(const UTL::IntS &test_num, const UTL::StringS &test_text, const UTL::PinML &pins, const UTL::TMResultM1D &res, const UTL::FloatM1D &val);
    void AddResult(const UTL::IntS &test_num, const UTL::StringS &test_text, const UTL::PinML &pins, const UTL::TMResultM1D &res, const UTL::IntM1D &val);
    void AddResult(const UTL::IntS &test_num, const UTL::StringS &test_text, const UTL::PinML &pins, const UTL::TMResultM1D &res, const UTL::UnsignedM1D &val);
    void AddResult(const UTL::IntS &test_num, const UTL::StringS &test_text, const UTL::TMResultM &res, const UTL::FloatM &val, const UTL::StringS &pin_name);

    bool GetTSREnable() const;
    void SetUserEnable(bool enable, bool use_default);
    void SetSystemEnable(bool enable);

    int StuffData(UTL::TSRInfoStruct &Info);

    static UTLTsrDatabase &GetTSR();
    static bool DefaultTestText(const char *test_text, std::string &str);				// will generate the LTXC default TestText string
    
    static bool DefaultTestText(const char *test_text, const UTL::PinML &pins, std::string &str);	// will generate the LTXC default TestText string
    
    static UTL::StringS GetPinName(const UTL::PinML &pins);

private:
    boost::container::flat_map<int, int> Lookup;
    std::vector<UTLTsrNode> TSRInfo;
    std::vector<UTLTsrSiteDatabase> Sites;
    int Enable;

    int GetIndex(int test_num, const char *test_text);
    int GetIndex(int test_num, const char *test_text, const char *pin_name);
};


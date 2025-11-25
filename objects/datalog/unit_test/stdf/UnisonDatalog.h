#ifndef UNISON_DATALOG_H
#define UNISON_DATALOG_H

#include <DatalogMethod.h>


class BothDlogMethod : public UTL::DatalogMethod 
{
public:
    BothDlogMethod();
    virtual ~BothDlogMethod();

private:
	UTL::DatalogAttribute MultiSite;
	UTL::DatalogAttribute TestSummary;
	UTL::DatalogAttribute Scaling;

	UTL::DatalogData *StartOfTest(const UTL::DatalogBaseUserData *);
	UTL::DatalogData *ParametricTest(const UTL::DatalogBaseUserData *);
	UTL::DatalogData *EndOfTest(const UTL::DatalogBaseUserData *);
};

class DlogDataPTR : public UTL::DatalogData 
{
public:
    DlogDataPTR(int slot);
    ~DlogDataPTR();

    virtual void Format(const char *format, bool, std::ostream &output);
private:
    int execSlot;
};

class DlogDataSOT : public UTL::DatalogData 
{
public:
    DlogDataSOT(int slot);
    ~DlogDataSOT();

    virtual void Format(const char *format, bool, std::ostream &output);
private:
    int execSlot;
};

class DlogDataEOT : public UTL::DatalogData 
{
public:
    DlogDataEOT(int slot);
    ~DlogDataEOT();

    virtual void Format(const char *format, bool, std::ostream &output);
private:
    int execSlot;
};

#endif


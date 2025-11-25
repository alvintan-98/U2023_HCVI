//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYPAS__H__
#define __HDVI_CSCHDVIVERIFYPAS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class CSCHDVIVerifyPAS:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	CSCHDVIVerifyPAS();
	~CSCHDVIVerifyPAS() {}
//	Overrided:
	virtual void registerTask()
	{
	}

	virtual bool test();
	virtual void UpdateCharParams();

	// functions to enable and disable the quickcheck mode
	void enableQuickCheck() { m_isQuickCheckEnabled = true; };
	void disableQuickCheck() { m_isQuickCheckEnabled = false; };
	bool isQuickCheckEnabled() { return m_isQuickCheckEnabled; };

private:
	CSCDMMInterface * m_meter;

	bool VerifyPAS(int iChannel, double FvRange, signed int TestNumber, double dblLimit);
#ifdef PAS_DIRECT
	bool VerifyPASDirect(int iPASChannel,double FvRange, signed int TestNumber);
#endif
	csc::UINT32 getJupiterPasCalTemperature(int iChannel, int PasRange);

	bool m_isQuickCheckEnabled;
	bool m_UseAgilent;
	bool m_Use20TP;

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();

	//get limits
	double m_arrLimitTable[2][2];
	/*
	 *    | PAS | PAS Baseline
	 * 3V | x   | x
	 * 6V | x   | x
	 */
};

class CSCHDVIVerifyPAS_QuickCheck:
	public CSCHDVIVerifyPAS
{
public:
	CSCHDVIVerifyPAS_QuickCheck():CSCHDVIVerifyPAS(){ }
	~CSCHDVIVerifyPAS_QuickCheck() { }

	// Overrided:
	virtual void registerTask()
	{
	};

	virtual void UpdateCharParams(){}
	virtual bool test()
	{
		enableQuickCheck();
		CSCHDVIVerifyPAS::test();
		return result();
	}

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_CSCHDVIVERIFYVFVM__H__

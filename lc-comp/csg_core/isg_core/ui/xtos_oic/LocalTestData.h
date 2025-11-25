#pragma once

// The intention of this class is to have a single point of access to read and
// update the test data to make it more simple and easier to maintain and understand.

class CLocalTestData
{
protected:
	int modeCode;
	int activeSites;
	CString LotID;
	int totalPassed;
	int totalTested;
	int loadedCode;
	int lotSize;
	CTime currentTestTime;
	CTime avgTestTime;
	int yieldSiteSoftAmount[32];
	int yieldSiteHardAmount[32];

public:
	CLocalTestData(void);
	~CLocalTestData(void);
};

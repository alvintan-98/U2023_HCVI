//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Cheng-Wei Lee
// Module: CSCHDVICleanUp.cpp
// Created: June 26, 2012
// Description:
//             Implementation of class for clean up to guarantee the instrument under
//             usable condition. There is no reset or initial function called because
//             the base class alreay does it.
//
// History:
//            2012/06/26  -cwl- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <string>
#include "CSCHDVICleanUp.h"
#include <cmath>

#include "PhxUtils.h"

#define __CSCHDVIVERSION "$Rev: 100 $"

extern DiagRegistry localRegistry[];

CSCHDVICleanUp::CSCHDVICleanUp() 
{
	CSCHDVITaskBase::enableBoardsParallel();
}

std::string CSCHDVICleanUp::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVICleanUp::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVICleanUp::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

void CSCHDVICleanUp::UpdateCharParams()
{
}

bool CSCHDVICleanUp::test()
{
	const char *testName = "HDVI Clean Up Test";

	bool bPassFail = keTR_PASSED;

	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	for (int iBoard=0; iBoard<boardCount();iBoard++)
	{
		setBoardActive(iBoard);
		m_dlog->DLogPassMessage(slot(), 0, 0, "Clean up is done.", "");
	}

	return bPassFail; 
}


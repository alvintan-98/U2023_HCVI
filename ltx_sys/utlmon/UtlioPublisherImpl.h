#pragma once

#include <vector>

#include "uxi/UxiInternal.h"

//-----------------------------------------------------------------------------
//
// This class implements the UtlioPublisherServant servant.
//
//-----------------------------------------------------------------------------
class UtlioPublisherImpl : public LTXC::UxiUtils::UtlioPublisherServant
{
public:
	UtlioPublisherImpl(char* testerName) : testerName(testerName) {}
	
    virtual void subscribeErrorRespnse(const LTXC::Uipc::Object &subscriber);
    virtual void unsubscribeErrorRespnse(const LTXC::Uipc::Object &subscriber);

    void errorResponse(int32_t mtype, int32_t buttonType, int8_t mtext);

private:
    char* testerName;
	typedef std::vector<LTXC::UxiUtils::UtlioSubscriber> UtlioSubscribers; 
	UtlioSubscribers subscribers;

    int32_t m_mtype;
    int32_t m_buttonType;
    int8_t m_mtext;
};



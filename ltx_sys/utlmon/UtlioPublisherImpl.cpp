#include <algorithm>

#include "UtlioPublisherImpl.h"

#if 0
#define UtlioPublisher_ALL
#else
//#define UtlioPublisher_subscribeErrorRespnse
//#define UtlioPublisher_unsubscribeErrorRespnse
//#define UtlioPublisher_ErrorResponse
#endif

void UtlioPublisherImpl::subscribeErrorRespnse(const LTXC::Uipc::Object &subscriber)
{
#if defined(UtlioPublisher_ALL) || defined(UtlioPublisher_subscribeErrorRespnse)
    stringstream str; 
    str << "UtlioPublisher_subscribeErrorRespnse " << subscriber << endl;
    const char* ch = str.str().c_str();
    TSC_LOG << ch << endl;
#endif

    if (find(subscribers.begin(), subscribers.end(), subscriber) == subscribers.end())
        subscribers.push_back(subscriber);
}


void UtlioPublisherImpl::unsubscribeErrorRespnse(const LTXC::Uipc::Object &subscriber)
{
#if defined(UtlioPublisher_ALL) || defined(UtlioPublisher_unsubscribeErrorRespnse)
    stringstream str; 
    str << "UtlioPublisher_unsubscribeErrorRespnse " << subscriber << endl;
    const char* ch = str.str().c_str();
    TSC_LOG << ch << endl;
#endif

    auto it = find(subscribers.begin(), subscribers.end(), subscriber);

    if ( it != subscribers.end())
        subscribers.erase(it);
}

void UtlioPublisherImpl::errorResponse(int32_t mtype, int32_t buttonType, int8_t mtext)
{
	for (auto it = subscribers.begin(); it != subscribers.end(); it++)
	{
		try
		{
#if defined(UtlioPublisher_ALL) || defined(UtlioPublisher_ErrorResponse)
    stringstream str; 
    str << "UtlioPublisher_ErrorResponse " << *it << " " << mtype << " " << buttonType << " " << mtext  << endl;
    const char* ch = str.str().c_str();
    TSC_LOG << ch << endl;
#endif
			it->errorResponse(mtype, buttonType, mtext); 
		}
		catch (std::exception &exp)
		{
            subscribers.erase(it--);
		}
	}
}



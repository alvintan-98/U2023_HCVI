#include "trace.h"
#include "ltxContext.h"

void ltxContext::FSMError(const char * a, const char * b)
{
	trace(TRACEERR, "%s %s", a, b);
}

void 
ltxContext::handleResume
(
	void
)
{
}

void 
ltxContext::handleRestart
(
	void
)
{
	m_pClient->handleRestart();
}

void 
ltxContext::reportTSEMChange
(
	int					iOld,
	int					iNew,
	int					iEvent
)
{
	m_pClient->reportTSEMChange(iOld, iNew, iEvent);
}


void
ltxContext::setClient
(
	CClientIf *			pClient
)
{
	m_pClient = pClient;
}


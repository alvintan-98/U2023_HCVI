
// CSCDpin96Exceptions.h
// November 19, 2008 Kurt Bunce
// 
// Support routines Handling DTS errors.
// 
#if !defined( __CSC_DPIN96_EXCEPTIONS_H__ )
#define __CSC_DPIN96_EXCEPTIONS_H__

#include "dcTaskBase.h"
#include "CErrorException.h"

namespace CSC
{
    namespace Diag
    {
CSC_DEFINE_EXCEPTION(CSCBadChannelException, CSCErrorException)

class CSCPromptingThrower
{
    CTaskBase *m_pBase;
public:
    CSCPromptingThrower(CTaskBase *pBase);
    void prompt (const char *msg);
    void promptChannel (const char *msg);
};

    } // namespace Diag
} // namespace CSC

#endif // __CSC_DPIN96_EXCEPTIONS_H__

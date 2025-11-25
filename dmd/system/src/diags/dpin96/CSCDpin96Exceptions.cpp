
// CSCDpin96Exceptions.cpp
// November 19, 2008 Kurt Bunce
// 
// Support routines Handling DTS errors.
// 
#include "CSCDpin96Exceptions.h"

using namespace CSC::Diag;

CSC_DEFINE_EXCEPTION(CSCDpin96DTSErrorException, CSCErrorException)

void CSCPromptingThrower::promptChannel (const char *msg)
{
    std::stringstream os;
    os << msg << "\nCable Connected ? Yes-repeat chan No-abort Cancel-skip to next channel";
    switch ( m_pBase->GetAnswer 
            (os.str().c_str(), keDlgType_YESNOCANCEL, keDC_CANCEL))
    {
    case  keDC_YES : return;
    case keDC_NO : THROW_FORMAT (CSCDpin96DTSErrorException (msg));
    default : 
    case keDC_CANCEL : throw CSCBadChannelException(msg) ;
    }
}
void CSCPromptingThrower::prompt (const char *msg)
{
    switch ( m_pBase->GetAnswer (msg, keDlgType_OKCANCEL, keDC_CANCEL)) 
    {
    default : 
    case  keDC_OK : return;
    case keDC_CANCEL : THROW_FORMAT (CSCDpin96DTSErrorException (msg));
    }
}
CSCPromptingThrower::CSCPromptingThrower (CTaskBase *pBase)
{
    m_pBase = pBase;
}

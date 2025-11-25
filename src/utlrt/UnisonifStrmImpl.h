#include "uii/UxiInternal.h"


//-----------------------------------------------------------------------------
//
// This class implements the DatalogControlServant servant.
//
//-----------------------------------------------------------------------------

class UnisonifIoStreamImpl : public LTXC::Uii::UnisonifIoStreamServant
{
public:
    virtual void addClient(std::string &&clientName, LTXC::Uii::IOType ioType) override;
    virtual void delClient(std::string &&clientName, LTXC::Uii::IOType ioType) override;
};


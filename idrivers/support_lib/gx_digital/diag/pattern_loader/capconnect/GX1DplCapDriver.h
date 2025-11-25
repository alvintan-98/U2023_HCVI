#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmos/cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace GX1DiagPatPsr {

	  class LoadCap : public Cosmos::CapDriver {

	    std::string _currLoadFile;
	    std::string _currSeqName;
	    std::string _currLoadRsrc;
	    double _runTimeout;

	  public:
	    //----------------------------------------------------
	    // All access is thru registered cap interface which is
	    //  managed by our Factory which is only object with access.
	    class Factory : public Cosmos::CapFactory {
	    public:
	      Factory(); // Only supported as singleton, exception otherwise.
	      ~Factory() { _cleanUp(); }

	      Cosmos::CapImpl::DriverDesc const &getDescription() const;
	      LoadCap *driverTokenHandler(Cosmos::CapContext &, Cosmos::CapImpl::CallBack *);
	      void doInit(Cosmos::CapContext &ccxt) {doReset(ccxt);}
	      void doReset(Cosmos::CapContext &) {}

	    private: // Disallow any copies.
	      Factory(Factory const &);
	      Factory &operator=(Factory const &);
	    };

	  private:
	    LoadCap(Cosmos::CapContext &);

	    void getLoadFile(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
	    void setLoadFile(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
	    void getLoadRsrc(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
	    void setLoadRsrc(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
	    void getSeqName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
	    void setSeqName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
	    void setRunTime(const Cosmos::Token&, double, Cosmos::CapContext&, bool);
	    void getRunTime(const Cosmos::Token&, double&, Cosmos::CapContext&);
	    void setFlag(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
	    void clearFlag(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
	    // Invoke methods.
	    void doLoad(Cosmos::Token const &, Cosmos::CapContext &);
	    void doStart(Cosmos::Token const &, Cosmos::CapContext &);
	    void doResume(Cosmos::Token const &, Cosmos::CapContext &);
	    void doWait(Cosmos::Token const &, Cosmos::CapContext &);
	    void doStop(Cosmos::Token const &, Cosmos::CapContext &);
	    void doUnload(Cosmos::Token const &, Cosmos::CapContext &);

	  private: // Disallow copies of any kind.
	    LoadCap(const LoadCap&);
	    LoadCap &operator=(const LoadCap&);
	  };
	}
}

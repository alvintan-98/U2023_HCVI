#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmos/cap/worker/driver/CapFactory.h"
#include "../GX1DiagTimingRec.h"
#include "../GX1DiagPatternRec.h"

namespace LTXC
{
	namespace GX1DiagPatPsr {

	  class FileCap : public Cosmos::CapDriver {

	    std::string _currPattFile;

	  public:
	    //----------------------------------------------------
	    // All access is thru registered cap interface which is
	    //  managed by our Factory which is only object with access.
	    class Factory : public Cosmos::CapFactory {
	    public:
	      Factory(); // Only supported as singleton, exception otherwise.
	      ~Factory() { _cleanUp(); }

	      Cosmos::CapImpl::DriverDesc const &getDescription() const;
	      FileCap *driverTokenHandler(Cosmos::CapContext &, Cosmos::CapImpl::CallBack *);
	      void doInit(Cosmos::CapContext &ccxt) {doReset(ccxt);}
	      void doReset(Cosmos::CapContext &) {}

	    private: // Disallow any copies.
	      Factory(Factory const &);
	      Factory &operator=(Factory const &);
	    };

	  private:
	    FileCap(Cosmos::CapContext &);

	    void getPattFile(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
	    void setPattFile(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
	    // Invoke methods.
	    void doParse(Cosmos::Token const &, Cosmos::CapContext &);
	    void doAbort(Cosmos::Token const &, Cosmos::CapContext &);

	  private: // Disallow copies of any kind.
	    FileCap(const FileCap&);
	    FileCap &operator=(const FileCap&);
	  };

	  class PattCap : public Cosmos::CapDriver {

	    std::string _currPattName;
	    std::string _currSeqName;
	    const GX1DiagPatternRec *_pattRec;

	  public:
	    //----------------------------------------------------
	    // All access is thru registered cap interface which is
	    //  managed by our Factory which is only object with access.
	    class Factory : public Cosmos::CapFactory {
	    public:
	      Factory(); // Only supported as singleton, exception otherwise.
	      ~Factory() { _cleanUp(); }

	      Cosmos::CapImpl::DriverDesc const &getDescription() const;
	      PattCap *driverTokenHandler(Cosmos::CapContext &, Cosmos::CapImpl::CallBack *);
	      void doInit(Cosmos::CapContext &ccxt) {doReset(ccxt);}
	      void doReset(Cosmos::CapContext &) {}

	    private: // Disallow any copies.
	      Factory(Factory const &);
	      Factory &operator=(Factory const &);
	    };

	  private:
	    PattCap(Cosmos::CapContext &);

	    void getVectorImage(const Cosmos::Token&, Cosmos::ArrayOfInt&, int addr, int len, Cosmos::CapContext&);
	    void getNumVectors(const Cosmos::Token&, int&, Cosmos::CapContext&);
	    void getLabelAddresses(const Cosmos::Token&, Cosmos::ArrayOfInt&, int addr, int len, Cosmos::CapContext&);
	    void getLabelNames(const Cosmos::Token&, Cosmos::ArrayOfString&, int addr, int len, Cosmos::CapContext&);
	    void getCurrPattern(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
	    void setCurrPattern(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
	    void getPatternList(const Cosmos::Token&, Cosmos::ArrayOfString&, int addr, int len, Cosmos::CapContext&);
	    void getCurrSequence(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
	    void setCurrSequence(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
	    void getSequenceList(const Cosmos::Token&, Cosmos::ArrayOfString&, int addr, int len, Cosmos::CapContext&);
	    void getLoadAddr(const Cosmos::Token&, int&, Cosmos::CapContext&);
	    void getSeqStart(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
	    void getSeqEnd(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	  private: // Disallow copies of any kind.
	    PattCap(const PattCap&);
	    PattCap &operator=(const PattCap&);
	  };

	  class TimeCap : public Cosmos::CapDriver {

	    int _currChan;
	    TimingMarker _currMarker;

	  public:
	    //----------------------------------------------------
	    // All access is thru registered cap interface which is
	    //  managed by our Factory which is only object with access.
	    class Factory : public Cosmos::CapFactory {
	    public:
	      Factory(); // Only supported as singleton, exception otherwise.
	      ~Factory() { _cleanUp(); }

	      Cosmos::CapImpl::DriverDesc const &getDescription() const;
	      TimeCap *driverTokenHandler(Cosmos::CapContext &, Cosmos::CapImpl::CallBack *);
	      void doInit(Cosmos::CapContext &ccxt) {doReset(ccxt);}
	      void doReset(Cosmos::CapContext &) {}

	    private: // Disallow any copies.
	      Factory(Factory const &);
	      Factory &operator=(Factory const &);
	    };

	  private:
	    TimeCap(Cosmos::CapContext &);

	    void getTimingImage(const Cosmos::Token&, Cosmos::ArrayOfInt&, int addr, int len, Cosmos::CapContext&);
	    void setCurrChan(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
	    void setCurrMrkr(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
	    void getCurrChan(const Cosmos::Token&, int&, Cosmos::CapContext&);
	    void getCurrMrkr(const Cosmos::Token&, int&, Cosmos::CapContext&);
	    //	    void getTimingList(const Cosmos::Token&, Cosmos::ArrayOfString&, int addr, int len, Cosmos::CapContext&);

	  private: // Disallow copies of any kind.
	    TimeCap(const TimeCap&);
	    TimeCap &operator=(const TimeCap&);
	  };
	}
}

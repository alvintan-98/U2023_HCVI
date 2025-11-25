#ifndef CSCEVENTSOURCE_H_HEADER_INCLUDED
#define CSCEVENTSOURCE_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCEventSource.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       07/24/06
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Class representing event source.
//
//--------------------------------------------------------------

#include "CscDmdApi.h"
#include <string>
#include <vector>
#include <map>

class CSCEvtExprBase;

//##Documentation
//## Class representing event source.
class CSCEventSource
{
public:
    //##Documentation
    //## Copy constructor.
    CSCEventSource(const CSCEventSource& src);

    //##Documentation
    //## Constructor for per-site path.
    CSCEventSource(const std::string& sSigName, const CSC::DMD::CSCEventType eventType, 
        const unsigned long site);

    //##Documentation
    //## Constructor for all sites path.
    CSCEventSource(const std::string& sSigName, const CSC::DMD::CSCEventType eventType);

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    //##Documentation
    //## Constructor. This is internal method and is not ment to be used by a user.
    CSCEventSource(CSCEvtExprBase* pExpr);

    //##Documentation
    //## Destructor.
    virtual ~CSCEventSource();

    //##Documentation
    //## Return expression pointer. This is internal method and is not ment to be used by a user.
    const CSCEvtExprBase* getSrcExpr() const { return m_pSrcExpr; }

    //##Documentation
    //## Resolves signal to channel or specified site. This is internal method and is not ment to be used by a user.
    CSCEvtExprBase* resolve(const unsigned long site);
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    //##Documentation
    //## Logical AND operator.
    CSCEventSource operator & (const CSCEventSource& c);

    //##Documentation
    //## Logical OR operator.
    CSCEventSource operator | (const CSCEventSource& c);

    //##Documentation
    //## Logical NOT operator.
    CSCEventSource operator! ();

    //##Documentation
    //## Logical AND operator with assignment.
    void operator &= (const CSCEventSource& c);

    //##Documentation
    //## Logical OR operator with assignment.
    void operator |= (const CSCEventSource& c);

    //##Documentation
    //## Assignment operator.
    void operator = (const CSCEventSource& c);

    //##Documentation
    //## Output stream operator.
    friend std::ostream& operator << (std::ostream& out, const CSCEventSource& c);

    //##Documentation
    //## Print function.
    virtual void print(std::ostream& out) const;

private:
    //##Documentation
    //## Initialization function.
    void init(const std::string& sSigName, const CSC::DMD::CSCEventType eventType,
        const unsigned long site);

    //##Documentation
    //## Expression pointer. This is internal member and is not ment to be used by a user.
    CSCEvtExprBase* m_pSrcExpr;
};

#endif /* CSCEVENTSOURCE_H_HEADER_INCLUDED */


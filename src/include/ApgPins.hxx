#ifndef APGPINS_H
#define APGPINS_H
 
#include <algorithm>
#include <vector>
#include <string>

#include "evIterator.hxx"

using namespace std;

// Store APG data field, pgid, and micro-instructions in an easy-to-sort collection. 
// Used to manage the writing the APG D,E,F,G uinst in an efficient order.
class ApgPins
{
public:
    ApgPins(char field, int32 pgid, int16* inst)
	: m_field(field)
	, m_pgid(pgid)
	, m_inst(inst)
	, m_numPins(0)
    {
	TPAPinIterator PinLoop (m_pgid);
	int Pin;
	while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
	    TPASinglePinIterator SLoop (Pin);
	    int32 TestPin;
	    while((TestPin = SLoop.Next ()) != TR_NULL_PIN) {
		m_numPins++;
	    }
	}
    }

    ~ApgPins() {} // Caller is responsible for deallocation

    bool operator< (const ApgPins& rhs) const { 
	return m_field < rhs.m_field; // alphabetical order by field
    }

    char GetField() const { 
	return m_field; 
    }

    int32 GetPgid() const { 
	return m_pgid; 
    }

    int16* GetInst() const { 
	return m_inst; 
    }

    int GetNumPins() const { 
	return m_numPins; 
    }
    
private:
    char m_field;
    int  m_pgid;
    int  m_numPins;
    int16* m_inst;
};

bool ApgPinsReverseCompare( const ApgPins& a, const ApgPins& b )
{
    return a.GetNumPins() > b.GetNumPins();
}

#endif /* APGPINS_H */












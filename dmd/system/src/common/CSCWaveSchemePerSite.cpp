#include "CSCWaveSchemePerSite.h"

using namespace std;
using namespace csc;

CSCWaveSchemePerSite::CSCWaveSchemePerSite():
  m_uiSite(0),
  m_dPeriodResolution(0),
  m_pCycleCollection(0),
  m_usrStartCyc(0),
  m_usrEndCyc(0)
{

}


CSCWaveSchemePerSite::CSCWaveSchemePerSite( CSCWaveSchemePerSite & src )
{
  m_pCycleCollection = new CSCWaveSchemeCycleCollection();
  m_uiSite = src.m_uiSite;
  m_dPeriodResolution = src.m_dPeriodResolution;
  *m_pCycleCollection  = *(src.m_pCycleCollection);
  m_usrStartCyc=src.m_usrStartCyc;
  m_usrEndCyc=src.m_usrEndCyc;

}

CSCWaveSchemePerSite::~CSCWaveSchemePerSite()
{
  if( m_pCycleCollection ) {
    delete m_pCycleCollection;
    m_pCycleCollection = 0;
  }
}

CSCWaveSchemePerSite & CSCWaveSchemePerSite::operator = (CSCWaveSchemePerSite & src )
{
  if( &src != this ) {
    if( m_pCycleCollection ) {
      delete m_pCycleCollection;
    }
    m_pCycleCollection = new CSCWaveSchemeCycleCollection();
    m_uiSite = src.m_uiSite;
    m_dPeriodResolution = src.m_dPeriodResolution;
    *m_pCycleCollection  = *(src.m_pCycleCollection);
    m_usrStartCyc=src.m_usrStartCyc;
    m_usrEndCyc=src.m_usrEndCyc;
  }
  return *this;
}

void CSCWaveSchemePerSite::setCycleCollection( CSCWaveSchemeCycleCollection *pCycCollection ){
  if( m_pCycleCollection ) {
    delete m_pCycleCollection;
  }
  //m_pCycleCollection = new CSCWaveSchemeCycleCollection();
  m_pCycleCollection = pCycCollection;

}

CSCWaveSchemePerEvent* CSCWaveSchemePerSite::getLastEvent( csc::CycleCount currCyc,
							   csc::SignalID sigID,
							   csc::SignalID elemID,
							   csc::keTG_Edge currEdge )
{
  if( m_pCycleCollection ) {
    return (m_pCycleCollection->getLastEvent( currCyc, sigID, elemID, currEdge ));
  }
  return 0;
}


ostream& operator << (ostream&os, CSCWaveSchemePerSite &obj)
{
  ios:: fmtflags iosFlags = os.flags(ios::internal| ios::hex| ios::showbase );
  char cFill = os.fill('0');

  os << "</CSCWaveSchemePerSite" << endl;
  os << "site=" << obj.m_uiSite << endl;
  os << "Period Resolution=" << obj.m_dPeriodResolution << endl;
  os << "Usr StartCyc=" <<obj.m_usrStartCyc << endl;
  os << "Usr EndCyc=" << obj.m_usrEndCyc << endl;
  if( obj.m_pCycleCollection != 0 ){
    os << *(obj.m_pCycleCollection);
  }
  os << "/>" << endl;

  // restore stream
  os.fill(cFill);
  os.flags(iosFlags);

  return os;
}

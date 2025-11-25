//_____________________________________________________________________________
//
//  Copyright(c) LTX - Credence 2008
//
//  Version:        1.0
//
//  Date:           Nov 2008
//
//_____________________________________________________________________________
//

#include "TimingCalLoadboardContainer.h"
#include <iostream>

using namespace CSC::DMD::CalManager;

SlotDeltaContainer::SlotDeltaContainer() :
  m_deltaValueTimeScale(1e-9) // nano seconds
{
}

SlotDeltaContainer::~SlotDeltaContainer()
{
  slotDeltaValues.clear();
}


#pragma once

#include "cap/area/CapArea.h"
#include <string>

using namespace std;

class SmcPreferencesClient
{
public:
	// Constructor
	SmcPreferencesClient();

	// Destructor
	virtual ~SmcPreferencesClient();

	static SmcPreferencesClient& getInstance();

    // These function can are to get/set Preference option's values
    bool SetDLogUseTargetInSim( bool bValue);

private:
    LTXC::Cosmos::CapArea::Pointer CapGuiPreferencesArea;

	SmcPreferencesClient(const SmcPreferencesClient& src);
	SmcPreferencesClient& operator=(const SmcPreferencesClient& src);
};



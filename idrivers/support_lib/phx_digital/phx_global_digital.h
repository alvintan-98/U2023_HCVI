// ***************************************************************************** 
// File: phx_global_digital.h
// Global information needed for the global_phx_digital to understand what digital
// instruments and features are participating in the current test program.
// ***************************************************************************** 

#include <vector>
#include "dev/UTL_ModelSupport.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC {

// ***************************************************************************** 
// GlobalPhxDigital class

class GlobalPhxDigital {
public:
	// singleton for accessing this global class
    static GlobalPhxDigital *instance();
	// upon load of the Adapterboard, report usage
    void ReportProgramPins(const utl_IPinML &pins);
	// upon update report setup id, to get pins
    void ReportSetupPins(unsigned int setup_id);

	// Activate a setup
    void SetActiveSetup(unsigned int setup_id);
	// Deactivate, return to test program setup
    void ResetActiveSetup();

	// Identify if global moon alignment is needed
    bool GlobalMoonAlignNeeded() const;
	// Identify if markers need to be updated
    bool MarkerUpdateNeeded() const;
	// return a copy of the type drivers for current context
    std::vector<UTL_DRIVER *> GetTypeDrivers() const;

	// Set indicates that dependent DDS has changed
    void SetDDSChangeFlag();
	// Reset after moon align is executed
    void ResetDDSChangeFlag();

	// Set indicates markers have changed
    void SetMarkerChangeFlag();
	// Reset marker change flag
    void ResetMarkerChangeFlag();

        // Control methods for the NeedsRetry flag
    void SetNeedsRetry(bool flag);
    bool GetNeedsRetry() const;
        // Control methods for the RetryCounter integer
    void SetRetryCounter(int value);
    int GetRetryCounter() const;


	// Speed License check
    bool NeedSpeedLicenseCheck() const;
    void SetSpeedLicenseCheck(bool ena);

    // System wide call that will launch all digital instruments to invoke
    // their reset / training after a change in RefClk50
    void SystemResetPll();

    // System wide call that will launch all digital instruments to invoke
    // their check-and-clear of a potential lock condition
    bool SystemCheckPll();

private:
    std::map<int, std::vector<UTL_DRIVER *> > SetupTypeDrivers;	// list of type digital drivers for specific setups
    std::map<int, std::set<int> > SetupDigitalTypes;		// list if digitals types for specific setups
    std::map<int, std::set<int> > SetupSegments;		// list of segments for specific setups
    std::map<int, int> GlobalMoonFlags;				// list of flags to indicate need for global moon alignment
    int ActiveSetupId;						// currently active setup id 
    bool NeedsRetry;                                            // flag set by instrument drivers for requesting retries
    int RetryCounter;                                           // counter used to track the number of retries
    std::set<int> CurrentSegments;				// currently active segments
    bool SpeedLicenseCheck;					// current need for speed license check

    static GlobalPhxDigital *MyInstance;			// global pointer

    GlobalPhxDigital();						// default constructor is private
    ~GlobalPhxDigital();
    bool Configure(int id, const utl_IPinML &pins);		// configuration routine used by Report methods

    GlobalPhxDigital(const GlobalPhxDigital &);			// disabled
    GlobalPhxDigital &operator=(const GlobalPhxDigital &);	// disabled
};

void PhxStartResumeBurst(bool executingKAP = false);

};	// namespace LTXC

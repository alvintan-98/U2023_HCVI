#ifndef EVTPA_SYNC_HXX
#define EVTPA_SYNC_HXX
/* currently only two tpa is in action so this will be geared toward two TPA */


#define TPA_SYNC_CLEAR 			-1
#define TPA_PAUSED 			-2
 
class evTPA_Sync {
    private:
	signed int Flag;

    public:
	// please note! This class cannot be new'd or created in the stack!
	// It must be a declared variable in global or static space!
	evTPA_Sync();
	~evTPA_Sync();

	signed int Check();	// Read the other tpa's flag and return that value

	static void ClearSimulatedFlags();
};


#endif

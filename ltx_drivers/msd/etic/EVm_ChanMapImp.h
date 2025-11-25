#ifndef EVM_CHANMAPIMP_H
#define EVM_CHANMAPIMP_H

class EV_Pgid;

EV_Pgid MSDCreateTmpPgid();
EV_Pgid MSDCreatePgid();


// The LockPgid/UnlockPgid are meaningful only in TestScape
// because it does not allow direct modification of persistent pgid contents
void MSDLockPgid(EV_Pgid& pgid);
void MSDUnlockPgid(EV_Pgid& pgid);

EV_Pgid MSDFindPgidByName(const char* name);
//EV_Pgid MSDPinValueToPgid(unsigned long value);

// void RegisterTmpPgid(EV_Pgid pgid);
// bool IsRegisteredTmpPgid(EV_Pgid pgid);
// void UnregisterTmpPgid(EV_Pgid pgid);

// Straight deallocate, no checks
void MSDDeallocatePgid(EV_Pgid pgid);

// Deallocate only if listed as temporary pgid
// void MSDDeallocateTmpPgid(EV_Pgid pgid);


#endif // EVM_CHANMAPIMP_H

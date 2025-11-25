#ifndef __SMC_USER_ACCESS_POLICY__H__
#define __SMC_USER_ACCESS_POLICY__H__

// SMC access code mask bits (Each value must represent an appropriate (single!) bit
#define SMC_ACCESS_ALLOW_CALIBRATION      0x00000001
#define SMC_ACCESS_GUARD_BAND_CONTROL     0x00000002

#define SMC_ACCESS_MINIMAL                0x00000000   // not necessarily be 0. Can be a combination of rights above.


class CSMCAccessRights
{
    unsigned int m_AccessCode;
public:
    enum 
    {
        keRight_AllowCalibration,   // = 0
        keRight_GuardBandControl,   // = 1

        keRight_Total   // Total value of access level fetures
    } teAccessCode;
    
    CSMCAccessRights();
    virtual ~CSMCAccessRights();

    unsigned int InitAccessCodes();
    bool GetAccessRight(unsigned int mask)  {  return (m_AccessCode & mask) == mask; }

    // The purpose of that function is to inform a developers about conflicting entries by generating an assert
    void CheckAccessRightsDefTable();  // not implemented yet!

    // returns string in pBuffer (must be allocated no less than 14 bytes there)
    static void GenerateAccessRightsString(char* pBuffer, unsigned int maskAccessCodes, int versionHi = 1, int versionLo = 0);

protected:
    void ResetAccessRights();
    unsigned int InitCalPermission();  // decides SMC_ACCESS_ALLOW_CALIBRATION right
    unsigned int GetCodesFromEnvironmentVariable(); // decides rights got from environment variable
};

#endif   //  __SMC_USER_ACCESS_POLICY__H__

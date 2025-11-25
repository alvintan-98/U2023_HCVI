#ifndef _CSCProduction_defs_
#define _CSCProduction_defs_
#include <string>

namespace CSC {
const std::string SetupTime             = "Setup Time";
const std::string StartTime             = "Start Time";
const std::string StopTime              = "Stop Time";
const std::string RetestCode            = "Retest code";
const std::string LotID                 = "Lot ID";
const std::string StationNumber         = "Station Number";
const std::string TestMode              = "Test Mode code";
const std::string ProtectionCode        = "Protection code";
const std::string BurninTime            = "Burn-in time";
const std::string CommandModeCode       = "Command mode code";
const std::string PartType              = "Part Type";
const std::string NodeName              = "Node Name";
const std::string TesterType            = "Tester Type";
const std::string JobName               = "Job Name";
const std::string JobRevision           = "Job Revision";
const std::string SublotID              = "Sublot ID";
const std::string OperatorName          = "Operator Name";
const std::string ExecutiveType         = "Test Executive Type";
const std::string ExecutiveVersion      = "Test Executive version";
const std::string TestCode              = "Test Code";
const std::string Temperature           = "Temperature";
const std::string UserText              = "User Text";
const std::string AuxiliaryFile         = "Auxiliary File";
const std::string PackageType           = "Package Type";
const std::string FamilyID              = "Family ID";
const std::string DateCode              = "Date Code";
const std::string TestFacilityID        = "Test Facility ID";
const std::string TestFloorID           = "Test Floor ID";
const std::string ProcessID             = "Process ID";
const std::string OperationFrequency    = "Operation Frequency";
const std::string SpecificationName     = "Specification Name";
const std::string SpecificationVersion  = "Specification Version";
const std::string TestFlowID            = "Test Flow ID";
const std::string TestSetupID           = "Test Setup ID";
const std::string DesignRevision        = "Design Revision";
const std::string EngineeringID         = "Engineering ID";
const std::string ROMCode               = "Rom Code ID";
const std::string TesterSerialNumber    = "Tester Serial Number";
const std::string SupervisorName       = "Supervisor Name";
const std::string HandlerType           = "Handler Type";
const std::string HandlerID             = "Handler ID";
const std::string ProbeCardType        = "Probe Card Type";
const std::string ProbeCardID          = "Probe Card ID";
const std::string LoadBoardType         = "Load Board Type";
const std::string LoadBoardID           = "Load Board ID";
const std::string DIBBoardID            = "DIB Board ID";
const std::string DIBBoardType          = "DIB Board Type";
const std::string CableID               = "Cable ID";
const std::string CableType             = "Cable Type";
const std::string ContactorID          = "Contactor ID";
const std::string ContactorType        = "Contactor Type";
const std::string LaserID               = "Laser ID";
const std::string LaserType             = "Laser Type";
const std::string ExtraID               = "Extra Equipment ID";
const std::string ExtraType             = "Extra Equipment Type";
const std::string MapSize               = "Map Size";
const std::string MapUnits               = "Map Units";
const std::string MapDieHeight          = "Map Die Height";
const std::string MapDieWidth           = "Map Die Width";
const std::string MapOrientation        = "Map Orientation";
const std::string MapCenterX            = "Map Center X";
const std::string MapCenterY            = "Map Center Y";
const std::string MapPositiveX          = "Map Positive X";
const std::string MapPositiveY          = "Map Positive Y";

const int MaxLabelLength = 23;

#define MAX(a,b) (a) > (b) ? (a) : (b)
#define MIN(a,b) (a) < (b) ? (a) : (b)
};
#endif

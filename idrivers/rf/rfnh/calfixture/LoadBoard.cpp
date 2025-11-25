//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LoadBoard.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "LoadBoard.h"
#include "AutoCalLoadBoard.h"
#include <sys/utsname.h>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DECLARATIONS / DEFINITIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern StiTesterApi* tester;
bool PortLookupTableInitializer::m_initialized = false;
static bool eeeo = false; // true to have EnterExit echo to cout
static bool eewf = false;  // true to have EnterExit write a file in /tmp directory
static int numRf16AutoCalThruCombinations = 0;
static int numRf32AutoCalThruCombinations = 0;
static int numCardAutoCalThruCombinations = 0;
static HwgListOf<Dio96KeyedSimpleIntList> rf16AutoCalThruCombinations;
static HwgListOf<Dio96KeyedSimpleIntList> rf32AutoCalThruCombinations;
static HwgListOf<Dio96KeyedSimpleIntList> cardAutoCalThruCombinations;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FindThruCombo
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
static void FindThruCombo(int loopIndex, const HwgListOf<Dio96KeyedSimpleIntList>& combos, int* port1, int* port2)
{
  if ((loopIndex < 0) || (!port1) || (!port2))
    return;
  HwgLinked<Dio96KeyedSimpleIntList>* item;
  for (item = combos.First() ; item && loopIndex ; item = item->Next())
    --loopIndex;
  if (item)
  {
    *port1 = item->List().First()->Int();
    *port2 = item->List().First()->Next()->Int();
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortLookupTableInitializer::InitializeTables
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void PortLookupTableInitializer::InitializeTables(int variation)
{
  // RF16 (8 pairs)
  std::pair<int, int> rf16_pairs[] = { { 1, 2 }, { 3, 4 }, { 5, 6 }, { 7, 8 }, { 9, 10 }, { 11, 12 }, { 13, 14 }, { 15, 16 } };
  numRf16AutoCalThruCombinations = sizeof(rf16_pairs) / sizeof(std::pair<int, int>);
  for (int i = 0 ; i < numRf16AutoCalThruCombinations ; i++)
    rf16AutoCalThruCombinations += Dio96KeyedSimpleIntList(i, Dio96SimpleIntList(Dio96SimpleInt(rf16_pairs[i].first)) + Dio96SimpleIntList(Dio96SimpleInt(rf16_pairs[i].second)));

  // RF32 (52 + 2 pairs)
  std::pair<int, int> rf32_pairs[] = { { 1, 2 }, { 3, 4 }, { 5, 6 }, { 7, 8 }, { 9, 10 }, { 11, 12 }, { 13, 14 }, { 15, 16 }, { 17, 18 }, { 19, 20 }, { 21, 22 }, { 23, 24 }, { 25, 26 }, { 27, 28 }, 
                                       { 29, 30 }, { 31, 32 }, { 1, 10 }, { 3, 12 }, { 5, 14 }, { 7, 16 }, { 17, 26 }, { 19, 28 }, { 21, 30 }, { 23, 32 }, { 2, 3 }, { 1, 4 }, { 6, 7 }, { 5, 8 }, 
                                       { 18, 19 }, { 17, 20 }, { 22, 23 }, { 21, 24 }, { 1, 18 }, { 3, 20 }, { 5, 22 }, { 7, 24 }, { 1, 26 }, { 3, 28 }, { 5, 30 }, { 7, 32 }, { 1, 3 }, { 9, 11 }, 
                                       { 17, 19 }, { 25, 27 }, { 5, 7 }, { 13, 15 }, { 21, 23 }, { 29, 31 }, { 2, 4 }, { 18, 20 }, { 6, 8 }, { 22, 24 } };
  numRf32AutoCalThruCombinations = sizeof(rf32_pairs) / sizeof(std::pair<int, int>);
  for (int i = 0 ; i < numRf32AutoCalThruCombinations ; i++)
    rf32AutoCalThruCombinations += Dio96KeyedSimpleIntList(i, Dio96SimpleIntList(Dio96SimpleInt(rf32_pairs[i].first)) + Dio96SimpleIntList(Dio96SimpleInt(rf32_pairs[i].second)));
  if (variation >= 10)
  {
    std::pair<int, int> rf32_01_pairs[] = { { 2, 8 }, { 4, 6 } };
    int numRf3201AutoCalThruCombinations = sizeof(rf32_01_pairs) / sizeof(std::pair<int, int>);
    for (int i = 0 ; i < numRf3201AutoCalThruCombinations ; i++)
      rf32AutoCalThruCombinations += Dio96KeyedSimpleIntList(numRf32AutoCalThruCombinations + i, Dio96SimpleIntList(Dio96SimpleInt(rf32_01_pairs[i].first)) +
                                                             Dio96SimpleIntList(Dio96SimpleInt(rf32_01_pairs[i].second)));
    numRf32AutoCalThruCombinations += numRf3201AutoCalThruCombinations;
  }

  // CARDINAL (4 pairs)
  std::pair<int, int> card_pairs[] = { { 5, 7 }, { 13, 15 }, { 5, 15 }, { 7, 13 } };
  numCardAutoCalThruCombinations = sizeof(card_pairs) / sizeof(std::pair<int, int>);
  for (int i = 0 ; i < numCardAutoCalThruCombinations ; i++)
    cardAutoCalThruCombinations += Dio96KeyedSimpleIntList(i, Dio96SimpleIntList(Dio96SimpleInt(card_pairs[i].first)) + Dio96SimpleIntList(Dio96SimpleInt(card_pairs[i].second)));
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard Methods
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::CLoadBoard
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
CLoadBoard::CLoadBoard(RF_LBType lbt, const string& pn, const string& ver, LB_TYPE dcvType, int variation = 0) :
   CInventoryTag(pn, pn, ver),
   lbtType(lbt),
   PortLookupTableInitializer(variation)
{
  const string name = DcvLoadboardFeatures::getDescription(dcvType);
  SetName(name);
}

CLoadBoard::CLoadBoard()
{
  CLoadBoard(LB_RF_UNKNOWN, "", "", LB_FOREIGN);
}

CLoadBoard::CLoadBoard(const CLoadBoard& x)
{
  *this = x;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
CLoadBoard& CLoadBoard::operator = (const CLoadBoard& x)
{
  CInventoryTag::operator = (x);
  lbtType = x.lbtType;
  m_CalData = x.m_CalData;
  return *this;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void CLoadBoard::clear()
{
  CInventoryTag::clear();
  lbtType = LB_RF_UNKNOWN;
  m_CalData.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const CSpFarr CLoadBoard::GetPortCalData(unsigned int port0to31) const
{
  return m_CalData.GetSpArr(port0to31);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const CSpFarr CLoadBoard::GetPortCalData(unsigned int porta0to31, unsigned int portb0to31) const
{
  return m_CalData.GetSpArr(porta0to31, portb0to31);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void CLoadBoard::SetAutoLoadBoardContext(RF_LBType autoLoadBoardContext)
{
  // RF16 system and RF16 auto cal fixture
  m_rf16AutoLoadBoardContext = autoLoadBoardContext; // just for legacy rf16 support
  SetType(LB_RF_AUTO); // implied when users set context that it's an auto load board
  ::GetUsbPath(m_rf16UsbDir, sizeof(m_rf16UsbDir)); // call the rf16 version of this
  m_usbDirectory = m_rf16UsbDir;
  m_ports = 0;
  switch(autoLoadBoardContext)
  {
    case LB_RF_SRC:               m_fileType = portToPowerSensor;     break;
    case LB_RF_THRU:              m_fileType = portToPort;            break;
    case LB_RF_10DB:              m_fileType = portToPort10db;        break;
    case LB_RF_OPEN:              m_fileType = portToOpen;            break;
    case LB_RF_SHORT:             m_fileType = portToShort;           break;
    case LB_RF_LOAD:              m_fileType = portTo50ohms;          break;
    case LB_RF_MISMATCH:          m_fileType = portTo75ohms;          break;
    case LB_RF_NOISE_SOURCE_PATH: m_fileType = portToNoiseSource;     break;
    case LB_RF_NOISE_SOURCE_Z:    m_fileType = noiseSourceS11;        break;
    default:                      m_fileType = characterizationError; break;
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void CLoadBoard::Rf32SetCharacterizationFileType(CLoadBoard::CharacterizationFileTypes theType, const char* usbDirectory, int ports)
{
  // RF32 system with either RF16 or RF32 auto cal fixture
  SetType(LB_RF_AUTO); // implied when users call this that it's an auto load board
  m_fileType = theType;
  m_usbDirectory = usbDirectory;
  m_ports = ports;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Loads S-parameters calibration data for 'LB_TYPE' loadboard either
// from its flash or disk depending on corresponding global parameter.
bool CLoadBoard::LoadCalData(bool show_message)
{
  const char* LBCalDataDir = 0;
  std::string prefix;
  switch(m_fileType)
  {
    case portToPowerSensor:           prefix = "RFSRC_";       break;    
    case portToOpen:                  prefix = "RFSTD_A_";     break;    
    case portToShort:                 prefix = "RFSTD_B_";     break;    
    case portTo50ohms:                prefix = "RFSTD_C_";     break;    
    case portTo75ohms:                prefix = "RFSTD_D_";     break;    
    case portToPort:                  prefix = "RFMSP_";       break;    
    case portToPort10db:              prefix = "RFMSA_";       break;    
    case portToNoiseSource:           prefix = "RFNS_";        break;
    case noiseSourceS11:              prefix = "NoiseS11.txt"; break;
    case portToExternalSource:        prefix = "RFSYN_";       break;
    case externalSourceToPowerSensor: prefix = "RFSYN_A";      break;
    default: 
      return false;
  }
  return ReadCalData(prefix.c_str(), show_message);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Reads S-parameters calibration data for 'LBType' loadboard either from its flash
// or disk depending on 'filename_prfx'. If 'filename_prfx' is empty then data is read
// from loadboard flash. Otherwise 'filename_prfx' is a full filename path missing only
// a suffix which is appended further to form a real filename. Data then read from that
// file. If no data could be read from disk it makes an attempt to read it from flash.
// Read data is stored in global arrays 'gam_act_data' and 'act_2p_data'.
// Global 'nActFreq' is set to number of frequencies data was read for. Since data for
// different ports may contain different number of frequencies this number is set to the
// least of them.
bool CLoadBoard::ReadCalData(const char* filename_prfx, bool show_message)
{
//  char tempStr[128];
//  sprintf(tempStr, "ReadCalData(%s)", filename_prfx);
//  EnterExit exx(tempStr, &eeeo, &eewf);
  if (filename_prfx && strlen(filename_prfx))
  {
    std::string path;
    path = m_usbDirectory;
    path += filename_prfx;
    if (!ReadCalDataFromFile(path.c_str(), show_message))
      return false;
  }
  else if (!ReadCalDataFromFlash(show_message))
  {
    if (show_message)
      tester->DLogTestMessage(1, "Reading of flash data on load board failed.");
    return false;
  }
  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// this copies S11 zData to m_CalData for multiple ports starting at first_port
void CLoadBoard::CopyS11ToLocalStruct(const VectorZData* zData, unsigned int NFreq, unsigned int first_port, unsigned int Nports)
{
//  char tempStr[128];
//  sprintf(tempStr, "CopyS11ToLocalStruct(NFreq %u firstPort %u nPorts %u)", NFreq, first_port, Nports);
//  EnterExit exx(tempStr, &eeeo, &eewf);
  for (unsigned int port = first_port, i = 0 ; port < first_port + Nports ; port++, i += 2)
  {
    CSpFarr spa;
    for (unsigned int freq = 0 ; freq < NFreq ; freq++)
    {
      double F = zData[freq].frequency;
      const double* data = zData[freq].data;
      CSp sp;
      sp.Set(1, CComplex(data[i + s11_r], data[i + s11_i]));
      spa.push_back(F, sp);
    }
    m_CalData.AddPortsSp(COneNetworkPort(port), spa);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// This copies S11, S12, S21, S22 zData to m_CalData for one or two ports
void CLoadBoard::CopySallToLocalStruct(const VectorZData* zData, unsigned int NFreq, int port1, int port2)
{
//  char tempStr[128];
//  sprintf(tempStr, "CopySallToLocalStruct(NFreq %u port1 %d port2 %d)", NFreq, port1, port2);
//  EnterExit exx(tempStr, &eeeo, &eewf);
  CSpFarr spa;
  for (unsigned int freq = 0 ; freq < NFreq ; freq++)
  {
    CSp sp;
    sp.Set(11, CComplex(zData[freq].data[s11_r], zData[freq].data[s11_i]));
    sp.Set(12, CComplex(zData[freq].data[s12_r], zData[freq].data[s12_i]));
    sp.Set(21, CComplex(zData[freq].data[s21_r], zData[freq].data[s21_i]));
    sp.Set(22, CComplex(zData[freq].data[s22_r], zData[freq].data[s22_i]));
    spa.push_back(zData[freq].frequency, sp);
  }
  if (port2 >= 0)
  {
//    exx.Report("doing a 2 port");
    m_CalData.AddPortsSp(CTwoNetworkPorts(port1, port2), spa);
  }
  else
  {
//    exx.Report("doing a 1 port");
    m_CalData.AddPortsSp(COneNetworkPort(port1), spa);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool CLoadBoard::ReadCalDataFromFlash(bool show_message)
{
  const char ioerr[] = "Flash #%d on %s load board can't be read.";
  bool bTwoPort = ((lbtType == LB_RF_THRU) || (lbtType == LB_RF_10DB));
  unsigned int NportsPerFlash = bTwoPort ? 2 : 4;
  for (unsigned int flash = 0 ; flash < 4 ; flash++)
  {
    unsigned int NFreq = 0;

    try
    { 
      NFreq = GetVectorZFrequencies(flash);
    }
    catch (...)
    {
      if (show_message)
        tester->DLogTestMessage(1, ioerr, flash, m_strPN.c_str());
      return false;
    }

    if (!NFreq)
      continue;

    VectorZData* zData = new VectorZData[NFreq];
    for (unsigned int page = 0, num_pages = 1 + bTwoPort ; page < num_pages ; page++)
    {
      try
      {
        if (!ReadVectorZFlash(flash, 512 * page + 1, NFreq, zData))
          throw 1;
      }
      catch (...)
      {
        if (show_message)
          tester->DLogTestMessage(1, ioerr, flash, m_strPN.c_str());
        delete zData;
        return false;
      }

      if (bTwoPort)
      {
        unsigned int port = 2 * flash + 8 * page;
        CopySallToLocalStruct(zData, NFreq, port, port + 1);
      }
      else
        CopyS11ToLocalStruct(zData, NFreq, NportsPerFlash * flash, NportsPerFlash);
    }
    delete[] zData;
  }
  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
HwgString CLoadBoard::ConstructFileName(const char* filePrefix, unsigned loopIndex, unsigned NportsPerFile, int* port1, int* port2)
{
  HwgString filename = filePrefix;
  if (m_fileType == noiseSourceS11)
  {
    // noise source input impedance file: NoiseS11.txt.
    // Port 1 (index 0) contains all of the data.
    // the S11 data for the on case is indexed by S11.
    // the S11 data for the off case is indexed by S12.
    // S21 and S22 are unused, but the file is padded with 0's
    // to preserve the integrity of the format.

    // do nothing more to create the file name
  }
  else if (m_fileType == externalSourceToPowerSensor)
  {
    // either A1 or A2
    filename += HwgString(loopIndex + 1, "%d");
    filename += ".txt";
  }
  else if (m_fileType == portToPort || m_fileType == portToPort10db)
  {
    // use the lookup table to get a port combination
    FindThruCombo(loopIndex, (m_ports == 32 ? rf32AutoCalThruCombinations : cardAutoCalThruCombinations), port1, port2);
    filename += HwgString(*port1, "%d");
    filename += HwgString(*port2, "%d");
    filename += ".txt";
  }
  else if (NportsPerFile == 1)
  {
    // portToNoiseSource:
    // portToPowerSensor:
    // portToExternalSource:
    filename += HwgString(loopIndex + 1, "%d");
    filename += ".txt";
  }
  else // S11 of 4 sequential ports in one file
  {
    // portToOpen:
    // portToShort:
    // portTo50ohms:
    // portTo75ohms:
    filename += HwgString(loopIndex + 1, "%d");
    filename += HwgString(loopIndex + NportsPerFile, "%d");
    filename += ".txt";
  }
  return filename;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Reads S-parameters calibration data for 'LBType' loadboard from file(s).
// Filename(s) is/are generated by appending suffix(es) to 'dir'. Every suffix
// consists of two consequetive numbers representing first and last RF ports
// plus ".txt" extension. E.g. "58.txt" is filename suffix to read data from
// for ports 5 through 8 inclusive.
// Read data is stored in global arrays 'gam_act_data' and 'act_2p_data'.
// Global 'nActFreq' is set to number of frequencies data was read for. Since
// data for different ports may contain different number of frequencies this
// number is set to the least of them.
bool CLoadBoard::ReadCalDataFromFile(const char* dir, bool show_message)
{
  unsigned int ReadVectorZFile(const char* path, unsigned int numFreqs, VectorZData* VectorZCal);
  const char ioerr[] = "Failed to read %s calibration data from %s\n";
  HwgString path;
  bool retval = false;
  bool bTwoPort;
  unsigned int NportsPerFile;
  unsigned int NumberOfPortsToRead = m_ports;
  // zData an array of structures, each structure contains a double for freq
  // and an array of 8 doubles for s11 (real, imag) s21 (real, imag), s12, s22
//  char tempStr[128];
//  sprintf(tempStr, "ReadCalDataFromFile(%s)", dir);
//  EnterExit exx(tempStr, &eeeo, &eewf);

  switch(m_fileType)
  {
    case portToPort:
    case portToPort10db:
      bTwoPort = true;
      NportsPerFile = 1; // want the index to increment by ones
      NumberOfPortsToRead = m_ports == 32 ? numRf32AutoCalThruCombinations : numCardAutoCalThruCombinations;
      break;
    case portToNoiseSource:
    case portToPowerSensor:
    case portToExternalSource:
      bTwoPort = true;
      NportsPerFile = 1;
      break;
    case noiseSourceS11:
      bTwoPort = true;
      NportsPerFile = 1;
      NumberOfPortsToRead = 1;
      break;
    case externalSourceToPowerSensor:
      bTwoPort = true;
      NportsPerFile = 1;
      NumberOfPortsToRead = 2; // A1 and A2
      break;
    case portToOpen:
    case portToShort:
    case portTo50ohms:
    case portTo75ohms:
    default:
      bTwoPort = false; // S11
      NportsPerFile = 4;
      NumberOfPortsToRead = m_ports;
  }

  for(unsigned int loopIndex = 0 ; loopIndex < NumberOfPortsToRead ; loopIndex += NportsPerFile)
  {
    int port1 = 0, port2 = 0;
    path = ConstructFileName(dir, loopIndex, NportsPerFile, &port1, &port2);
    int n = 0;
    char s[1024];
    FILE* f = fopen(path, "rt");
    while (fgets(s, 1024, f))
      n++;
    fclose(f);
    unsigned int numFreqs = n - 5;
//    sprintf(tempStr, "Reading %s %d freqs", (const char*)path, numFreqs);
//    exx.Report(tempStr);
    VectorZData* zData = new VectorZData[numFreqs];
    unsigned int NFreq = ReadVectorZFile(path, numFreqs, zData);
    if (show_message)
      tester->DLogTestMessage(0, "Read data for %d frequencies from %s", NFreq, (const char*)path);
    if (NFreq)
    {
//      sprintf(tempStr, "NFreq %d loopIndex %d NportsPerFile %d %s", NFreq, loopIndex, NportsPerFile, bTwoPort ? "Sall" : "S11");
//      exx.Report(tempStr);
      if (bTwoPort)
      {
        if (m_fileType == portToPort || m_fileType == portToPort10db)
        {
          // port1, port2 are valid
          // this function takes indeces (zero based) and not port numbers
          CopySallToLocalStruct(zData, NFreq, port1 - 1, port2 - 1);
        }
        else
          CopySallToLocalStruct(zData, NFreq, loopIndex); // single port
      }
      else
        CopyS11ToLocalStruct(zData, NFreq, loopIndex, NportsPerFile);
      retval = true;
    }
    else if (show_message)
      tester->DLogTestMessage(1, ioerr, GetName().c_str(), (const char*)path);
    delete[] zData;
  }
  return retval;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double CLoadBoard::extrapolate(double systemCalibrationFrequency, int numberOfBasisFrequencies, double* basisFrequencyArray, double* basisSParameterValueArray)
{
  double basisFrequencyMean = 0.0;
  double basisSParameterValueMean = 0.0;
  double frequencySumOfSquares = 0.0;
  double frequencySParameterValueSumOfSquares = 0.0;
  double gain;
  double offset;
  int basisFrequencyIndex;
  for (basisFrequencyIndex = 0 ; basisFrequencyIndex < numberOfBasisFrequencies ; basisFrequencyIndex++)
  {
    basisFrequencyMean += basisFrequencyArray[basisFrequencyIndex];
    basisSParameterValueMean += basisSParameterValueArray[basisFrequencyIndex];
  }
  basisFrequencyMean /= numberOfBasisFrequencies;
  basisSParameterValueMean /= numberOfBasisFrequencies;
  for (basisFrequencyIndex = 0 ; basisFrequencyIndex < numberOfBasisFrequencies ; basisFrequencyIndex++)
  {
    frequencySumOfSquares += pow((basisFrequencyArray[basisFrequencyIndex] - basisFrequencyMean), 2.0);
    frequencySParameterValueSumOfSquares += ((basisFrequencyArray[basisFrequencyIndex] - basisFrequencyMean) * (basisSParameterValueArray[basisFrequencyIndex] - basisSParameterValueMean));
  }
  gain = frequencySParameterValueSumOfSquares / frequencySumOfSquares;
  offset = basisSParameterValueMean - (gain * basisFrequencyMean);
  return offset + (gain * systemCalibrationFrequency);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// This constructor builds the list of loadboards
// which are compatible with the specified system and transition board.
CLoadBoardArray::CLoadBoardArray(SYS_TYPE st, TB_TYPE tbt)
{
  bool centOS46 = false;
  struct utsname uts;
  if (uname(&uts) >= 0)
    if ((strcasecmp(uts.sysname, "Linux") == 0) && (strstr(uts.release, "2.6") == uts.release))
      centOS46 = true;

  switch(tbt)
  {
    case TB_PPI:
    {
      push_back(CLoadBoard(LB_RF_SRC, "", "", LB_PPI_RF_SRCNF));
      push_back(CLoadBoard(LB_RF_THRU, "", "", LB_PPI_RF_THRU));
      push_back(CLoadBoard(LB_RF_10DB, "", "", LB_PPI_RF_10DB));
      push_back(CLoadBoard(LB_RF_OPEN, "", "", LB_PPI_RF_OPEN));
      push_back(CLoadBoard(LB_RF_SHORT, "", "", LB_PPI_RF_SHORT));
      push_back(CLoadBoard(LB_RF_LOAD, "", "", LB_PPI_RF_LOAD));
      return;
    }
    case TB_MBI:
    {
      push_back(CLoadBoard(LB_RF_SRC, "", "", LB_MBI_RF_SRCNF));
      push_back(CLoadBoard(LB_RF_THRU, "", "", LB_MBI_RF_THRU));
      push_back(CLoadBoard(LB_RF_10DB, "", "", LB_MBI_RF_10DB));
      push_back(CLoadBoard(LB_RF_OPEN, "", "", LB_MBI_RF_OPEN));
      push_back(CLoadBoard(LB_RF_SHORT, "", "", LB_MBI_RF_SHORT));
      push_back(CLoadBoard(LB_RF_LOAD, "", "", LB_MBI_RF_LOAD));
      return;
    }
    case TB_CENTAUR_ADAPT2:
    {
      push_back(CLoadBoard(LB_RF_SRCNF, "974-1130", "", LB_CENTAUR_RF_SRCNF));
      push_back(CLoadBoard(LB_RF_THRU, "974-1131", "", LB_CENTAUR_RF_THRU));
      push_back(CLoadBoard(LB_RF_10DB, "974-1135", "", LB_CENTAUR_RF_10DB));
      return;
    }
    case TB_UNKNOWN:
    {
      // TB_UNKNOWN is handled by 'assert' stmt below.
      break;
    }
    case TB_CENTAUR_ADAPT1: // non-RF transition boards and loadboards
    default:
      return;
  }

  assert(tbt == TB_UNKNOWN);
  switch(st)
  {
    case SYS_CX:
    case SYS_MX20C:
    case SYS_ANYCX:
      push_back(CLoadBoard(LB_RF_SRC, "974-0209", "00", LB_CX_RF_SRC));
      push_back(CLoadBoard(LB_RF_SRCNF, "974-0209", "01", LB_CX_RF_SRCNF));
      push_back(CLoadBoard(LB_RF_THRU, "974-0210", "", LB_CX_RF_THRU));
      push_back(CLoadBoard(LB_RF_10DB, "974-1007", "", LB_CX_RF_10DB));
      push_back(CLoadBoard(LB_RF_AUXMSR, "974-0211", "", LB_CX_RF_AUXMSR));
      push_back(CLoadBoard(LB_RF_CPLR, "974-0212", "", LB_CX_RF_CPLR));
      push_back(CLoadBoard(LB_RF_OPEN, "974-0213", "", LB_CX_RF_OPEN));
      push_back(CLoadBoard(LB_RF_SHORT, "974-0214", "", LB_CX_RF_SHORT));
      push_back(CLoadBoard(LB_RF_LOAD, "974-0215", "", LB_CX_RF_LOAD));
      break;
    case SYS_EX:
    case SYS_MX:
      push_back(CLoadBoard(LB_RF_SRCNF, "974-1034", "", LB_EX_RF_SRCNF));
      push_back(CLoadBoard(LB_RF_THRU, "974-1035", "", LB_EX_RF_THRU));
      push_back(CLoadBoard(LB_RF_10DB, "974-1039", "", LB_EX_RF_10DB));
      push_back(CLoadBoard(LB_RF_OPEN, "974-1036", "", LB_EX_RF_OPEN));
      push_back(CLoadBoard(LB_RF_SHORT, "974-1037", "", LB_EX_RF_SHORT));
      push_back(CLoadBoard(LB_RF_LOAD, "974-1038", "", LB_EX_RF_LOAD));
      if (centOS46)
      {
        push_back(CLoadBoard(LB_RF_AUTO, "974-1173", "", LB_EX_RF_AUTO));
      }
      break;
    case SYS_RX:
      push_back(CLoadBoard(LB_RF_SRCNF, "974-0276", "", LB_RX_RF_SRCNF));
      push_back(CLoadBoard(LB_RF_THRU, "974-0277", "", LB_RX_RF_THRU));
      push_back(CLoadBoard(LB_RF_OPEN, "974-0278", "", LB_RX_RF_OPEN));
      push_back(CLoadBoard(LB_RF_SHORT, "974-0279", "", LB_RX_RF_SHORT));
      push_back(CLoadBoard(LB_RF_LOAD, "974-0280", "", LB_RX_RF_LOAD));
      break;
    case SYS_DX:
      push_back(CLoadBoard(LB_RF_SRC, "", "", LB_DX_RF_SRC));
      push_back(CLoadBoard(LB_RF_THRU, "", "", LB_DX_RF_THRU));
      push_back(CLoadBoard(LB_RF_OPEN, "", "", LB_DX_RF_OPEN));
      push_back(CLoadBoard(LB_RF_SHORT, "", "", LB_DX_RF_SHORT));
      push_back(CLoadBoard(LB_RF_LOAD, "", "", LB_DX_RF_LOAD));
      break;
    default:
      assert(false);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Copy all items from 'arrLB' that have LBType listed in 'lstLBT'.
CLoadBoardArray::CLoadBoardArray(const LstLBType& lstLBT, const CLoadBoardArray& arrLB)
{
  for (LstLBType::const_iterator i = lstLBT.begin() ; i != lstLBT.end() ; i++)
  {
    const CLoadBoard* pLB = arrLB.FindByType(*i);
    if (pLB)
      push_back(*pLB);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
CLoadBoard* CLoadBoardArray::FindByType(RF_LBType type) const
{
  const_iterator i;
  for (i = begin() ; i != end() && static_cast<CLoadBoard*>(*i)->GetType() != type ; i++);
  if (i != end())
    return static_cast<CLoadBoard*>(*i);
  else
    return 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
CLoadBoard* CLoadBoardArray::find(const CInventoryTag& x) const
{
  return static_cast<CLoadBoard*>(CInventoryTagArray::find(x));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLoadBoard::operator =
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void CLoadBoardArray::GenerateNameArray(StrArr& arr) const
{
  arr.clear();
  for (const_iterator i = begin() ; i != end() ; i++)
  {
    const CLoadBoard& rLB = static_cast<const CLoadBoard&>(**i);
    string nm;
    if (!(rLB.GetPN().empty()))
    {
      nm = rLB.GetPN();
      if (!(rLB.GetVer().empty()))
        nm += "-" + rLB.GetVer();
    }
    if (!(rLB.GetName().empty()))
    {
      if (!(rLB.GetPN().empty()))
        nm += " ";
      nm += rLB.GetName();
    }
    arr.push_back(nm);
  }
}

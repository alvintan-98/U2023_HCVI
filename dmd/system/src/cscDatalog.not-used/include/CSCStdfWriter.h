#ifndef  _CSC_STDF_WRITER_H_

#include <map>
#include <stdio.h>
#include "CSCStdfTypes.h"
#include "CSCDatalog.h"

namespace CSC {
namespace STDF {

class Writer
{
public:
	Writer();
	~Writer();

	void setFileName(const std::string& name) { m_fileName = name; }
	std::string getFileName() const { return m_fileName; }

	bool openFile();
	bool isOK() const { return m_fileFD < 0 ? false : true; }

	std::string getError() const { return m_errorString; }

	bool writeFAR();
	bool writeATR(const std::string& cmdLine);
	bool writeMIR(const Datalog::LotInformationRecord& lotInfo);
	bool writeMRR(const Datalog::LotResultRecord& lotResult);
	bool writePCR(const Datalog::DeviceSummaryRecord& deviceSummary);
	bool writeHBR(const Datalog::HardBinSummaryRecord& hardSummary);
	bool writeSBR(const Datalog::SoftBinSummaryRecord& softSummary);
	bool writePMR(const Datalog::PinMapRecord& pinMap);
	bool writePGR(const Datalog::PinGroupRecord& pinGroup);
	bool writeSDR(const Datalog::SiteInformationRecord& siteInfo);
	bool writeWIR(const Datalog::MapInformationRecord& mapInfo);
	bool writeWRR(const Datalog::MapResultRecord& mapResult);
	bool writeWCR(const Datalog::MapConfigurationRecord& mapConfig);
	bool writePIR(const Datalog::DeviceInformationRecord& deviceInfo);
	bool writePRR(const Datalog::DeviceResultRecord& deviceResult);
	bool writeTSR(const Datalog::TestSummaryRecord& testSummary);
	bool writePTR(const Datalog::ParametricTestRecord& parametricTest);
	bool writeFTR(const Datalog::FunctionalTestRecord& funcationalTest);
	bool writeDTR(const Datalog::TextRecord& text);

private:
	Writer(const Writer& source);
	Writer& operator=(const Writer& source);

	U2 getPmrIndx(const std::string& signalName, unsigned int siteNum) const;
	static R4 getScaledValue(R4 value, Datalog::TestScale scale);
	static C1 getScalValue(Datalog::TestScale scale);

	void resetBuffer() { m_bufPtr = m_buffer + 4; }
	void writeC1(C1 value) { write(&value, sizeof(C1)); }
	void writeU1(U1 value) { write(&value, sizeof(U1)); }
	void writeU2(U2 value) { write(&value, sizeof(U2)); }
	void writeU4(U4 value) { write(&value, sizeof(U4)); }
	void writeI1(I1 value) { write(&value, sizeof(I1)); }
	void writeI2(I2 value) { write(&value, sizeof(I2)); }
	void writeI4(I4 value) { write(&value, sizeof(I4)); }
	void writeR4(R4 value) { write(&value, sizeof(R4)); }
	void writeR8(R8 value) { write(&value, sizeof(R8)); }
	void writeString(const std::string& value);
	void write(const void *value, size_t size);

	void writeSiteRecord(const Datalog::SiteRecord& siteRecord);
	void writeBinSummaryRecord(const Datalog::BinSummaryRecord& binSummary);

	bool writeRecord(RecordType recordType, RecordSubType subType);

	std::string getSysError() const;

	std::string m_fileName;
	int m_fileFD;
	std::string m_errorString;

	std::map<std::string,std::map<unsigned int,U2>*>m_pmrIndicies;
	unsigned char *m_buffer;
	unsigned char *m_bufPtr;
	size_t m_bufSize;
	static size_t m_bufIncrement;
};

} // namespace STDF
} // namespace CSC

#define  _CSC_STDF_WRITER_H_
#endif //_CSC_STDF_WRITER_H_

#ifndef INCLUDE_CSC_DATA_TEST_HEAD_INFO
#define INCLUDE_CSC_DATA_TEST_HEAD_INFO
#include "CmdResult.h"
#include <string>
#include <vector>
#include <map>
#include "CscDmdApi.h"
#include "CmdStringCollection.h"

class CSCCmdTestHeadInfo : public CSCCmdResult
{
 public:
   CSCCmdTestHeadInfo();


   CSCCmdTestHeadInfo &operator=(const CSCCmdTestHeadInfo &inData);

   void marshal(DOMElement *root);

   void unmarshal(DOMElement *root);

   cscCmdData::eXMLObjectType getObjType() const  {return cscCmdData::CmdTestHeadInfo; }

   void setChassis(const unsigned int chassis) { m_chassis = chassis;}
   void setSlot(const unsigned int slot) { m_slot = slot; }
   void setName(const std::string &name) { m_name = name;}
   void setVersion(const std::string &version) { m_version = version;}
   void setRevision(const std::string &revision) { m_revision = revision;}
   void setVendorID(const std::string &vendorID) { m_vendorID = vendorID;}
   void setDeviceID(const std::string &deviceID) { m_deviceID = deviceID;}
   void setPartNo(const std::string &partNo) { m_partNo = partNo;}
   void setFPGA_Rev(CSCCmdStringCollection *FPGA_Rev) { m_FPGA_Rev = FPGA_Rev;}
   void setSequence(const unsigned int seq) { m_sequence = seq; }

   unsigned int getChassis() const { return m_chassis; }
   unsigned int getSlot() const { return m_slot; }
   std::string getName() const { return m_name; }
   std::string getVersion() const { return m_version; }
   std::string getRevision() const { return m_revision;}
   std::string getVendorID() const { return m_vendorID;}
   std::string getDeviceID() const { return m_deviceID;}
   std::string getPartNo() const { return m_partNo;}
   CSCCmdStringCollection* getFPGA_Rev() const { return m_FPGA_Rev; };
   unsigned int getSequence() const { return m_sequence; }

   virtual ~CSCCmdTestHeadInfo();

 private:

   void copyData(const CSCCmdTestHeadInfo &inData);
   unsigned int m_chassis;
   unsigned int m_slot;
   std::string m_name;
   std::string m_version;
   std::string m_revision;
   std::string m_vendorID;
   std::string m_deviceID;
   std::string m_partNo;
   CSCCmdStringCollection *m_FPGA_Rev;
   unsigned int m_sequence;

};

#endif /* INCLUDE_CSC_DATA_GATE_TIMER_ */

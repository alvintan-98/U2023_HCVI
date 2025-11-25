#ifndef _CSC_PRODUCTION_INTERFACE_H_

#include <string>
#include <vector>

/** 
 * Production interface class.
 */
class CSCProductionInterface
{
public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual ~CSCProductionInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
     Starts a lot manually.
     \par Synopsis cscExec->Production()->startLot(const std::string &id, bool isMapping = false)
     \param[in] id lot ID (may be an empty string)
     \param[in] isMapping
     \arg true - simulates mapping robot and generates map configuration records
     \arg false - no simulation
     \pre Default Condition: isMapping = false
     \par Example 
     cscExec->Production()->startLot("My Lot");
     */
    virtual void startLot(const std::string &id, bool isMapping = false) = 0;

    /**
     Ends a lot manually.
     \par Synopsis cscExec->Production()->endLot()
     \par Example 
     cscExec->Production()->endLot();
     */
    virtual void endLot() = 0;

    /**
     Starts a map manually.
     \par Synopsis cscExec->Production()->startMap(const std::string &id)
     \param[in] id the map ID (may be an empty string)
     \par Example 
     cscExec->Production()->startMap("My Map");
     */
    virtual void startMap(const std::string &id) = 0;

    /**
     Ends a map manually.
     \par Synopsis cscExec->Production()->endMap()
     \par Example 
     cscExec->Production()->endMap();
     */
    virtual void endMap() = 0;

    /**
     Starts a sublot manually.
     \par Synopsis cscExec->Production()->startSublot(const std::string &id)
     \param[in] id the sublot ID (may be an empty string)
     \par Example 
     cscExec->Production()->startSublot("My Sublot");
     */
    virtual void startSublot(const std::string &id) = 0;

    /**
     Ends a sublot manually.
     \par Synopsis cscExec->Production()->endSublot()
     \par Example 
     cscExec->Production()->endSublot();
     */
    virtual void endSublot() = 0;

    /**
     * Sets the auxiliary data file name.
     * \par Synopsis cscExec->Production()->setAuxiliaryFile(const std::string &data)
     * \param[in] data the file name.
     * \par Example
     * cscExec->Production()->setAuxiliaryFile("file1");
     */
    virtual void setAuxiliaryFile(const std::string &data)= 0;

     /**
     * Returns the auxiliary data file name.
     * \par Synopsis cscExec->Production()->getAuxiliaryFile()
     * \return std::string the file name.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getAuxiliaryFile();
     */
    virtual std::string getAuxiliaryFile() const =0;

    /**
     * Sets the Burn-in time.
     * \par Synopsis cscExec->Production()->setBurninTime(const std::string &data)
     * \param[in] data the Burn-in time.
     * \par Example
     * cscExec->Production()->setBurninTime("10");
     */
    virtual void setBurninTime(const std::string &data) = 0;

    /**
     * Returns the Burn-in time.
     * \par Synopsis cscExec->Production()->getBurninTime()
     * \return std::string the Burn-in time.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getBurninTime();
     */
    virtual std::string getBurninTime() const =0;

    /**
     * Sets the cable ID.
     * \par Synopsis cscExec->Production()->setCableID(const std::string &id)
     * \param[in] id cable ID
     * \par Example
     * cscExec->Production()->setCableID("1s2");
     */
    virtual void setCableID(const std::string &id)=0;

    /**
     * Returns the cable ID.
     * \par Synopsis cscExec->Production()->getCableID()
     * \return std::string the cable ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getCableID();
     */
    virtual std::string getCableID() const =0;

    /**
     * Sets the cable Type.
     * \par Synopsis cscExec->Production()->setCableID(const std::string &data)
     * \param[in] data the cable Type.
     * \par Example
     * cscExec->Production()->setCableType("type1");
     */
    virtual void setCableType(const std::string &data) =0;

    /**
     * Returns the cable type.
     * \par Synopsis cscExec->Production()->getCableType()
     * \return std::string the cable type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getCableType();
     */
    virtual std::string getCableType()  const =0;

    /**
     * Sets the command mode code. This function determines the command mode of the tester 
     * during tesing of parts. The user or test executive defines the command mode values.
     * \par Synopsis cscExec->Production()->setCommandModeCode(const std::string &data)
     * \param[in] data the command mode code.
     * \par Example
     * cscExec->Production()->setCommandModeCode("1s2");
     */
    virtual void setCommandModeCode(const std::string &data) =0;

    /**
     * Returns the command mode code.
     * \par Synopsis cscExec->Production()->getCommandModeCode()
     * \return std::string the command mode code.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getCommandModeCode();
     */
    virtual std::string getCommandModeCode()  const =0;

    /**
     * Sets the contractor ID.
     * \par Synopsis cscExec->Production()->setContractorID(const std::string &data)
     * \param[in] data the contractor ID.
     * \par Example
     * cscExec->Production()->setContractorID("1s2");
     */
    virtual void setContactorID(const std::string &data) =0;

    /**
     * Returns the contractor ID.
     * \par Synopsis cscExec->Production()->getContractorID()
     * \return std::string the contractor ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getContractorID();
     */
    virtual std::string getContactorID()  const =0;

    /**
     * Sets the contractor type.
     * \par Synopsis cscExec->Production()->setContractorType(const std::string &data)
     * \param[in] data the contractor type.
     * \par Example
     * cscExec->Production()->setContractorType("1s2");
     */
    virtual void setContactorType(const std::string &data) =0;

    /**
     * Returns the contractor type.
     * \par Synopsis cscExec->Production()->getContractorType()
     * \return std::string the contractor type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getContractorType();
     */
    virtual std::string getContactorType()  const =0;

    /**
     * Sets the Date code.
     * \par Synopsis cscExec->Production()->setDateCode(const std::string &data)
     * \param[in] data the date code.
     * \par Example
     * cscExec->Production()->setDateCode("1s2");
     */
    virtual void setDateCode(const std::string &data) =0;

    /**
     * Returns the Date codeD.
     * \par Synopsis cscExec->Production()->getDateCode()
     * \return std::string the Date code.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getDateCode();
     */
    virtual std::string getDateCode() const =0;

    /**
     * Sets the Design revision.
     * \par Synopsis cscExec->Production()->setDesiognRevision(const std::string &data)
     * \param[in] data the design revision.
     * \par Example
     * cscExec->Production()->setDesignRevision("1s2");
     */
    virtual void setDesignRevision(const std::string &data) =0;

    /**
     * Returns the Design revision.
     * \par Synopsis cscExec->Production()->getDesiognRevision()
     * \return std::string the Design revision.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getDesiognRevisionD();
     */
    virtual std::string getDesignRevision()  const =0;

    /**
     * Sets the DIB board ID.
     * \par Synopsis cscExec->Production()->setDIBBoardID(const std::string &data)
     * \param[in] data the DIB board ID.
     * \par Example
     * cscExec->Production()->setDIBBoardID("1s2");
     */
    virtual void setDIBBoardID(const std::string &data) =0;

    /**
     * Returns the DIB board ID.
     * \par Synopsis cscExec->Production()->getDIBBoardID()
     * \return std::string the DIB board ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getDIBBoardID();
     */
    virtual std::string getDIBBoardID()  const =0;

    /**
     * Sets the DIB board type.
     * \par Synopsis cscExec->Production()->setDIBBoardType(const std::string &data)
     * \param[in] data the DIB board type.
     * \par Example
     * cscExec->Production()->setDIBBoardType("1s2");
     */
    virtual void setDIBBoardType(const std::string &data) =0;

    /**
     * Returns the DIB board type.
     * \par Synopsis cscExec->Production()->getDIBBoardType()
     * \return std::string the DIB board type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getDIBBoardType();
     */
    virtual std::string getDIBBoardType()  const =0;

    /**
     * Sets the engineering ID.
     * \par Synopsis cscExec->Production()->setEngineeringID(const std::string &data)
     * \param[in] data the engineering ID.
     * \par Example
     * cscExec->Production()->setEngineeringID("1s2");
     */
    virtual void setEngineeringID(const std::string &data) =0;

    /**
     * Returns the engineering ID.
     * \par Synopsis cscExec->Production()->getEngineeringeID()
     * \return std::string the engineering ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getEngineeringID();
     */
    virtual std::string getEngineeringID()  const =0;

    /**
     * Sets the executive type.
     * \par Synopsis cscExec->Production()->setExecutiveType(const std::string &data)
     * \param[in] data the executive type.
     * \par Example
     * cscExec->Production()->setExecutiveType("1.1");
     */
    virtual void setExecutiveType(const std::string &data) =0;

    /**
     * Returns the executive type.
     * \par Synopsis cscExec->Production()->getExecutiveType()
     * \return std::string the executive type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getExecutiveType();
     */
    virtual std::string getExecutiveType()  const =0;

    /**
     * Sets the executive version number.
     * \par Synopsis cscExec->Production()->setExecutiveVersion(const std::string &data)
     * \param[in] data the executive version number.
     * \par Example
     * cscExec->Production()->setExecutiveVersion("v1.0.3");
     */
    virtual void setExecutiveVersion(const std::string &data) =0;

    /**
     * Returns the executive version number.
     * \par Synopsis cscExec->Production()->getExecutiveVersion()
     * \return std::string the executive Version.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getExecutiveVersion();
     */
    virtual std::string getExecutiveVersion() const = 0;

    /**
     * Sets the extra equipment ID.
     * \par Synopsis cscExec->Production()->setExtraID(const std::string &data)
     * \param[in] data the extra ID.
     * \par Example
     * cscExec->Production()->setExtraID("1s2");
     */
    virtual void setExtraID(const std::string &data) =0;

    /**
     * Returns the extra equipmente ID.
     * \par Synopsis cscExec->Production()->getExtraeID()
     * \return std::string the extra equipment ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getExtraID();
     */
    virtual std::string getExtraID()  const =0;

    /**
     * Sets the extra equipment type.
     * \par Synopsis cscExec->Production()->setExtraType(const std::string &data)
     * \param[in] data the extra equipment type.
     * \par Example
     * cscExec->Production()->setExtraType("1s2");
     */
    virtual void setExtraType(const std::string &data) =0;

    /**
     * Returns the extra equipment type.
     * \par Synopsis cscExec->Production()->getExtraType()
     * \return std::string the extra equipment type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getExtraType();
     */
    virtual std::string getExtraType()  const =0;

    /**
     * Sets the product family ID.
     * \par Synopsis cscExec->Production()->setFamilyID(const std::string &data)
     * \param[in] data the family ID.
     * \par Example
     * cscExec->Production()->setFamilyID("1s2");
     */
    virtual void setFamilyID(const std::string &data) =0;

    /**
     * Returns the product family ID.
     * \par Synopsis cscExec->Production()->getFamilyID()
     * \return std::string the product family ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getFamilyID();
     */
    virtual std::string getFamilyID()  const =0;    

    /**
     * Sets the handler ID.
     * \par Synopsis cscExec->Production()->setHandlerID(const std::string &data)
     * \param[in] data the handler ID.
     * \par Example
     * cscExec->Production()->setHandlerID("1s2");
     */
    virtual void setHandlerID(const std::string &data) =0;

    /**
     * Returns the handler ID.
     * \par Synopsis cscExec->Production()->getHandlereID()
     * \return std::string the handler ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getHandlerID();
     */
    virtual std::string getHandlerID()  const =0;

    /**
     * Sets the handler type.
     * \par Synopsis cscExec->Production()->setHandlerType(const std::string &data)
     * \param[in] data the handler type.
     * \par Example
     * cscExec->Production()->setHandlerType("1s2");
     */
    virtual void setHandlerType(const std::string &data) =0; 

    /**
     * Returns the handler type.
     * \par Synopsis cscExec->Production()->getHandlerType()
     * \return std::string the handler type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getHandlerType();
     */
    virtual std::string getHandlerType()  const =0;

    /**
     * Sets the job name.
     * \par Synopsis cscExec->Production()->setJobName(const std::string &data)
     * \param[in] data the job name.
     * \par Example
     * cscExec->Production()->setJobName("dpin");
     */
    virtual void setJobName(const std::string &data) =0;  

    /**
     * Returns the job name.
     * \par Synopsis cscExec->Production()->getJobNameD()
     * \return std::string the job name.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getJobNameD();
     */
    virtual std::string getJobName()  const =0;

    /**
     * Sets the job revison.
     * \par Synopsis cscExec->Production()->setJobRevision(const std::string &data)
     * \param[in] data the job revision.
     * \par Example
     * cscExec->Production()->setJobRevision("1s2");
     */
    virtual void setJobRevision(const std::string &data) =0;

    /**
     * Returns the job revison.
     * \par Synopsis cscExec->Production()->getJobRevision()
     * \return std::string the job revison.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getJobRevision();
     */
    virtual std::string getJobRevision()  const =0;

    /**
     * sets the laser ID.
     * \par Synopsis cscExec->Production()->setLaserID(const std::string &data)
     * \param[in] data the laser ID.
     * \par Example
     * cscExec->Production()->setLaserID("1s2");
     */
    virtual void setLaserID(const std::string &data) =0;

    /**
     * Returns the laser ID.
     * \par Synopsis cscExec->Production()->getLaserID()
     * \return std::string the laser ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getLaserID();
     */
    virtual std::string getLaserID()  const =0;

    /**
     * Sets the laser type. 
     * \par Synopsis cscExec->Production()->setLaserType(const std::string &data)
     * \param[in] data the laser type.
     * \par Example
     * cscExec->Production()->setLaserType("type1"); 
     */
    virtual void setLaserType(const std::string &data) =0;

    /**
     * Returns the laser type.
     * \par Synopsis cscExec->Production()->getLaserType()
     * \return std::string the laser type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getLaserType();
     */
    virtual std::string getLaserType()  const =0;

    /**
     * Sets the load board ID.
     * \par Synopsis cscExec->Production()->setLoadBoardID(const std::string &data)
     * \param[in] data the load board ID.
     * \par Example
     * cscExec->Production()->setLoadBoardID("1s2");
     */
    virtual void setLoadBoardID(const std::string &data) =0;

    /**
     * Returns the load board ID.
     * \par Synopsis cscExec->Production()->getLoadBoardID()
     * \return std::string the load board ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getLoadBoardID();
     */
    virtual std::string getLoadBoardID()  const =0;

    /**
     * Sets the load board type.
     * \par Synopsis cscExec->Production()->setLoardBoardType(const std::string &data)
     * \param[in] data the load board type.
     * \par Example
     * cscExec->Production()->setLoadBoardType("1s2");
     */
    virtual void setLoadBoardType(const std::string &data) =0;

    /**
     * Returns the load board type.
     * \par Synopsis cscExec->Production()->getLoardBoardType()
     * \return std::string the load board type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getLoardBoardType();
     */
    virtual std::string getLoadBoardType()  const =0;

    /**
     * Sets the X coordinate of the center die on the map.
     * \par Synopsis cscExec->Production()->setMapCenterX(const std::string &data)
     * \param[in] data the map center X.
     * \par Example
     * cscExec->Production()->setMapCenterX("1s2");
     */
    virtual void setMapCenterX(const std::string &data) =0;

    /**
     * Returns the X coordinate of the center die on the map.
     * \par Synopsis cscExec->Production()->getMapCenterX()
     * \return std::string the X coordinate of center die on map.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapCenterX();
     */
    virtual std::string getMapCenterX()  const =0;

    /**
     * Sets the Y coordinate of the center die on the map.
     * \par Synopsis cscExec->Production()->setMapCenterY(const std::string &data)
     * \param[in] data the map center Y.
     * \par Example
     * cscExec->Production()->setMapCenterY("1s2");
     */
    virtual void setMapCenterY(const std::string &data) =0;

    /**
     * Returns the Y coordinate of the center die on the map.
     * \par Synopsis cscExec->Production()->getMapCenterY()
     * \return std::string the Y coordinate of center die on map.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapCenterY();
     */
    virtual std::string getMapCenterY()  const =0;

    /**
     * Sets the height of the die.
     * \par Synopsis cscExec->Production()->setMapDieHeight(const std::string &data)
     * \param[in] data the die height of the die.
     * \par Example
     * cscExec->Production()->setMapDieHeight("12");
     */
    virtual void setMapDieHeight(const std::string &data) =0;

    /**
     * Returns the height of the die.
     * \par Synopsis cscExec->Production()->getMapDieHeight()
     * \return std::string the height of the die.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapDieHeight();
     */
    virtual std::string getMapDieHeight()  const =0;

    /**
     * Sets the width of the die.
     * \par Synopsis cscExec->Production()->setMapDieWidth(const std::string &data)
     * \param[in] data the width of the die.
     * \par Example
     * cscExec->Production()->setMapDieWidth("12");
     */
    virtual void setMapDieWidth(const std::string &data) =0;

    /**
     * Returns the width of the die.
     * \par Synopsis cscExec->Production()->getMapDieWidth()
     * \return std::string the width of the die.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapDieWidth();
     */
    virtual std::string getMapDieWidth()  const =0;

    /**
     * Sets the map orientation.
     * \par Synopsis cscExec->Production()->setMapOrientation(const std::string &data)
     * \param[in] data the map orientation.
     * \arg 'U' - Up
     * \arg 'D' - Down
     * \arg 'L' - Left
     * \arg 'R' - Right
     * \arg ' ' - Unknown
     * \par Example
     * cscExec->Production()->setMapOrientation("1");
     */
    virtual void setMapOrientation(const std::string &data) =0;

    /**
     * Returns the map orientation.
     * \par Synopsis cscExec->Production()->getMapOrientation()
     * \return std::string the map orientation.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapOrientation();
     */
    virtual std::string getMapOrientation()  const =0;

    /**
     * Sets the positive X direction of map.
     * \par Synopsis cscExec->Production()->setMapPositiveX(const std::string &data)
     * \param[in] data the positive X direction of map.
     * \arg 'L' - Left
     * \arg 'R' - Right
     * \arg ' ' - Unknown
     * \par Example
     * cscExec->Production()->setMapPositiveX("1");
     */
    virtual void setMapPositiveX(const std::string &data) =0;

    /**
     * Returns the positive X direction of the map.
     * \par Synopsis cscExec->Production()->getMapPositiveX()
     * \return std::string the positive X direction of map.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapPositiveX();
     */
    virtual std::string getMapPositiveX()  const =0;

    /**
     * Sets the positive Y direction of the map.
     * \par Synopsis cscExec->Production()->setMapPositiveY(const std::string &data)
     * \param[in] data the positive Y direction of map.
     * \arg 'U' - Up
     * \arg 'D' - Down
     * \arg ' ' - Unknown
     * \par Example
     * cscExec->Production()->setMapPositiveY("1s2");
     */
    virtual void setMapPositiveY(const std::string &data) =0;

    /**
     * Returns the positive Y direction of the map.
     * \par Synopsis cscExec->Production()->getMapPositiveY()
     * \return std::string the positive Y direction of map.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapPositiveY();
     */
    virtual std::string getMapPositiveY()  const =0;

    /**
     * Sets the map size.
     * \par Synopsis cscExec->Production()->setMapSize(const std::string &data)
     * \param[in] data the map size.
     * \par Example
     * cscExec->Production()->setMapSize("12");
     */
    virtual void setMapSize(const std::string &data) =0;

    /**
     * Returns the map sizeD.
     * \par Synopsis cscExec->Production()->getMapSize()
     * \return std::string the map size.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapSize();
     */
    virtual std::string getMapSize()  const =0;

    /**
     * Sets the map units.
     * \par Synopsis cscExec->Production()->setMapUnits(const std::string &data)
     * \param[in] data the units.
     * \arg  inches
     * \arg  centimeters
     * \arg millimeters
     * \arg mils
     * \par Example
     * cscExec->Production()->setUnits("inches");
     */
    virtual void setMapUnits(const std::string &data) =0;

    /**
     * Returns the map units.
     * \par Synopsis cscExec->Production()->getMapUnits()
     * \return std::string the map units.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getMapUnits();
     */
    virtual std::string getMapUnits()  const =0;

    /**
     * Sets the node name that generates the data.
     * \par Synopsis cscExec->Production()->setNodeName(const std::string &data)
     * \param[in] data the node name.
     * \par Example
     * cscExec->Production()->setNodeName("node1");
     */
    virtual void setNodeName(const std::string &data) =0;

    /**
     * Returns the node name that generates the data.
     * \par Synopsis cscExec->Production()->getNodeName()
     * \return std::string the node name that generate the data.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getNodeName();
     */
    virtual std::string getNodeName()  const =0;

    /**
     * Sets the operation frequency.
     * \par Synopsis cscExec->Production()->setOperationFrequency(const std::string &data)
     * \param[in] data the operation frequency.
     * \par Example
     * cscExec->Production()->setOperationFrequency("1.2");
     */
    virtual void setOperationFrequency(const std::string &data) =0;

    /**
     * Returns the operation frequency.
     * \par Synopsis cscExec->Production()->getOperationFrequency()
     * \return std::string the operation frequency.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getOperationFrequency();
     */
    virtual std::string getOperationFrequency()  const =0;

    /**
     * Sets the operator name.
     * \par Synopsis cscExec->Production()->setOperatorName(const std::string &data)
     * \param[in] data the operator name.
     * \par Example
     * cscExec->Production()->setOperatorName("John");
     */
    virtual void setOperatorName(const std::string &data) =0;

    /**
     * Returns the operator name.
     * \par Synopsis cscExec->Production()->getOperatorName()
     * \return std::string the operator name.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getOperatorName();
     */
    virtual std::string getOperatorName()  const =0;

    /**
     * Sets the package type.
     * \par Synopsis cscExec->Production()->setPackageType(const std::string &data)
     * \param[in] data the package type.
     * \par Example
     * cscExec->Production()->setPackageType("TQFP");
     */
    virtual void setPackageType(const std::string &data) =0;

    /**
     * Returns the package type.
     * \par Synopsis cscExec->Production()->getPackageType()
     * \return std::string the package type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getPackageTypeD();
     */
    virtual std::string getPackageType()  const =0;

    /**
     * Sets the part type.
     * \par Synopsis cscExec->Production()->setPartType(const std::string &data)
     * \param[in] data the part type.
     * \par Example
     * cscExec->Production()->setPartType("RS01");
     */
    virtual void setPartType(const std::string &data) =0;

    /**
     * Returns the part type.
     * \par Synopsis cscExec->Production()->getPartType()
     * \return std::string the part type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getPartType();
     */
    virtual std::string getPartType()  const =0;

    /**
     * Sets the prober card ID.
     * \par Synopsis cscExec->Production()->setProberCardID(const std::string &data)
     * \param[in] data the cable ID.
     * \par Example
     * cscExec->Production()->setProberCardID("1s2");
     */
    virtual void setProbeCardID(const std::string &data) =0;

    /**
     * Returns the prober card ID.
     * \par Synopsis cscExec->Production()->getProberCardID()
     * \return std::string the probe card ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getProberCardID();
     */
    virtual std::string getProbeCardID()  const =0;

    /**
     * Sets the prober card type.
     * \par Synopsis cscExec->Production()->setProberCardType(const std::string &data)
     * \param[in] data the prober card type.
     * \par Example
     * cscExec->Production()->setProberCardType("1s2");
     */
    virtual void setProbeCardType(const std::string &data) =0;

    /**
     * Returns the prober card type.
     * \par Synopsis cscExec->Production()->getProberCardType()
     * \return std::string the prober card type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getCProberCardType();
     */
    virtual std::string getProbeCardType()  const =0;

    /**
     * Sets the process ID.
     * \par Synopsis cscExec->Production()->setProcessID(const std::string &data)
     * \param[in] data the process ID.
     * \par Example
     * cscExec->Production()->setProcessID("1s2");
     */
    virtual void setProcessID(const std::string &data) =0;

    /**
     * Returns the process ID.
     * \par Synopsis cscExec->Production()->getProcessID()
     * \return std::string the process ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getProcessID();
     */
    virtual std::string getProcessID()  const =0;

    /**
     * Sets the protection code.
     * \par Synopsis cscExec->Production()->setProtectionCode(const std::string &data)
     * \param[in] data the protection code. STDF has the intepretion as following:
     * \arg A-Z or 0 - 9.
     * \par Example
     * cscExec->Production()->setProtectionCode("1s2");
     */
    virtual void setProtectionCode(const std::string &data) =0;

    /**
     * Returns the protection code.
     * \par Synopsis cscExec->Production()->getProtectionCode()
     * \return std::string the protection code.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getProtectionCode();
     */
    virtual std::string getProtectionCode()  const =0;

    /**
     * Sets the retest code. This code indicates whether a parts lot has been 
     * previously tested under the same test condition. 
     * \par Synopsis cscExec->Production()->setRetestCode(const std::string &data)
     * \param[in] data the retest code. STDF has the intepretion as follow: 
     * \arg Y: Lot was previously tested before
     * \arg N: Lot has not been previously tested.
     * \arg 0 - number : Number of times lot has been tested.
     * \par Example
     * cscExec->Production()->setRetestCode("1");
     */
    virtual void setRetestCode(const std::string &data) =0;

    /**
     * Returns the retest code. This code indicates whether a parts lot has been 
     * previously tested under the same test condition.
     * \par Synopsis cscExec->Production()->getRetestCode()
     * \return std::string the retest code.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getRetestCode();
     */
    virtual std::string getRetestCode()  const =0;

    /**
     * Sets the ROM code.
     * \par Synopsis cscExec->Production()->setROMCode(const std::string &data)
     * \param[in] data the ROM code.
     * \par Example
     * cscExec->Production()->setROMCode("12");
     */
    virtual void setROMCode(const std::string &data)=0;

    /**
     * Returns the ROM Code.
     * \par Synopsis cscExec->Production()->getROMCode()
     * \return std::string the ROM Code.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getROMCode();
     */
    virtual std::string getROMCode()  const =0;

    /**
     * Sets the date and time of the job setup.
     * \par Synopsis cscExec->Production()->setSetupTime(const std::string &data)
     * \param[in] data the date and time of the job setup.
     * \par Example
     * cscExec->Production()->setSetupTime("12:00 Jan 10, 2005");
     */
    virtual void setSetupTime(const std::string &data) = 0;

    /**
     * Returns the job set up time.
     * \par Synopsis cscExec->Production()->getSetupTime()
     * \return std::string the job set up time.
     * \par Example
     * std::string data; 
     * \n data = cscExec->Production()->getSetupTime();  
     */
    virtual std::string getSetupTime() const = 0;

    /**
     * Sets the specification name.
     * \par Synopsis cscExec->Production()->setSpecificationName(const std::string &data)
     * \param[in] data the specification name.
     * \par Example
     * cscExec->Production()->setSpecificationName("v1b");
     */
    virtual void setSpecificationName(const std::string &data) =0;

    /**
     * Returns the specification name.
     * \par Synopsis cscExec->Production()->getSpecificationName()
     * \return std::string the specification name.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getSpecificationName();
     */
    virtual std::string getSpecificationName()  const =0;

    /**
     * Sets the specification revision.
     * \par Synopsis cscExec->Production()->setSpecificationRevision(const std::string &data)
     * \param[in] data the specification revision.
     * \par Example
     * cscExec->Production()->setSpecifcationRevision("1s2");
     */
    virtual void setSpecificationVersion(const std::string &data) =0;

    /**
     * Returns the specification revision.
     * \par Synopsis cscExec->Production()->getSpecificationRevision()
     * \return std::string the specification revisio.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getSpecificationRevision();
     */
    virtual std::string getSpecificationVersion()  const =0;

    /**
     * Sets the station number.
     * \par Synopsis cscExec->Production()->setStationNumber(const std::string &data)
     * \param[in] data the station number.
     * \par Example
     * cscExec->Production()->setStationNumber("1s2");
     */
    virtual void setStationNumber(const std::string &data) =0;

    /**
     * Returns the station number.
     * \par Synopsis cscExec->Production()->getStationNumber()
     * \return std::string the station number.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getStationNumber();
     */
    virtual std::string getStationNumber()  const =0;

    /**
     * Sets the Sub lot ID.
     * \par Synopsis cscExec->Production()->setSubLotID(const std::string &data)
     * \param[in] data the sub lot ID.
     * \par Example
     * cscExec->Production()->setSubLotID("1s2");
     */
    virtual void setSublotID(const std::string &data) =0;

    /**
     * Returns the Sub lot ID.
     * \par Synopsis cscExec->Production()->getSubLotID()
     * \return std::string the Sub lot ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getSubLotID();
     */
    virtual std::string getSublotID()  const =0;

    /**
     * Sets the supervisor name.
     * \par Synopsis cscExec->Production()->setSupervisorName(const std::string &data)
     * \param[in] data the supervisor name.
     * \par Example
     * cscExec->Production()->setsupervisorName("David");
     */
    virtual void setSupervisorName(const std::string &data) =0;

    /**
     * Returns the supervisor name.
     * \par Synopsis cscExec->Production()->getSupervisorName()
     * \return std::string the supervisor name.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getSupervisorName();
     */
    virtual std::string getSupervisorName()  const =0;

    /**
     * Sets the temperature.
     * \par Synopsis cscExec->Production()->setTemperature(const std::string &data)
     * \param[in] data the temperature.
     * \par Example
     * cscExec->Production()->settTmperature("1s2");
     */
    virtual void setTemperature(const std::string &data) =0;

    /**
     * Returns the temperature.
     * \par Synopsis cscExec->Production()->getTemperature()
     * \return std::string the temperature.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTemperature();
     */
    virtual std::string getTemperature()  const =0;

    /**
     * Sets the test code.
     * \par Synopsis cscExec->Production()->setTestCode(const std::string &data)
     * \param[in] data the test code.
     * \par Example
     * cscExec->Production()->setTestCode("1s2");
     */
    virtual void setTestCode(const std::string &data) =0;

    /**
     * Returns the test code.
     * \par Synopsis cscExec->Production()->getTestCode()
     * \return std::string the test code.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTestCode();
     */
    virtual std::string getTestCode() const =0;

    /**
     * Sets the tester serial number.
     * \par Synopsis cscExec->Production()->setTesterSerialNumber(const std::string &data)
     * \param[in] data the tester serial number.
     * \par Example
     * cscExec->Production()->setTesterSerialNumber("1s2");
     */
    virtual void setTesterSerialNumber(const std::string &data) =0;

    /**
     * Returns the tester serial number.
     * \par Synopsis cscExec->Production()->getTesterSerialNumber()
     * \return std::string the tester serial number.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTesterSerialNumber();
     */
    virtual std::string getTesterSerialNumber()  const =0;

    /**
     * Sets the tester type.
     * \par Synopsis cscExec->Production()->setTesterType(const std::string &data)
     * \param[in] data the tester type.
     * \par Example
     * cscExec->Production()->setTesterType("1s2");
     */
    virtual void setTesterType(const std::string &data) =0;

    /**
     * Returns the tester type.
     * \par Synopsis cscExec->Production()->getTesterType()
     * \return std::string the tester type.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTesterType();
     */
    virtual std::string getTesterType()  const =0;

    /**
     * Sets the test facility ID.
     * \par Synopsis cscExec->Production()->setTestFacilityID(const std::string &data)
     * \param[in] data thetest facility ID.
     * \par Example
     * cscExec->Production()->setTestFacilityID("1s2");
     */
    virtual void setTestFacilityID(const std::string &data) =0;

    /**
     * Returns the test facility ID.
     * \par Synopsis cscExec->Production()->getTestFacilityID()
     * \return std::string the test facility ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTestFacilityID();
     */
    virtual std::string getTestFacilityID()  const =0;

    /**
     * Sets the test floor ID.
     * \par Synopsis cscExec->Production()->setTestFloorID(const std::string &data)
     * \param[in] data the test floor ID.
     * \par Example
     * cscExec->Production()->setTestFloorID("1s2");
     */
    virtual void setTestFloorID(const std::string &data) =0;

    /**
     * Returns the test floor ID.
     * \par Synopsis cscExec->Production()->getTestFloorID()
     * \return std::string the test floor ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTestFloorID();
     */
    virtual std::string getTestFloorID()  const =0;

    /**
     * Sets the lot ID.
     * \par Synopsis cscExec->Production()->setLotID(const std::string &id)
     * \param[in] id lot ID
     * \par Example
     * cscExec->Production()->setLotID("1s2");
     */
    virtual void setLotID(const std::string &id) =0;

    /**
     * Returns the Lot ID.
     * \par Synopsis cscExec->Production()->getLotID()
     * \return std::string the lot ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getLotID();
     */
    virtual std::string getLotID()  const =0;

    /**
     * Sets the test flow ID.
     * \par Synopsis cscExec->Production()->setTestFlowID(const std::string &data)
     * \param[in] data the test flow ID.
     * \par Example
     * cscExec->Production()->setTestFlowID("1s2");
     */
    virtual void setTestFlowID(const std::string &data) =0;

    /**
     * Returns the test flow ID.
     * \par Synopsis cscExec->Production()->getTestFloweID()
     * \return std::string the test flow ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTestFlowID();
     */
    virtual std::string getTestFlowID()  const =0;

    /**
     * Sets the test mode.
     * \par Synopsis cscExec->Production()->setTestMode(const std::string &data)
     * \param[in] data the test mode.
     * \par Example
     * cscExec->Production()->setTestMode("1s2");
     */
    virtual void  setTestMode(const std::string &data) =0;

    /**
     * Returns the test mode.
     * \par Synopsis cscExec->Production()->getTestMode()
     * \return std::string the test mode.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTestMode();
     */
    virtual std::string getTestMode()  const =0;

    /**
     * Sets the test setup ID.
     * \par Synopsis cscExec->Production()->setTestSetupID(const std::string &data)
     * \param[in] data the test setup ID.
     * \par Example
     * cscExec->Production()->setTestSetupID("1s2");
     */
    virtual void setTestSetupID(const std::string &data) =0;

    /**
     * Returns the test setup ID.
     * \par Synopsis cscExec->Production()->getTestSetupID()
     * \return std::string the test setup ID.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getTestSetupID();
     */
    virtual std::string getTestSetupID() const = 0;

    /**
     * Sets the user text.
     * \par Synopsis cscExec->Production()->setUserText(const std::string &data)
     * \param[in] data the user text.
     * \par Example
     * cscExec->Production()->setUserText("1s2");
     */
    virtual void setUserText(const std::string &data) =0;

    /**
     * Returns the user  text.
     * \par Synopsis cscExec->Production()->getUserText()
     * \return std::string the user text.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getUserText();
     */
    virtual std::string getUserText()  const =0;

    /**
     * Sets a user  value. User can create their own labels and values.
     * \par Synopsis cscExec->Production()->setUserValue(const std::string &data)
     * \param[in] key the user key.
     * \param[in] value the user  value.
     * \return void
     * \par Example
     * cscExec->Production()->setUserValue("myOwnLabel", "myOwnValue");
     */
    virtual void setUserValue(const std::string &key, const std::string &value) = 0;

    /**
     * Returns the user  value.
     * \par Synopsis cscExec->Production()->getUserValue(const std::string &key)
     * \param[in] key the user defined key.
     * \return std::string the user  value.
     * \par Example
     * std::string data;
     * \n data = cscExec->Production()->getUserValue("myKey");
     */
    virtual std::string getUserValue(const std::string &key) const = 0;

    /**
     * Returns a list of user keys(labels).
     * \par Synopsis cscExec->Production()->getUserKeys(std::vector<std::string> &userKeys)
     * \param[out] userKeys user key list to be filled
     * \par Example
     * vector<string> userKeys;
     * \n cscExec->Production()->getUserKeys(userKeys);
     */
    virtual void getUserKeys(std::vector<std::string> &userKeys)=0;

    /**
     * Returns the start time of the current lot.
     * \par Synopsis cscExec->Production()->getStartTime()
     * \return std::string the start time in string.
     * \par Example
     * std::string startTime = cscExec->Production()->getStartTime();
     */
    virtual std::string getStartTime() const = 0;

    /**
     * Returns the stop time of the current lot.
     * \par Synopsis cscExec->Production()->getStopTime()
     * \return std::string the stop time in string.
     * \par Example
     * std::string startTime = cscExec->Production()->getStopTime();
     */
    virtual std::string getStopTime() const = 0;

    /**
       Enable the generation of a new lot for every map. The ID for the
       the lot will be the concatenation of the lot ID and the map ID
       separated by the string specified by setNewLotOnMapSeparator().
       The default separator is a single underscore.
       \par Synopsis cscExec->Production()->enableNewLotOnMap()
       \pre Default Conditions: New lot on map is disabled.
    */ 
    virtual void enableNewLotOnMap() = 0;

    /**
       Disable the generation of a new lot for every map.
       \par Synopsis cscExec->Production()->disableNewLotOnMap()
    */ 
    virtual void disableNewLotOnMap() = 0;

    /**
       Get the generation of a new lot for every map mode.
       \par Synopsis cscExec->Production()->isNewLotOnMapEnabled()
       \return bool - The return is true if the mode is enabled.
    */ 
    virtual bool isNewLotOnMapEnabled() const = 0;

    /**
       Set the string to seperate the Lot and Map IDs. Set the value to the empty string for no separator.
       \par Synopsis cscExec->Production()->setNewLotOnMapSeparator(const std::string& separator)
       \param[in] separator string to separate the LotID from the MapID
       \pre Default Condition: The default separator is a single underscore ("_").
    */ 
    virtual void setNewLotOnMapSeparator(const std::string& separator) = 0;

    /**
       Get the separation string for the Lot and Map IDs.
       \par Synopsis cscExec->Production()->getNewLotOnMapSeparator()
       \return std::string - The separation string
    */ 
    virtual std::string getNewLotOnMapSeparator() const = 0;
};

#define  _CSC_PRODUCTION_INTERFACE_H_
#endif //_CSC_PRODUCTION_INTERFACE_H_

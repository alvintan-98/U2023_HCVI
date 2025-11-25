#ifndef EquipDB_h_included
#define EquipDB_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       EquipDB.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        27/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Credence GEM compliant equipment configuration file
//                  parser and database.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           27/1/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cfgequip.h"
#include "CfgItemHSMS.h"
#include "CfgItemEC.h"
#include "CfgItemSV.h"
#include "CfgItemDV.h"
#include "CfgItemAL.h"
#include "CfgItemCE.h"
#include "CfgItemTB.h"

namespace cgem
{

class CCFGEQUIP_API EquipDB  
{
public:

    typedef std::map<std::string, VID, std::less<std::string> > MapObjName;
    typedef std::pair<std::string, VID> PairObjName;

    typedef std::map<VID, CfgItemVAR*, std::less<VID> > MapVar;
    typedef std::pair<VID, CfgItemVAR*> PairVar;

    typedef std::map<VID, CfgItemAL*, std::less<VID> > MapAL;
    typedef std::pair<VID, CfgItemAL*>  PairAL;

    typedef std::map<VID, CfgItemCE*, std::less<VID> > MapCE;
    typedef std::pair<VID, CfgItemCE*>  PairCE;

	/**
    * Constructor.
    *
    * @param    pszCfgFileName pointer to zero terminated string,
    *           which represents the name of XML configuration file,
    *           that stores the equipment's GEM configuration data.
    *
    * @throws   CGEMErr exception.
    */
	EquipDB(const char* pszCfgFileName) throw (CGEMErr);
	
    /**
    * Destructor.
    */
    virtual ~EquipDB();

    /**
    * Gets the name of configuration configuration file.
    *
    * @return   string, which represents the configuration file name.
    */
    inline const std::string& getCfgFileName() const
    {
        return m_sCfgFileName;
    }

    /**
    * Gets CfgItemHSMS configuration item, which represents equipment HSMS
    * parameters.
    *
    * @return   pointer to CfgItemHSMS object, which represents equipment 
    *           HSMS parameters.
    */
    inline const CfgItemHSMS* getCfgItemHSMS() const
    {
        return m_pCfgItemHSMS;
    }

    /**
    * Gets CfgItemVAR configuration item, which represents a GEM variable.
    *
    * @param    nID variable ID.
    *
    * @return   pointer to CfgItemVAR object, which represents GEM variable.
    *
    * @throws   CGEMErr exception.
    */
    const CfgItemVAR* getCfgItemVAR(VID nID) const 
        throw (CGEMErr);

    /**
    * Gets CfgItemVAR configuration item, which represents a GEM variable.
    *
    * @param    pszVarName pointer to string, which contains the name 
    *           of variable.
    *
    * @return   pointer to CfgItemVAR object, represents GEM variable.
    *
    * @throws   CGEMErr exception.
    */
    const CfgItemVAR* getCfgItemVAR(const char* pszVarName) const 
        throw (CGEMErr);

    /**
    * Gets GEM variable ID.
    *
    * @param    pszVarName pointer to string, contains the name of variable.
    *
    * @return   variable ID.
    *
    * @throws   CGEMErr exception if no variable exists with given name.
    */
    VID getVarID(const char* pszVarName) const throw (CGEMErr);

    /**
    * Gets GEM variable name.
    *
    * @param    nID variable ID.
    *
    * @return   pointer to string, contains the name of variable.
    *
    * @throws   CGEMErr exception if no variable exists with given ID.
    */
    const char* getVarName(VID nID) const throw (CGEMErr);

    /**
    * Checks if GEM variable with given ID exists.
    *
    * @param    nID variable ID.
    *
    * @return   true if variable with given ID exists, false otherwise.
    */
    bool isVarExist(VID nID) const;

    /**
    * Gets the list of variables id.
    *
    * @param    lstVID reference to list of VID.
    *
    * @param    varType eGemVarType value, represents the type of
    *           variables, which id should be included in the list
    *
    * @param    bPublic true if only public variables id's will be used,
    *           false - all variable ids
    */
    void getVIDList(std::list<VID>& lstVID, eGemVarType varType,
        bool bPublic = true) const;

    /**
    * Gets the list of variables id.
    *
    * @param    lstVID reference to list of VID.
    */
    void getAllVIDList(std::list<VID>& lstVID) const;

    /**
    * Gets AL configuration item.
    *
    * @param    uiID alarm ID.
    *
    * @return   pointer to CfgItemAL object.
    *
    * @throws   CGEMErr exception.
    */
    const CfgItemAL* getCfgItemAL(VID uiID) const throw (CGEMErr);

    /**
    * Gets AL configuration item.
    *
    * @param    pszALName pointer to string, contains the name of alarm.
    *
    * @return   pointer to CfgItemAL object.
    */
    const CfgItemAL* getCfgItemAL(const char* pszALName) const throw (CGEMErr);

    /**
    * Gets AL variable ID.
    *
    * @param    pszALName pointer to string, contains the name of alarm.
    *
    * @return   alarm ID.
    *
    * @throws   CGEMErr exception if no alarm exists with given name.
    */
    VID getALID(const char* pszALName) const throw (CGEMErr);

    /**
    * Gets AL name.
    *
    * @param    nID alarm ID.
    *
    * @return   pointer to string, contains the name of alarm.
    *
    * @throws   CGEMErr exception if no alarm exists with given ID.
    */
    const char* getALName(VID nID) const throw (CGEMErr);

    /**
    * Gets the list of alarm id.
    *
    * @param    lstALID reference to list of alarm ID.
    */
    void getALIDList(std::list<VID>& lstALID) const;

    /**
    * Checks if alarm with given ID exists.
    *
    * @param    uiID alarm ID.
    *
    * @return   true is alarm with given ID exists, false otherwise.
    */
    bool isALExist(VID uiID) const;

    /**
    * Gets CE configuration item.
    *
    * @param    nID collection event ID.
    *
    * @return   pointer to CfgItemCE object.
    *
    * @throws   CGEMErr exception.
    */
    const CfgItemCE* getCfgItemCE(VID nID) const throw (CGEMErr);

    /**
    * Gets CE configuration item
    *
    * @param    pszCEName pointer to string, contains the name of 
    *           collection event.
    *
    * @return   pointer to CfgItemCE object.
    *
    * @throws   CGEMErr exception if no collection event 
    *           exists with given name.
    */
    const CfgItemCE* getCfgItemCE(const char* pszCEName) const 
        throw (CGEMErr);

    /**
    * Gets CE variable ID.
    *
    * @param    pszCEName pointer to string, contains the name of 
    *           collection event.
    *
    * @return   collection event ID.
    *
    * @throws   CGEMErr exception if no collection event 
    *           exists with given name.
    */
    VID getCEID(const char* pszCEName) const throw (CGEMErr);

    /**
    * Gets CE name.
    *
    * @param    nID collection event ID.
    *
    * @return   pointer to string, contains the name of collection event.
    *
    * @throws   CGEMErr exception if no collection event exists with given ID.
    */
    const char* getCEName(VID nID) const throw (CGEMErr);

    /**
    * Gets the list of collection events id.
    *
    * @param    lstCEID reference to list of collection events ID.
    */
    void getCEIDList(std::list<VID>& lstCEID) const;

    /**
    * Checks if collection event with given ID exists.
    *
    * @param    nID collection event ID.
    *
    * @return   true is variable with given ID exists, false otherwise.
    */
    bool isCEExist(VID nID) const;

    /**
    * Gets the list of tables, represented as CfgItemTB objects.
    *
    * @return   list of tables.
    */
    inline const std::list<CfgItemTB*>& getTables() const
    {
        return m_lstTables;
    }

protected:

    CfgItemVAR* getVar(VID nID) const throw (CGEMErr);
    CfgItemAL*  getAL(VID nID) const throw (CGEMErr);
    CfgItemCE*  getCE(VID nID) const throw (CGEMErr);

    CfgItemHSMS* m_pCfgItemHSMS;
    MapVar m_mapVar;
    MapObjName m_mapVarName;

    MapAL m_mapALItems;
    MapObjName m_mapALName;

    MapCE m_mapCEItems;
    MapObjName m_mapCEName;
    std::list<CfgItemTB*> m_lstTables;

private:

    void parseXMLFile() throw (CGEMErr);
    void validate() throw (CGEMErr);
    void cleanup();

    void addVarToDB(CfgItemVAR* pVar) throw (CGEMErr);
    void addALToDB(CfgItemAL* pAL) throw (CGEMErr);
    void addCEToDB(CfgItemCE* pCE) throw (CGEMErr);
    void addTBToDB(CfgItemTB* pTB) throw (CGEMErr);

    std::string m_sCfgFileName;
};

}; //namespace cgem

#endif // #ifndef EquipDB_h_included

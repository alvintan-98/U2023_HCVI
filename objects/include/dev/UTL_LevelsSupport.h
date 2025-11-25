/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.
#include "dev/UTL_ModelSupport.h"
#include <stdint.h>

// ***************************************************************************** 
// dev/UTL_LevelsSupport.h
// ***************************************************************************** 
//
#include <map>

class UTLLevels;

/// @file
/// @brief Defines @ref LevelsSupport
/// @defgroup LevelsSupport Extended Levels and PinType APIs
/// @par Description
/// The Extended Levels support is a collection of objects that extend the Unison Levels and PinType objects for the driver developer.
/// The user syntax is available under the UTL::Levels and UTL::PinType objects which can be found in the user on-line documentation. 
/// The extended syntax provides additional syntax needed for the driver to integrate with information that the user can specify in 
/// the Unison Levels object (LevelsTool) and PinType object (PackageTool) .
/// @par
/// The Extended Levels support is composed two groups of objects:
///- UTLLevels and UTLColumn
///- UTLPinType
/// @{
/// @ingroup ModelSupport

// @brief Base Levels Column object
/// @par
/// The UTLColumn object is derived from UTLBaseWrapper and is a base class that is used to support a set of Levels column types:
///- Digital Column type
///- VI Column type
///- DCTest Column type
///- Sequenced Power Column type
///- Sequenced Power Column type

class UTLColumn : public UTLBaseWrapper { 
   public: 
      UTLColumn(); 
      UTLColumn(unsigned int id); 
      UTLColumn(const UTLColumn &); 
      ~UTLColumn(); 
/// @par
/// The GetParent method is used to get an instance of the parent UTLLevels class.
      UTLLevels GetParent() const; 
/// @par
/// The GetTitle method returns the user specified Title for the column.
      const UTL::StringS GetTitle() const; 
/// @par
/// The GetPins method returns the UTL::Expression representing the user specified pins for the column. This method is typically
/// used to provide information to a Master Cell List. An @ref ms210 of the usage is provided in the Model Support overview.
      const UTL::Expression GetPins() const;
/// @par
/// The AddHardwareCell method is used to submit a parameter to the MasterCellList of the parent Levels object. An @ref ms210 of the usage is provided in the Model Support overview.
      void AddHardwareCell(int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const UTL::Expression &value, int modifier);
protected:
/// @cond DoNotProcess
      static void *GetColumnObj(unsigned int id);
/// @endcond
};

// @brief Digital Levels Column object
/// @par
/// The UTLDigitalColumn object is derived from UTLColumn and represents the information that the user can program into a
/// digital column type (LEVELS_COL_TYPE = DIGITAL_COLUMN).
class UTLDigitalColumn : public UTLColumn {
   public: 
      UTLDigitalColumn(); 
      UTLDigitalColumn(unsigned int id); 
      UTLDigitalColumn(const UTLDigitalColumn &); 
      ~UTLDigitalColumn(); 
      UTLDigitalColumn &operator = (const UTLDigitalColumn &);

/// @par
/// Delay value Expression.
      const UTL::Expression GetDelay() const;
/// @par
/// VIL (driver low) value Expression.
      const UTL::Expression GetVil() const;
/// @par
/// VIH (driver high)  value Expression.
      const UTL::Expression GetVih() const;
/// @par
/// VOL (compare low)  value Expression.
      const UTL::Expression GetVol() const;
/// @par
/// VOH (compare high) value Expression.
      const UTL::Expression GetVoh() const;
/// @par
/// IOL (active load sink) value Expression.
      const UTL::Expression GetIol() const;
/// @par
/// IOH (active load source) value Expression.
      const UTL::Expression GetIoh() const;
/// @par
/// VREF (VTT) value Expression.
      const UTL::Expression GetVref() const;
/// @par
/// Resistive Load Voltage value Expression.
      const UTL::Expression GetRlv() const;
/// @par
/// Termination clamp high value Expression.
      const UTL::Expression GetClampHi() const;
/// @par
/// Termination clamp low value Expression.
      const UTL::Expression GetClampLo() const;

/// @par
/// The GetVilVih Expression returns an expression that represents VIL but will cause both VIL and VIH to be updated
/// within the context of a Search, Characterization, or Shmoo Plot. Use this method when the driver has restrictions
/// on separation between VIL and VIH.
      const UTL::Expression GetVilVih() const;
/// @par
/// The GetVihVil Expression returns an expression that represents VIH but will cause both VIL and VIH to be updated
/// within the context of a Search, Characterization, or Shmoo Plot. Use this method when the driver has restrictions
/// on separation between VIL and VIH.
      const UTL::Expression GetVihVil() const;
/// @par
/// The GetClampHiLo Expression returns an expression that represents ClampHi but will cause both ClampLo and ClampHi to be updated
/// within the context of a Search, Characterization, or Shmoo Plot. Use this method when the driver has restrictions
/// on separation between ClampLo and ClampHi.
      const UTL::Expression GetClampHiLo() const;
/// @par
/// The GetClampLoHi Expression returns an expression that represents ClampLo but will cause both ClampLo and ClampHi to be updated
/// within the context of a Search, Characterization, or Shmoo Plot. Use this method when the driver has restrictions
/// on separation between ClampLo and ClampHi.
      const UTL::Expression GetClampLoHi() const;
};

// @brief Sequenced Power Levels Column object
/// @par
/// The UTLPowerSeqColumn object is derived from UTLColumn and represents the information that the user can program into a
/// sequenced power column type (LEVELS_COL_TYPE = SEQ_POWER_COLUMN).
class UTLPowerSeqColumn : public UTLColumn {
   public: 
      UTLPowerSeqColumn(); 
      UTLPowerSeqColumn(unsigned int id); 
      UTLPowerSeqColumn(const UTLPowerSeqColumn &); 
      ~UTLPowerSeqColumn(); 
      UTLPowerSeqColumn &operator = (const UTLPowerSeqColumn &); 
      
      const UTL::Expression GetDelay() const; 
      const UTL::Expression GetVcc() const;
      const UTL::Expression GetStepValue() const;
      const UTL::Expression GetStepDelay() const;
};

// @brief VI Levels Column object
/// @par
/// The UTLVIColumn object is derived from UTLColumn and represents the information that the user can program into a
/// VI column type (LEVELS_COL_TYPE = VI_COLUMN).
class UTLVIColumn : public UTLColumn {
   public: 
      UTLVIColumn(); 
      UTLVIColumn(unsigned int id); 
      UTLVIColumn(const UTLVIColumn &); 
      ~UTLVIColumn(); 
      UTLVIColumn &operator = (const UTLVIColumn &); 
      
/// @par
/// Delay value Expression.
      const UTL::Expression GetDelay() const; 
/// @par
/// Force value Expression.
      const UTL::Expression GetForceValue() const;
/// @par
/// Force range value Expression.
      const UTL::Expression GetForceRange() const;
/// @par
/// Measure range value Expression.
      const UTL::Expression GetMeasureRange() const;
/// @par
/// Clamp high value Expression.
      const UTL::Expression GetClampHi() const; 
/// @par
/// Clamp low value Expression.
      const UTL::Expression GetClampLo() const;
};

// @brief DCTest Levels Column object
/// @par
/// The UTLDCTestColumn object is derived from UTLColumn and represents the information that the user can program into a
/// DCTest column type (LEVELS_COL_TYPE = DCTEST_COLUMN). The DCTest feature is supplied to give the user a way to specify
/// DC level testing on DUT pins that require different setup values. This is provided so all pins can be tested in parallel.
class UTLDCTestColumn : public UTLColumn { 
   public: 
      UTLDCTestColumn(); 
      UTLDCTestColumn(unsigned int id); 
      UTLDCTestColumn(const UTLDCTestColumn &); 
      ~UTLDCTestColumn(); 
      UTLDCTestColumn &operator = (const UTLDCTestColumn &); 
      
/// @par
/// Delay value Expression.
      const UTL::Expression GetDelay() const; 
/// @par
/// Force value Expression.
      const UTL::Expression GetForceValue() const; 
/// @par
/// Force range value Expression.
      const UTL::Expression GetForceRange() const;
/// @par
/// Measure range value Expression.
      const UTL::Expression GetMeasureRange() const;
/// @par
/// Clamp high value Expression.
      const UTL::Expression GetClampHi() const; 
/// @par
/// Clamp low value Expression.
      const UTL::Expression GetClampLo() const;
/// @par
/// Test limit high value Expression.
      const UTL::Expression GetLimitHi() const;
/// @par
/// Test limit low value Expression.
      const UTL::Expression GetLimitLo() const;
};

// @brief SerDes Levels Column object
/// @par
/// The UTLSerdesColumn object is derived from UTLColumn and represents the information that the user can program into a
/// SerDes column type (LEVELS_COL_TYPE = SERDES_COLUMN).
class UTLSerdesColumn : public UTLColumn {
   public: 
      UTLSerdesColumn(); 
      UTLSerdesColumn(unsigned int id); 
      UTLSerdesColumn(const UTLSerdesColumn &); 
      ~UTLSerdesColumn(); 
      UTLSerdesColumn &operator = (const UTLSerdesColumn &);

/// @par
/// VSWING (driver swing) value Expression.
      const UTL::Expression GetVswing() const;
/// @par
/// VIL (driver low) value Expression.
      const UTL::Expression GetVil() const;
/// @par
/// VIH (driver high) value Expression.
      const UTL::Expression GetVih() const;
/// @par
/// Output out of band value Expression.
      const UTL::Expression GetVob() const;
/// @par
/// Output differential value Expression.
      const UTL::Expression GetVod() const;
/// @par
/// Common differential value Expression.
      const UTL::Expression GetVcom() const;
/// @par
/// Reference voltage value Expression.
      const UTL::Expression GetVref() const;
/// @par
/// Driver emphasis value Expression.
      const UTL::Expression GetEmphasis() const;
/// @par
/// Compare equalization value Expression.
      const UTL::Expression GetEqualization() const;
};

/// @cond DoNotProcess
class UTLDigitalCalColumn : public UTLColumn {
   public: 
      UTLDigitalCalColumn(); 
      UTLDigitalCalColumn(unsigned int id); 
      UTLDigitalCalColumn(const UTLDigitalCalColumn &); 
      ~UTLDigitalCalColumn(); 
      UTLDigitalCalColumn &operator = (const UTLDigitalCalColumn &);

      const UTL::Expression GetVref2Vih() const;
      const UTL::Expression GetVref2Vil() const;
      const UTL::Expression GetVih2Vref() const;
      const UTL::Expression GetVil2Vref() const;
      const UTL::Expression GetVil2Vih() const;
      const UTL::Expression GetVih2Vil() const;
};
/// @endcond

// @brief Levels object
/// @par
/// The UTLLevels object is derived from UTLBaseWrapper and represents the the UTL::Levels object. This object extends the
/// API of the Levels object by providing access to services on the LevelsColumn objects that a Levels object is composed of.
class UTLLevels : public UTLBaseWrapper {
      public: 
         UTLLevels(); 
         UTLLevels(unsigned int id); 
         UTLLevels(const UTLLevels &); 
         ~UTLLevels(); 
         UTLLevels &operator = (const UTLLevels &); 

/// @par
/// Return the name of the Levels object.
         const char *GetName() const;
/// @par
/// Return the number columns specified in the Levels object.
         int GetNumColumns() const; 
/// @par
/// Return the Levels Column type for the specified column index.
         UTL::LEVELS_COL_TYPE GetColumnType(int col_index) const; 
/// @par
/// Return an instance of a digital Levels column for the specified column index. If the the column at the
/// specified index is not equal to the UTL::LEVELS_COL_TYPE of UTL::DIGITAL_COLUMN, the returned object
/// will not be valid. 
         UTLDigitalColumn GetDigitalColumn(int col) const; 
/// @par
/// Return an instance of a sequenced power Levels column for the specified column index. If the the column at the
/// specified index is not equal to the UTL::LEVELS_COL_TYPE of UTL::SEQ_POWER_COLUMN, the returned object
/// will not be valid. 
         UTLPowerSeqColumn GetPowerSeqColumn(int col) const; 
/// @par
/// Return an instance of a VI Levels column for the specified column index. If the the column at the
/// specified index is not equal to the UTL::LEVELS_COL_TYPE of UTL::VI_COLUMN, the returned object
/// will not be valid. 
         UTLVIColumn GetVIColumn(int col) const; 
/// @par
/// Return an instance of a DCTest Levels column for the specified column index. If the the column at the
/// specified index is not equal to the UTL::LEVELS_COL_TYPE of UTL::DCTEST_COLUMN, the returned object
/// will not be valid. 
         UTLDCTestColumn GetDCTestColumn(int col) const; 
/// @par
/// Return an instance of a SerDes Levels column for the specified column index. If the the column at the
/// specified index is not equal to the UTL::LEVELS_COL_TYPE of UTL::SERDES_COLUMN, the returned object
/// will not be valid. 
         UTLSerdesColumn GetSerdesColumn(int col) const; 
/// @cond DoNotProcess
         UTLDigitalCalColumn GetDigitalCalColumn(int col) const; 
         
         UTL::LEVELS_COL_TYPE GetLevelsColType(int type) const;
/// @endcond
      private:
         void Init();
         std::map<int, int> m_levelsTypeMap;
};

// ***************************************************************************** 

class UTLVIPinType;
class UTLSerdesPinType;
class utl_IPinML;

// @brief Extended PinType object
/// @par
/// The UTLPinType object provides extended API to the UTL::PinType object. Most PinType object share a
/// common set of fields. The user creates PinType objects to provide hints to the functionality of the
/// DUT pins. In return, the user is provided the ability to specify maximum and minimum contraints for
/// controlling the driver program. This feature is used to protect the DUT for accidents that the engineer
/// may make in the development and debug of the test program. Another feature is the ability to have the
/// pins initialized to represent the user constraints at two optional intervals, at start of test (called
/// "one time" or at of a test node (called "PT ranges"). Typically this feature is applied to DC instruments
/// for setting up the ranges and clamp settings.
///
/// At present Unison supports the following types of PinTypes:
///- PINTYPE_DIGITAL_PIN - Digital DUT pin - DIGITAL and VI drivers
///- PINTYPE_DSP_PIN - DSP (DIG/AWG) pin - DSP and VI drivers
///- PINTYPE_RF_PIN - RF pin - RF and VI drivers
///- PINTYPE_VI_PIN - VI (DC) pin - VI driver
///- PINTYPE_NULL_PIN - Not a DUT pin (internal bond pins) or no connect
///- PINTYPE_GROUND_PIN - Non active DUT ground pin
///- PINTYPE_CBIT_PIN - Used to identify control bits - CBIT driver
///- PINTYPE_RESOURCE_PIN - General resource, way to disable pin type features
///- PINTYPE_TMU_PIN - TMU pin - TMU and VI drivers
///- PINTYPE_SERDES_PIN - Serdes DUT pin - SERDES and VI drivers
///
/// UTLPinType is derived from UTLBaseWrapper and provides most of the features needed by the driver. At present
/// there are two other pin type classes that provide extended capabilities for VI pins and SerDes pins.

class UTLPinType : public UTLBaseWrapper {
     public:
         UTLPinType(); 
         UTLPinType(unsigned int id); 
         UTLPinType(const UTLPinType &); 
         ~UTLPinType(); 
         UTLPinType &operator = (const UTLPinType &); 

/// @par
/// Returns the PinType object for this PinType.
	UTL::PinType GetPinTypeObject() const;
/// @par
/// Used to tell Adapterboard resolve to shut down program execution until error is corrected.
/// Error should be displayed to user in driver using UTL_ReportError.
	void SetResolveError();
/// @par
/// Return the basic type this PinType is configured to.
	UTL::PintypeTypeS GetBasicType() const;
/// @par
/// Returns the pin group that the PinType represents.
	const UTL::PinML GetPin() const;
/// @par
/// Returns expression representing the PinType pin group.
	UTL::Expression GetPinGroupExpr() const;
/// @par
/// Returns true if there are any user defined constraint expressions assigned on PinType.
	bool HasUserDefinedValues(const UTL::PintypeConstraintTypeS &type, bool IsMaxConstraint) const;
/// @par
/// Stuffs values of user defined constraints or UTL_VOID. Will return true if either min or max has a user defined
/// value. Used for reading the constraints.
	bool GetUserConstraints(const UTL::PintypeConstraintTypeS &type, UTL::FloatS &Min, UTL::FloatS &Max) const;
/// @par
/// Returns expresion representing the maximum absolute of the specified user constraint. This will
/// return NULL if there are no user constraint. This is provided as a service to the driver developer.
	UTL::Expression GetMaxAbsExpr(const UTL::PintypeConstraintTypeS &type) const;
/// @par
/// Updates the hardware constraint for the specified hardware type specific to this PinType. This
/// is used to dynamically control the constraint for ganging or contraints that change based of modes.
	void UpdateHWConstraint(int hw_type, const UTL::PintypeConstraintTypeS &type, double min_constraint, double max_constraint);
/// @par
/// Add a record to the PTRanges MasterCellList (executed before each FlowNode in the test flow).
	void AddCellToPTRanges(int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const UTL::Expression &value, int modifier);
/// @par
/// Add a record to the PTOneTime MasterCellList (executed before test program flow).
	void AddCellToPTOneTime(int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const UTL::Expression &value, int modifier);
/// @par
/// Returns UTLVIPinType for this PinType if basic type equals Power, will not be valid if not of correct type
	UTLVIPinType GetVIPinType();
/// @par
/// Returns UTLVIPinType for this PinType if basic type equals Power, will not be valid if not of correct type
	const UTLVIPinType GetVIPinType() const;
/// @par
/// Returns UTLSerdesPinType for this PinType if basic type equals Serdes, will not be valid if not of correct type
	UTLSerdesPinType GetSerdesPinType();
/// @par
/// Returns UTLSerdesPinType for this PinType if basic type equals Serdes, will not be valid if not of correct type
	const UTLSerdesPinType GetSerdesPinType() const;
/// @par
/// Will stuff specified Expr object with Constraint expression for specified pins and return true if successful. 
/// MaxExpr should be set to false for Min Constraint expression and true for Max Constraint expression.
	static bool GetConstraintExpr(const utl_IPinML &pins, const UTL::PintypeConstraintTypeS &type, bool MaxExpr, UTL::Expression &Expr);

/// @par
/// Create expressions for the HW type constraints.
	static void CreateHWTypeConstraintExpr (int hwtype, const UTL::PintypeConstraintTypeS &type, double min, double max);


	static const unsigned int ResetID;		// indicates start of new Adapterboard
     private:
};

// @brief Extended VI PinType object
/// @par
/// The UTLVIPinType is derived from UTLBaseWrapper and provides capability specific to VI pins. The
/// difference is that the VI PinType has it's own set of control flags that are set by the user and
/// the VI PinType has additional use model for setting power supply compensation.
///
/// The UTLVIPinType can only be created using the UTLPinType::GetVIPinType method.

class UTLVIPinType : public UTLBaseWrapper {
     public:
	enum Fields {
	    AbsLoadComp,		///- Absolute max of LoadComp Min and Max
	    AbsICCMax,			///- Absolute max of ICCMax Min and Max
	    PowerSupplyMin,		///- Min constraint of PowerSupply
	    PowerSupplyMax,		///- Max constraint of PowerSupply
	    TimeConst,			///- Timing constant
	    Gain			///- And Gain
	};
	enum ControlFlags {
	    AllowGanging,		///- Allow ganging if true
//	    AddToPTOneTime,		///- Add to PTOneTime MasterCellList
//	    AddToPTRanges		///- Add to PTRanges MasterCellList
	};
	UTLVIPinType(); 
	UTLVIPinType(const UTLVIPinType &); 
	~UTLVIPinType(); 
	UTLVIPinType &operator = (const UTLVIPinType &); 

/// @par
/// Returns the PinType object for this PinType
	UTL::PinType GetPinTypeObject() const;
/// @par
/// Returns the pin group that the PinType represents
	const UTL::PinML GetPin() const;
/// @par
/// Returns expression representing the PinType pin group
	UTL::Expression GetPinGroupExpr() const;
/// @par
/// Get Expected current. If user has not defined ICCMax this will return UTL_VOID. Used for Ganging setting
	const UTL::FloatS GetMaxAbsoluteCurrent() const;
/// @par
/// Test condition of control flag
	bool CheckControlFlag(ControlFlags flag) const;
/// @par
/// Test to see if user defined values are set for specified field
	bool HasUserDefinedValues(Fields field) const;
/// @par
/// Get expression representing specified field
	UTL::Expression GetFieldExpression(Fields field) const;

	friend class UTLPinType;
     private:
         UTLVIPinType(unsigned int id); 		// made private to insure only UTLPinType can initialize it
};

class UTLSerdesPinType : public UTLBaseWrapper {
     public:
        enum Fields {
            SyncKey             ///- SyncKey definition for the Serdes PinType
        }; // enum Fields
        enum CouplingType {
            AC_Coupling,	///- Use AC coupling
            DC_Coupling		///- Use DC coupling
        }; // enum CouplingType
        UTLSerdesPinType ();
        UTLSerdesPinType (const UTLSerdesPinType &);
        ~UTLSerdesPinType ();
        UTLSerdesPinType &operator= (const UTLSerdesPinType &);

/// @par
/// Returns the PinType object for this PinType
        UTL::PinType GetPinTypeObject () const;
/// @par
/// Returns expression representing the PinType pin group
        UTL::Expression GetPinGroupExpr () const;
/// @par
/// Get expression representing specified field
        UTL::Expression GetFieldExpression (Fields field) const;
/// @par
/// Add a record to the PTOneTime MasterCellList (executed before test program flow)
        void AddCellToPTOneTime (int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const UTL::Expression &value, int modifier);
/// @par
/// Returns the coupling type for the pin type
        UTLSerdesPinType::CouplingType GetCoupingType () const;

        friend class UTLPinType;

     private:
         UTLSerdesPinType (unsigned int id);             // made private to insure only UTLPinType can initialize it
}; // class UTLSerdesPinType
/// @}



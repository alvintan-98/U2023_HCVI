#pragma once

#include "expr.hxx"
#include "stage_dependencies.h"
#include "symtab.hxx"

/*
 * The following enums, structs, and classes are to support EVO_PinType
 *
 *
 */

/*
 * EVP_AllConstraint is a list of all the possible "constraints" for
 * any pin type (normal, analog, power, etc.).  This also represents
 * the list of constraints for ev_hwcs.  When adding constraints here
 * also add to the evp_AllPinTypeData instance of evp_TSPinTypeData.
 * This will automatically update ev_hwcs (EVP_HWCSPinType).  Of course,
 * also add the constraint to the appropriate evp_TSPinTypeData objects
 * for the specific pin types.
 */
enum EVP_AllConstraint
{
    EVP_PinVoltage,
    EVP_PinCurrent,
    EVP_Vswing,
    EVP_Vil,
    EVP_Vih,
    EVP_Vol,
    EVP_Voh,
    EVP_Iol,
    EVP_Ioh,
    EVP_Vref,
    EVP_Vob,
    EVP_Vod,
    EVP_Vcom,
    EVP_ClampLo,
    EVP_ClampHi,
    EVP_LoadComp,
    EVP_PowerLevel,
    EVP_NumAllConstraint			// end of array
};

const char *EVP_AllConstraintName (EVP_AllConstraint);

/*
 * EVP_CellExprMap is a list of all possible CellExpr's.  The enum
 * value is the index into the CellExpr member of EVO_PinType.  Each
 * derived type must have a list of the appropriate values.
 */

enum EVP_CellExprMap {
    EVP_CE_PSComp,
    EVP_CE_VccMin,
    EVP_CE_VccMax,
    EVP_CE_IccMax,
    EVP_CE_T1,
    EVP_CE_T2,
    EVP_CE_Gain,
    EVP_CE_PinVoltageLow,
    EVP_CE_PinVoltageHigh,
    EVP_CE_PinCurrent,
    EVP_CE_CvhPinVoltage,
    EVP_CE_SerdesSyncWord,
    EVP_CE_LAST      /* EVP_CE_LAST must always be the last entry */
};

enum EVP_CellExprInstall {
    EVP_PTNone,
    EVP_PTOneTime,
    EVP_PTRanges
};

/*
 * Each type that needs to install cell expr's into an MCL must define a unique
 * evp_CEMapData array.  The evp_CEMapData stuct will be passed into GetCellExprString
 * as a reference to get the expr string.
 */

struct evp_CEMapData {
    EVP_CellExprMap Index;		/* index into EVO_PinType's CellExpr, CellReg, and CellFlag member arrays */
    EVP_AllConstraint Constraint;	/* which constraint this cell expr is associated with (not always applicable) */
    int Reg;				/* which register this cell expr will be installed with */
    int Flag;				/* flags which cell expr will be installed with */
    EVP_CellExprInstall Install;	/* which MCL this cell expr will be installed in */
};

/*
 * EVP_AllColumn represents the columns for the constraints (min and max)
 * Any exception to this, such as High Power PinType, must support the
 * exception entirely in the EVP_BasePinType derived class.
 */
enum EVP_AllColumn
{
    EVP_ColumnMin,
    EVP_ColumnMax
};

const char *EVP_AllColumnName (EVP_AllColumn);

/*
 * Struct to hold all the constraint specific info. Each unique type will define
 * a subset of the constraints from EVP_AllConstraint and the order they should
 * appear in the tool.
 */
struct evp_TSPinTypeData {
    EVP_AllConstraint	Constraint;
    const char		*Unit;
    int			Register;
    bool     	Atomic;                    // Vinh
};

struct EVP_DirectionName {
    ev_RTLS_pin_direction Direction;
    const char *Name;
};

struct EVP_ModeName {
    ev_RTLS_pin_mode Mode;
    const char *Name;
};

enum EVP_Coupling {
    EVP_COUPLING_DC,
    EVP_COUPLING_AC
};


struct EVP_CouplingName {
    EVP_Coupling Coupling;
    const char *Name;
};



/*
 * EVP_BasePinType is the base class for the specific pin types (normal, analog, power, etc.)
 * This class defines an interface to access the constraint data from each of the pintypes.
 * The types that have no constraints, CBit and NULL, will simply use this an instance of this
 * base type as the default behavior will be implemented here and the specific types will
 * override this behavior as needed.
 */
class EVP_BasePinType : public BaseSharedObject
{
    public:

	EVP_BasePinType (EVO_PinType &parent, ev_RTLS_pin_type type);
	EVP_BasePinType (const EVP_BasePinType &other, const EVO_PinType &parent);
	virtual ~EVP_BasePinType ();

        void Destruct()
        {
            SetVPtr(Type);
            delete this;
        }

		/* Allows access to the Type value.  This is valid for all types and
		 * will match the index in the Parent's (EVO_PinType) EVP_BasePinTypeArray
		 * member.
		 */
	ev_RTLS_pin_type GetType () const;

		/* Allows access to common fields within the specific types.  The fields
		 * are: Direction, Mode, and Mux
		 * All fields are not appropriate for all types. Use the Valid functions
		 * to determine if the field is appropriate and the Get and Set functions
		 * to retrieve the value or set the value.  If the Get/Set functions are
		 * called on an invalid field the values will thrown away for Set and a
		 * default (TR_NO_INT equiv - see stage_dependencies.h) will be returned
		 * for Get.
		 */
	bool ValidDirection () const;
	void SetDirection (ev_RTLS_pin_direction direction);
	ev_RTLS_pin_direction GetDirection () const;

	bool ValidMux () const;
	void SetMux (bool mux);
	bool GetMux () const;

	bool ValidManagedPower () const;
	void SetManagedPower (bool managed);
	bool GetManagedPower () const;

	bool ValidCoupling () const;
        void SetCoupling (EVP_Coupling coupling);
	EVP_Coupling GetCoupling () const;

	bool ValidSyncWord () const;
	void SetSyncWord (const char *sword);
	const Expr* GetSyncWord () const;
	const char* GetSyncWordString () const;

		/*
		 * Used to set the Expression value.  Will return TRUE if successful
		 * or FALSE if unsuccessful.  A reason for a FALSE return value would
		 * be a row or column that is out of range for the currently set Type.
		 * Use value = NULL to clear a field.
		 */
	bool SetValue (int row, int column, const char *value);

		/* Returns a const pointer to the expression object at a specific location.  If the
		 * expression doesn't exist it will NOT create one and return NULL. */
	const Expr *GetExpr (int row, int column) const;

		/* Returns a const pointer to the expression object with the users value.  If the
		 * expression doesn't exist it will NOT create one and return NULL.  If the value
		 * is the system default value (ev_hwcs) it will also return NULL.  The exception
		 * is if this is the ev_hwcs object, then it will return the system default value.
		 */
	const Expr *GetUserExpr (int row, int column) const;

	EVO_PinType *GetParent () const;
	const EVO_PinType *GetParentConst () const;

	const evp_TSPinTypeData *GetPinTypeData () const;

		/*
		 * GetNumCE returns the number of CellExpr's for the Type.
		 * GetCEData returns an array of evp_CEMapData values that are used to create cell
		 *           exprs for this type
		 */
	int GetNumCE () const;
	const evp_CEMapData *GetCEData () const;
	const char *GetCellExprString (const evp_CEMapData &data) const;

	void RemoveCellList ();
	void AddCellList ();

	int GetNumRowsI () const;
	const char *GetRowNameI (int row) const;

	int GetNumColumnsI () const;
	const char *GetColumnNameI (int column) const;

	int GetNumBehaviorFlags() const;			// returns the number of bits
	const char *GetBehaviorFlagName(int row) const;		// returns name of behavior flag (ASCII name)
	const char *GetBehaviorFlagDesc(int row) const;		// returns description of behavior flag (PackageTool)
	bool GetBehaviorFlag(int row) const;			// returns the value of a specific flag
	void SetBehaviorFlag(int row, bool value);		// sets the value of a specific flag

	void ProcessCellList ();

	bool Validate () const;

	double GetMaxCurrent () const;

	const char *GetParentName () const;

	bool GetIsDefault (int row, int column) const;

	/*
	 * To remove warning Warning: EVP_BasePinType::DebugDump hides the
	 * function BaseSharedObject::DebugDump(FILE*, int) const.
	 */
	void DebugDump (FILE * = stderr, int = 0) const
	{ EV_ASSERT0(FALSE,"Method not defined"); }

	void DebugDump (FILE *file, unsigned int indent, const char *selector) const;
	void DebugDump_dbg (FILE *file = stderr, unsigned int indent = 0, const char *selector = NULL) const;

    protected:
	ev_RTLS_pin_type Type;

	Expr *AllocExpr (int row, int column);

	bool InitializeExpr (int row, int column, int factor = 1, bool force = FALSE);

	void DeleteConstraint (int row, int column);
	void AddConstraint (int row, int column);

	void SetIsDefault (int row, int column, bool def);

	virtual void DebugDump__vtl (FILE *file, unsigned int indent, const char *selector) const;
	void SetVPtr(int which) const;

	virtual void AddCellList__vtl ();

	void UpdateMaxAbsExpr(int row);
    private:

	EVO_PinTypePtr Parent;

	int GetParentRow (int row) const;
	int GetParentColumn (int column) const;

	virtual void ProcessCellList__vtl ();

	virtual bool SetValue__vtl (int row, int column, const char *value);

	virtual Expr *AllocExpr__vtl (int row, int column);

	virtual bool InitializeExpr__vtl (int row, int column, int factor, bool force);

	virtual void DeleteConstraint__vtl (int row, int column);
	virtual void AddConstraint__vtl (int row, int column);

	virtual const Expr *GetExpr__vtl (int row, int column) const;
	virtual const Expr *GetUserExpr__vtl (int row, int column) const;

	virtual bool ValidDirection__vtl () const;
	virtual void SetDirection__vtl (ev_RTLS_pin_direction direction);
	virtual ev_RTLS_pin_direction GetDirection__vtl () const;

	virtual bool ValidMux__vtl () const;
	virtual void SetMux__vtl (bool mux);
	virtual bool GetMux__vtl () const;

	virtual bool ValidManagedPower__vtl () const;
	virtual void SetManagedPower__vtl (bool managed);
	virtual bool GetManagedPower__vtl () const;

	virtual bool ValidCoupling__vtl () const;
	virtual void SetCoupling__vtl (EVP_Coupling coupling);
	virtual EVP_Coupling GetCoupling__vtl () const;

	virtual bool ValidSyncWord__vtl () const;
	virtual void SetSyncWord__vtl (const char* sword);
	virtual const Expr* GetSyncWord__vtl () const;
	virtual const char* GetSyncWordString__vtl () const;

	virtual const evp_TSPinTypeData *GetPinTypeData__vtl () const;

	virtual int GetNumCE_vtl () const;
	virtual const evp_CEMapData *GetCEData__vtl () const;
	virtual const char *GetCellExprString__vtl (const evp_CEMapData &data) const;
	virtual int GetCellExprIndex__vtl (reg_names reg, int flag) const;

	virtual void RemoveCellList__vtl ();

	virtual int GetNumRowsI__vtl () const;
	virtual const char *GetRowNameI__vtl (int row) const;

	virtual int GetNumColumnsI__vtl () const;
	virtual const char *GetColumnNameI__vtl (int column) const;

	virtual bool Validate__vtl () const;

	void RenameExprStrings (const char *old_name, const char *new_name);
	virtual void RenameExprStrings__vtl (const char *old_name, const char *new_name);

	virtual double GetMaxCurrent__vtl () const;

	virtual int GetNumBehaviorFlags__vtl() const;
	virtual const char *GetBehaviorFlagName__vtl(int row) const;
	virtual const char *GetBehaviorFlagDesc__vtl(int row) const;
	virtual bool GetBehaviorFlag__vtl(int row) const;
	virtual void SetBehaviorFlag__vtl(int row, bool value);

	/* Should not be used */
	EVP_BasePinType ();
	EVP_BasePinType &operator = (const EVP_BasePinType &other);

	friend class EVO_PinType;
};

/*
 * EVP_DigitalPinType is the specific pin type for "normal" digital pins
 */
class EVP_DigitalPinType : public EVP_BasePinType
{
    public:

	EVP_DigitalPinType (EVO_PinType &parent);
	EVP_DigitalPinType (const EVP_DigitalPinType &other, EVO_PinType &parent);
	virtual ~EVP_DigitalPinType () {}

    		/*
		 * Access to the valid rows (Vil, Vih, etc.) for this type
		 * The static methods can be accessed through the EVO_PinType class.
		 */
	static int GetNumRows ();
	static const char *GetRowName (int row);
		/* Given the row number from evp_AllPinTypeData, get the row number for this type */
	static int GetRowIndex (int all_row);
	static const evp_TSPinTypeData *GetPinTypeDataS ();

    		/*
		 * Access to the valid columns (Min and Max) for this type
		 * This should be accessed through the EVO_PinType class methods.
		 */
	static int GetNumColumns ();
	static const char *GetColumnName (int column);

    private:

	ev_RTLS_pin_direction Direction;
	ev_RTLS_pin_mode Mode;
	bool Mux;
	unsigned int BehaviorFlags;

	virtual bool ValidMux__vtl () const;
	virtual void SetMux__vtl (bool mux);
	virtual bool GetMux__vtl () const;

	virtual const evp_TSPinTypeData *GetPinTypeData__vtl () const;

	virtual int GetNumRowsI__vtl () const;
	virtual const char *GetRowNameI__vtl (int row) const;

	virtual int GetNumColumnsI__vtl () const;
	virtual const char *GetColumnNameI__vtl (int column) const;

	virtual int GetNumBehaviorFlags__vtl() const;
	virtual const char *GetBehaviorFlagName__vtl(int row) const;
	virtual const char *GetBehaviorFlagDesc__vtl(int row) const;
	virtual bool GetBehaviorFlag__vtl(int row) const;
	virtual void SetBehaviorFlag__vtl(int row, bool value);

	/* Should not use these */
	EVP_DigitalPinType ();
	EVP_DigitalPinType &operator = (const EVP_DigitalPinType &other);

};

/*
 * EVP_DSPPinType is the specific pin type for "analog" pins
 */
class EVP_DSPPinType : public EVP_BasePinType
{
    public:

	EVP_DSPPinType (EVO_PinType &parent);
	EVP_DSPPinType (const EVP_DSPPinType &other, EVO_PinType &parent);
	virtual ~EVP_DSPPinType () {}

    		/*
		 * Access to the valid rows (Vil, Vih, etc.) for this type
		 * The static methods can be accessed through the EVO_PinType class.
		 */
	static int GetNumRows ();
	static const char *GetRowName (int row);
		/* Given the row number from evp_AllPinTypeData, get the row number for this type */
	static int GetRowIndex (int all_row);
	static const evp_TSPinTypeData *GetPinTypeDataS ();

    		/*
		 * Access to the valid columns (Min and Max) for this type
		 * This should be accessed through the EVO_PinType class methods.
		 */
	static int GetNumColumns ();
	static const char *GetColumnName (int column);

    private:

	ev_RTLS_pin_direction Direction;

	virtual bool ValidDirection__vtl () const;
	virtual void SetDirection__vtl (ev_RTLS_pin_direction direction);
	virtual ev_RTLS_pin_direction GetDirection__vtl () const;

	virtual const evp_TSPinTypeData *GetPinTypeData__vtl () const;

	virtual int GetNumRowsI__vtl () const;
	virtual const char *GetRowNameI__vtl (int row) const;

	virtual int GetNumColumnsI__vtl () const;
	virtual const char *GetColumnNameI__vtl (int column) const;

	/* Should not use these */
	EVP_DSPPinType ();
	EVP_DSPPinType &operator = (const EVP_DSPPinType &other);

};

#define EVP_SERDES_SYNC_WORD_NAME "SyncWord"

/*
 * EVP_SerDesPinType is the specific pin type for "normal" digital pins
 */
class EVP_SerDesPinType : public EVP_BasePinType
{
    public:

	EVP_SerDesPinType (EVO_PinType &parent);
	EVP_SerDesPinType (const EVP_SerDesPinType &other, EVO_PinType &parent);
	virtual ~EVP_SerDesPinType ();

		/* Get the UTL SyncWord expression for adding to the MCL */
	Expr *GetUTLSyncWordExpr ();

    		/*
		 * Access to the valid rows (Vil, Vih, etc.) for this type
		 * The static methods can be accessed through the EVO_PinType class.
		 */
	static int GetNumRows ();
	static const char *GetRowName (int row);
		/* Given the row number from evp_AllPinTypeData, get the row number for this type */
	static int GetRowIndex (int all_row);
	static const evp_TSPinTypeData *GetPinTypeDataS ();

    		/*
		 * Access to the valid columns (Min and Max) for this type
		 * This should be accessed through the EVO_PinType class methods.
		 */
	static int GetNumColumns ();
	static const char *GetColumnName (int column);

    private:
	ev_RTLS_pin_direction Direction;
	bool Mux;
        EVP_Coupling Coupling;
        ExprPtr SyncWord;
        ExprPtr UTLSyncWord;           // Used by Unison driver to create Serdes SyncWord reference expression

	virtual bool ValidDirection__vtl () const;
	virtual void SetDirection__vtl (ev_RTLS_pin_direction direction);
	virtual ev_RTLS_pin_direction GetDirection__vtl () const;

	virtual bool ValidCoupling__vtl () const;
	virtual void SetCoupling__vtl (EVP_Coupling coupling);
	virtual EVP_Coupling GetCoupling__vtl () const;

	virtual bool ValidSyncWord__vtl () const;
	virtual void SetSyncWord__vtl (const char* sword);
	virtual const Expr* GetSyncWord__vtl () const;
	virtual const char* GetSyncWordString__vtl () const;

	virtual const evp_TSPinTypeData *GetPinTypeData__vtl () const;

	virtual void ProcessCellList__vtl ();
	virtual int GetNumCE_vtl () const;
	virtual const evp_CEMapData *GetCEData__vtl () const;
	virtual const char *GetCellExprString__vtl (const evp_CEMapData &data) const;

	virtual int GetNumRowsI__vtl () const;
	virtual const char *GetRowNameI__vtl (int row) const;

	virtual int GetNumColumnsI__vtl () const;
	virtual const char *GetColumnNameI__vtl (int column) const;

        bool CheckSyncWord (const char* sword);

	virtual void DebugDump__vtl (FILE *file, unsigned int indent, const char *selector) const;

	/* Should not use these */
	EVP_SerDesPinType ();
	EVP_SerDesPinType &operator = (const EVP_DigitalPinType &other);
};

/*
 * EVP_RFPinType is the specific pin type for "RF" pins
 */
class EVP_RFPinType : public EVP_BasePinType
{
    public:
	EVP_RFPinType(EVO_PinType &parent);
	EVP_RFPinType(const EVP_RFPinType &other, EVO_PinType &parent);
	virtual ~EVP_RFPinType() {}

	static int                      GetNumRows();
	static const char              *GetRowName(int row);
	static int                      GetRowIndex(int all_row);
	static const evp_TSPinTypeData *GetPinTypeDataS();

	static int                      GetNumColumns();
	static const char              *GetColumnName(int column);

    private:
	ev_RTLS_pin_direction Direction;

	virtual bool               ValidDirection__vtl() const;
	virtual void                  SetDirection__vtl(ev_RTLS_pin_direction direction);
	virtual ev_RTLS_pin_direction GetDirection__vtl() const;

	virtual const evp_TSPinTypeData *GetPinTypeData__vtl() const;

	virtual int         GetNumRowsI__vtl() const;
	virtual const char *GetRowNameI__vtl(int row) const;

	virtual int         GetNumColumnsI__vtl() const;
	virtual const char *GetColumnNameI__vtl(int column) const;

	// Should not use these
	EVP_RFPinType();
	EVP_RFPinType &operator=(const EVP_RFPinType &other);
};

enum EVP_HPWR_SupplyType {
    EVP_HPT_ECPS
};

enum EVP_PWR_SupplyType {
    EVP_PT_HCOVI
};

/*
 * EVP_PwrSetupFields is used to index into the EVP_PowerPTSetup::IsDefaultHPS array
 * which keeps track of the default status of each Expr.
 */
enum EVP_PwrSetupFields {
    EVP_PWR_SEL_NAME,
    EVP_PWR_T1,
    EVP_PWR_T2,
    EVP_PWR_GAIN,
    EVP_PWR_SETUP_MAX
};

enum EVP_PwrPTFields {
    EVP_PWR_CAP,
    EVP_PWR_NUM_CAP,
    EVP_PWR_CAP_ESR,
    EVP_PWR_STYPE,
    EVP_PWR_SELECT,
    EVP_PWR_FIELD_MAX
};

enum EVP_UTLPwrFields {
    EVP_UTL_PWR_ABS_LOAD_COMP,
    EVP_UTL_PWR_ABS_ICC_MAX,
    EVP_UTL_PWR_VCC_MIN,
    EVP_UTL_PWR_VCC_MAX,
    EVP_UTL_PWR_TIME_CONST,
    EVP_UTL_PWR_GAIN,
    EVP_UTL_PWR_FIELD_MAX
};

#define EVP_HPWR_SELECT_STRING "Select"
#define EVP_HPWR_SELECT_TYPE EXPR_INTEGER
#define EVP_HPWR_SAFE_STRING "Safe"
#define EVP_HPWR_SAFE_INDEX 0


/*
 * EVP_PowerPTSetup will compose one setup row of T1, T2, and Gain
 */
class EVP_PowerPTSetup : public BaseSharedObject
{
    public:

	EVP_PowerPTSetup (const char *name, int index, const EVP_BasePinType &parent);
	EVP_PowerPTSetup (const EVP_PowerPTSetup &other, const EVP_BasePinType &parent);
	EVP_PowerPTSetup (const EVP_PowerPTSetup &other, const char *new_name, const EVP_BasePinType &parent);
	~EVP_PowerPTSetup ();

	const char *GetName () const;

	bool SetIndex (int index);
	int GetIndex () const;

	bool SetField (EVP_PwrSetupFields field, const char *str);
	const Expr *GetField (EVP_PwrSetupFields field) const;

	void SetIsDefault (EVP_PwrSetupFields index, bool def);

	bool Validate () const;

	void SetDefaults(const EVP_PowerPTSetup &safe);

	void Print (FILE *file, int indent) const;
	void RenameExprStrings (const char *old_name, const char *new_name);

    private:

	EVP_BasePinTypePtr Parent;
	sm_chrptr Name;
	ExprPtr Index;
	ExprPtr Fields[EVP_PWR_SETUP_MAX];
	int IsDefault;


	void CheckAssignments(EVP_PwrSetupFields field);

	/* Should not use these */
	EVP_PowerPTSetup ();
	EVP_PowerPTSetup (const EVP_PowerPTSetup &other);
	EVP_PowerPTSetup &operator = (const EVP_PowerPTSetup &other);

};


class EVP_BasePowerPinType : public EVP_BasePinType
{
    public:
	EVP_BasePowerPinType (EVO_PinType &parent, ev_RTLS_pin_type type);
	EVP_BasePowerPinType (const EVP_BasePowerPinType &other, EVO_PinType &parent);
	virtual ~EVP_BasePowerPinType ();

		/*
		 * All access methods take a string to set the field and return
		 * TRUE if successful in setting the value or FALSE if not able
		 * to set (this is most useful for fields in the setups, which
		 * would return FALSE, for example, if the index is out of range).
		 * To clear a field give it NULL for the string.
		 */

	bool SetPwrField(EVP_PwrPTFields field, const char *str);
	const Expr *GetPwrField(EVP_PwrPTFields field) const;
	Expr *GetPwrField(EVP_PwrPTFields field);

		/*
		 * The setup selection cannot be deleted.  If NULL is
		 * passed into SetSetupSelection the selection will be
		 * set to 0 or "Safe".
		 */
	bool SetSetupSelection (int index);
	int GetSetupSelectionValue () const;

		/*
		 * There will always be at least one setup, which is the read only
		 * "Safe" setup at index 0.  AddSetup will not be allowed at index 0,
		 * nor will DelSetup be allowed at index 0.  These will return FALSE.
		 * If DelSetup is called on the index that is the current SetupSelection
		 * the setup selection will be set back to 0 or "Safe".
		 * Also, AddSetup will check that the name given doesn't already exist.
		 */
	int GetNumSetup () const;
	bool AddSetup (const char *name, int index);
	bool RenameSetup (const char *name, int index);
	bool DelSetup (int index);

		/*
		 * SaveSetup is used by the AIO to determine if a row should be saved.
		 * The Safe for must not be saved.  It's value is a formula that could
		 * change someday.  All other rows must be saved as long as they have
		 * a name.  The name could be referenced even if no values are filled in.
		 */
	bool SaveSetup (int index) const;

		/*
		 * The following methods are to access the values of the EVP_PowerPTSetup
		 * members in the SetupArray.  The Set* functions take an index into the array
		 * and a string.  There are two Get* functions per value, one takes an index
		 * into the array while the other (no args) gets the value for the currently
		 * selected setup.
		 */
	const char *GetSetupName (int index) const;

		/* Gives you <pin_type>.<setup_name> that resolves to the setup index. Use
		   for finder on the SetupSelection cell. */
	const char *GetSetupSelectorName (int index) const;

	bool SetSetupField (EVP_PwrSetupFields field, int index, const char *str);
	const Expr *GetSetupField(EVP_PwrSetupFields field, int index) const;

	void SetDefaultFlag(EVP_UTLPwrFields field, bool def);
	bool GetDefaultFlag(EVP_UTLPwrFields field) const;

	bool InitializeSafe ();
	void SetDefaultFlag(EVP_PwrPTFields field, bool def);
	bool GetDefaultFlag(EVP_PwrPTFields field) const;
	void CheckSetup(int index, EVP_PwrSetupFields field);
		/*
		 * Methods to access the list of valid hardware values to display
		 * to the user in the tool.
		 */
		/* Methods for EVP_PwrPTFields fields, one each per object */
	bool ValidField(EVP_PwrPTFields field) const;
        int GetNumFieldValues (EVP_PwrPTFields field) const;
	const char *GetFieldValue (EVP_PwrPTFields field, int which) const;

	bool ValidField(EVP_PwrSetupFields field) const;
        int GetNumFieldValues (EVP_PwrSetupFields field) const;
	const char *GetFieldValue (EVP_PwrSetupFields field, int which) const;

	Expr *GetUTLPowerExpr(EVP_UTLPwrFields field);
	const Expr *GetUTLPowerExpr(EVP_UTLPwrFields field) const;

	bool DefaultPwrField(EVP_PwrPTFields field, const char *str);

	void Save( FILE* the_file, int the_indent ) const;
    private:
	ExprPtr PwrFields[EVP_PWR_FIELD_MAX];
	EVP_PowerPTSetupArray SetupArray;
	int DefFlags;
	ExprPtr UTLPwrFields[EVP_UTL_PWR_FIELD_MAX];

	bool AddSetupSafe ();
	const char *GenerateSetupName();

	void UpdateUTLFields();
	bool BuildRefString(char *buff, EVO_PinType *pt, int row, int col);
	bool BuildAbsString(char *buff, EVO_PinType *pt, int row);

	virtual bool Validate__vtl () const;

	virtual bool InitializeSafe__vtl ();
        virtual int GetNumFieldValues__vtl (EVP_PwrPTFields field) const;
	virtual const char *GetFieldValue__vtl (EVP_PwrPTFields field, int which) const;
        virtual int GetNumFieldValues__vtl (EVP_PwrSetupFields field) const;
	virtual const char *GetFieldValue__vtl (EVP_PwrSetupFields field, int which) const;
	virtual void DebugDump__vtl (FILE *file, unsigned int indent, const char *selector) const;
	virtual void RenameExprStrings__vtl (const char *old_name, const char *new_name);
	virtual bool NeedToValidate__vtl() const;
	virtual void CheckSetup__vtl(int index, EVP_PwrSetupFields field);
	virtual void AddCellList__vtl ();


	/* Should not use these */
	EVP_BasePowerPinType ();
	EVP_BasePowerPinType &operator = (const EVP_BasePowerPinType &other);
};

/*
 * EVP_ResourcePinType is the specific pin type for "resource" pins
 */
class EVP_ResourcePinType : public EVP_BasePinType
{
    public:

	EVP_ResourcePinType (EVO_PinType &parent);
	EVP_ResourcePinType (const EVP_ResourcePinType &other, EVO_PinType &parent);
	virtual ~EVP_ResourcePinType () {}

    		/*
		 * Access to the valid rows (Vil, Vih, etc.) for this type
		 * The static methods can be accessed through the EVO_PinType class.
		 */
	static int GetNumRows ();
	static const char *GetRowName (int row);
		/* Given the row number from evp_AllPinTypeData, get the row number for this type */
	static int GetRowIndex (int all_row);
	static const evp_TSPinTypeData *GetPinTypeDataS ();

    		/*
		 * Access to the valid columns (Min and Max) for this type
		 * This should be accessed through the EVO_PinType class methods.
		 */
	static int GetNumColumns ();
	static const char *GetColumnName (int column);

    private:

	virtual const evp_TSPinTypeData *GetPinTypeData__vtl () const;

	virtual int GetNumRowsI__vtl () const;
	virtual const char *GetRowNameI__vtl (int row) const;

	virtual int GetNumColumnsI__vtl () const;
	virtual const char *GetColumnNameI__vtl (int column) const;

	/* Should not use these */
	EVP_ResourcePinType ();
	EVP_ResourcePinType &operator = (const EVP_ResourcePinType &other);

};

/*
 * EVP_VIPinType is the specific pin type for "resource" pins
 */
class EVP_VIPinType : public EVP_BasePowerPinType
{
    public:
	enum BFlags {
	    AllowGanging = 0,
	    ReloadAtStart = 1,
	    ReloadAtNode = 2,
	    NumFlags
	};

	EVP_VIPinType (EVO_PinType &parent);
	EVP_VIPinType (const EVP_VIPinType &other, EVO_PinType &parent);
	virtual ~EVP_VIPinType () {}

	bool GetBehaviorFlag(BFlags which) const;
    		/*
		 * Access to the valid rows (Vil, Vih, etc.) for this type
		 * The static methods can be accessed through the EVO_PinType class.
		 */
	static int GetNumRows ();
	static const char *GetRowName (int row);
		/* Given the row number from evp_AllPinTypeData, get the row number for this type */
	static int GetRowIndex (int all_row);
	static const evp_TSPinTypeData *GetPinTypeDataS ();

    		/*
		 * Access to the valid columns (Min and Max) for this type
		 * This should be accessed through the EVO_PinType class methods.
		 */
	static int GetNumColumns ();
	static const char *GetColumnName (int column);

	static void InitializeEnum ();
  	static double GetSafeT2(double cap, double gain, double icc);
  	static double GetSafeGain(double cap, int type, double icc);

    private:
	unsigned int BehaviorFlags;

	virtual void ProcessCellList__vtl ();

	virtual const evp_TSPinTypeData *GetPinTypeData__vtl () const;

	virtual int GetNumCE_vtl () const;
	virtual const evp_CEMapData *GetCEData__vtl () const;
	virtual const char *GetCellExprString__vtl (const evp_CEMapData &data) const;

	virtual int GetNumRowsI__vtl () const;
	virtual const char *GetRowNameI__vtl (int row) const;

	virtual int GetNumColumnsI__vtl () const;
	virtual const char *GetColumnNameI__vtl (int column) const;

	virtual double GetMaxCurrent__vtl () const;

	virtual bool InitializeSafe__vtl ();
        virtual int GetNumFieldValues__vtl (EVP_PwrPTFields field) const;
	virtual const char *GetFieldValue__vtl (EVP_PwrPTFields field, int which) const;
        virtual int GetNumFieldValues__vtl (EVP_PwrSetupFields field) const;
	virtual const char *GetFieldValue__vtl (EVP_PwrSetupFields field, int which) const;
	virtual bool NeedToValidate__vtl() const;
	virtual void CheckSetup__vtl(int index, EVP_PwrSetupFields field);

	virtual int GetNumBehaviorFlags__vtl() const;
	virtual const char *GetBehaviorFlagName__vtl(int row) const;
	virtual const char *GetBehaviorFlagDesc__vtl(int row) const;
	virtual bool GetBehaviorFlag__vtl(int row) const;
	virtual void SetBehaviorFlag__vtl(int row, bool value);


	/* Should not use these */
	EVP_VIPinType ();
	EVP_VIPinType &operator = (const EVP_VIPinType &other);

};

/*
 * EVP_HWCSPinType is the specific pin type for "resource" pins
 */
class EVP_HWCSPinType : public EVP_BasePinType
{
    public:

	EVP_HWCSPinType (EVO_PinType &parent);
	EVP_HWCSPinType (const EVP_HWCSPinType &other, EVO_PinType &parent);
	virtual ~EVP_HWCSPinType () {}

		/* Only to be used by evD_config_init to jam the hardware values */
	Expr *GetMin (int row);
	Expr *GetMax (int row);

    		/*
		 * Access to the valid rows (Vil, Vih, etc.) for this type
		 * The static methods can be accessed through the EVO_PinType class.
		 */
	static int GetNumRows ();
	static const char *GetRowName (int row);
		/* Given the row number from evp_AllPinTypeData, get the row number for this type */
	static int GetRowIndex (int all_row);
	static const evp_TSPinTypeData *GetPinTypeDataS ();

    		/*
		 * Access to the valid columns (Min and Max) for this type
		 * This should be accessed through the EVO_PinType class methods.
		 */
	static int GetNumColumns ();
	static const char *GetColumnName (int column);

    private:

	virtual bool SetValue__vtl (int row, int column, const char *value);

	virtual Expr *AllocExpr__vtl (int row, int column);

	virtual bool InitializeExpr__vtl (int row, int column, int factor, bool force);

	virtual const evp_TSPinTypeData *GetPinTypeData__vtl () const;

	virtual int GetNumRowsI__vtl () const;
	virtual const char *GetRowNameI__vtl (int row) const;

	virtual int GetNumColumnsI__vtl () const;
	virtual const char *GetColumnNameI__vtl (int column) const;

	/* Should not use these */
	EVP_HWCSPinType ();
	EVP_HWCSPinType &operator = (const EVP_HWCSPinType &other);

};

/*
 * EVP_TMUPinType is the specific pin type for "TMU" pins
 */
class EVP_TMUPinType : public EVP_BasePinType
{
    public:
	EVP_TMUPinType(EVO_PinType &parent);
	EVP_TMUPinType(const EVP_TMUPinType &other, EVO_PinType &parent);
	virtual ~EVP_TMUPinType() {}

	static int                      GetNumRows();
	static const char              *GetRowName(int row);
	static int                      GetRowIndex(int all_row);
	static const evp_TSPinTypeData *GetPinTypeDataS();

	static int                      GetNumColumns();
	static const char              *GetColumnName(int column);

    private:
	virtual const evp_TSPinTypeData *GetPinTypeData__vtl() const;

	virtual int         GetNumRowsI__vtl() const;
	virtual const char *GetRowNameI__vtl(int row) const;

	virtual int         GetNumColumnsI__vtl() const;
	virtual const char *GetColumnNameI__vtl(int column) const;

	/* Should not use these */
	EVP_TMUPinType();
	EVP_TMUPinType &operator=(const EVP_TMUPinType &other);
};

/*
 * EVO_PinType is the new pin type object.  This is what enVision will
 * deal with.  It must allow the user to change the type without losing
 * their data.  For example, if the user enters data for a normal pin
 * then changes the type to analog all the similar constraints must transfer.
 * If they change to a power pin type, there are no similarities in the
 * constraints, but the users normal data must not be lost.  This class
 * will store pointers to each possible type.  The type specific objects
 * will be created as the user switches between types.  Only one type
 * can be active for a pin type object at one time so the Type member
 * will select the active type.  During save and load only the type
 * pointed to by the Type member will be saved and thus will be
 * the only one loaded.
 *
 * The user constraint values will be stored in this class, however
 * the constraint expressions themselves will be stored in the type
 * specific classes.
 */
class EVO_PinType : public BaseSymbol
{
    public:

	EVO_PinType ( const char *name);
	EVO_PinType ();
	EVO_PinType (double); /* Creates the ev_hwcs object */
	EVO_PinType (const EVO_PinType &);
	~EVO_PinType ();

		/*
		 * Allows access to the Type value.  This is valid for all types.
		 * The Type value is what selects the current type context of the
		 * EVO_PinType object. For example, when the object is saved
		 * this pin type pointed to by Type will be the only one saved.
		 */
	bool SetType (ev_RTLS_pin_type type);
	ev_RTLS_pin_type GetType () const;

		/* Allows access to common fields within the specific types.  The fields
		 * are: Direction, Mode, and Mux
		 * All fields are not appropriate for all types. Use the Valid functions
		 * to determine if the field is appropriate and the Get and Set functions
		 * to retrieve the value or set the value.  If the Get/Set functions are
		 * called on an invalid field the values will thrown away for Set and a
		 * default (TR_NO_INT equiv - see stage_dependencies.h) will be returned
		 * for Get.
		 */
	bool ValidDirection () const;
	void SetDirection (ev_RTLS_pin_direction direction);
	ev_RTLS_pin_direction GetDirection () const;
		/* Access to the list of valid directions */
	static int GetNumDirections ();
	static const char *GetDirectionName (int index);
	static const char *GetDirectionName (ev_RTLS_pin_direction direction);
	static ev_RTLS_pin_direction GetDirectionValue (int index);
	static int GetDirectionIndex (const char *direction);
	static int GetDirectionIndex (ev_RTLS_pin_direction direction);
	static int GetPinTypeDirEx (const char *direction); /* Used to convert legacy directions to new ones during load */

		/* Access to the list of valid modes */
	static int GetNumModes ();
	static const char *GetModeName (int index);
	static const char *GetModeName (ev_RTLS_pin_mode mode);
	static ev_RTLS_pin_mode GetModeValue (int index);
	static ev_RTLS_pin_mode GetModeValue (const char *mode);
	static int GetModeIndex (const char *mode);
	static int GetModeIndex (ev_RTLS_pin_mode mode);

	bool ValidMux () const;
	void SetMux (bool mux);
	bool GetMux () const;
	void SetManagedPower (bool managed);
	bool GetManagedPower () const;

	bool ValidCoupling () const;
	void SetCoupling (EVP_Coupling coupling);
	EVP_Coupling GetCoupling () const;
		/* Access to the list of valid couplings */
	static int GetNumCouplings ();
	static const char *GetCouplingName (int index);
	static const char *GetCouplingName (EVP_Coupling coupling);
	static EVP_Coupling GetCouplingValue (int index);
	static int GetCouplingIndex (const char *coupling);
	static int GetCouplingIndex (EVP_Coupling coupling);

	bool ValidSyncWord () const;
	void SetSyncWord (const char* sword);
	const Expr* GetSyncWord () const;
	const char* GetSyncWordString () const;

	int GetNumBehaviorFlags() const;			// returns the number of bits
	const char *GetBehaviorFlagName(int row) const;		// returns name of behavior flag (ASCII name)
	const char *GetBehaviorFlagDesc(int row) const;		// returns description of behavior flag (GUI name)
	bool GetBehaviorFlag(int row) const;			// returns the value of a specific flag
	void SetBehaviorFlag(int row, bool value);		// sets the value of a specific flag

		/*
		 * Used to set the Expression value.  Will return TRUE if successful
		 * or FALSE if unsuccessful.  A reason for a FALSE return value would
		 * be a row or column that is out of range for the currently set Type.
		 * Use value = NULL to clear a field.
		 */
	bool SetValue (int row, int column, const char *value);

		/* Returns a const pointer to the expression object with the users value.  If the
		 * expression doesn't exist it will NOT create one and return NULL.  If the value
		 * is the system default value (ev_hwcs) it will also return NULL.  The exception
		 * is if this is the ev_hwcs object, then it will return the system default value.
		 */
	const Expr *GetUserExpr (int row, int column) const;

		/* Returns an expression representing the absolute maximum of the Min and Max user 
		 * expressions. If neither the user min or max is defined this will return a NULL. */
	const Expr *GetUserAbsMaxExpr (int AllRow) const;

		/* Updates a custom hardware constraint expression that represents this PinType.
		 * If the expression has not been created yet, this will create the expression. */
	void UpdateHardwareConstraintExpr(int hw_type, int AllRow, double min, double max);

	EVP_BasePowerPinType	*GetBasePowerPinType ();
	EVP_HWCSPinType		*GetHWCSPinType (bool use_type = TRUE);

	int GetPGID() const;
	EVO_PinGroupExpr *GetPinGroupExpr();

	const EVO_PTConstraint *GetConstraint () const;
	void UpdatePins (int *pins, int num_pins);
	double GetMaxCurrent () const;

	bool Validate () const;

	unsigned int GetPinTypeID() const;
	bool GetIsDefault (int row, int column) const;

    		/*
		 * Access to all the valid types.  This will be used to build
		 * the list of possible types from which the user can choose.
		 */
	static int GetNumPinTypes ();
	static const char *GetPinTypeName (ev_RTLS_pin_type type);
	static const char *GetPinTypeNameAIO (ev_RTLS_pin_type type);
	static ev_RTLS_pin_type GetPinTypeType (int index);
	static int GetPinTypeIndex (const char *pintype);
	static int GetPinTypeIndexAIO (const char *pintype, int &flags);
	static int GetPinTypeIndexAIOEx (const char *pintype, int &flags); /* Used to convert legacy types to new ones during load */

    		/*
		 * Access to the valid rows (Vil, Vih, IccMax, etc.) for the given type
		 */
	static int GetNumRows (ev_RTLS_pin_type type);
	static const char *GetRowName (ev_RTLS_pin_type type, int row);
		/* Given the row number from evp_AllPinTypeData, get the row number for the specified type */
	static int GetRowIndex (ev_RTLS_pin_type type, int all_row);
		/* Same as above, but uses the Type member variable. */
	int GetNumRows () const;
	const char *GetRowName (int row) const;
		/* Access to all constraints, non-type specific */
	static int GetAllNumRows ();
	static const char *GetAllRowName (int row);
	static int GetAllRowIndex (const char *row);
	static int GetAllRowIndexAIO (const char *row);

    		/*
		 * Access the evp_TSPinTypeData objects per type or all
		 */
	static const evp_TSPinTypeData *GetPinTypeData (ev_RTLS_pin_type type);
	static const evp_TSPinTypeData *GetAllPinTypeData ();

    		/*
		 * Access to the valid columns (Min and Max) for the given type
		 */
	static int GetNumColumns (ev_RTLS_pin_type type);
	static const char *GetColumnName (ev_RTLS_pin_type type, int column);
		/* Same as above, but uses the Type member variable. */
	int GetNumColumns () const;
	const char *GetColumnName (int column) const;
		/* Access to all constraints, non-type specific */
	static int GetAllNumColumns ();
	static const char *GetAllColumnName (int column);
	static int GetAllColumnIndex (const char *column);

	static void InitializeEnum ();

	void DebugDump_dbg() const;

//	void ArtTest();
        void SerdesTest();  //ART Support.

    private:

	EVO_PinType &operator = (const EVO_PinType &); /* not supported */

	ev_RTLS_pin_type Type;

	EVO_PinGroupExprPtr PinGroup;

	EVP_BasePinTypeArray BasePinTypeArray;

	EVO_PTConstraintPtr Constraint;

	ExprArray CellExpr;

	IntArray CellReg;

	IntArray CellFlag;

	Expr2dArray Data;

	Int2dArray IsDefault;

	/*
	 * Used when an EVO_PinType is created without a name (default or copy constructor)
	 * CachedName caches the anonymous name given by BaseSymbol, so when the Rename
	 * happens we can fix all the expression strings in RenameActions__vtl.
	 */
	sm_chrptr CachedName;

	unsigned int PinTypeID;			/* unique ID per PinType object */

	ExprArray MaxAbsExprs;
	Expr2dArray CustomHWConstraints;

	EVP_BasePinType *CreateType (ev_RTLS_pin_type type);
	EVP_BasePinType *CreateType (ev_RTLS_pin_type type, EVP_BasePinType &other);

	void AllocExpr (int row, int column, bool jam = FALSE, bool initialize = FALSE);
	void InitializeExpr (int row, int column);
	Expr *CreateDataExpr (int row, const SharedString *row_string, int column, const SharedString *column_string);
	Expr *GetDataExpr (int row, int column);
	const Expr *GetDataExprConst (int row, int column) const;
	bool IsUserExpr (int row, int column) const;

	void SetIsDefault (int row, int column, bool def);

	void UpdateMaxAbsExpr(int AllRow);

	EVO_PTConstraint *GetConstraintNC ();
	void DeleteConstraint (int row, int column);
	void AddConstraint (int row, int column);
	void UpdateConstraint ();

	bool GetDefaultString (int row, int column, char *buff, int factor = 1);

	EVP_DigitalPinType	*GetDigitalPinType (bool use_type = TRUE);
	EVP_DSPPinType	*GetAnalogPinType (bool use_type = TRUE);
	EVP_ResourcePinType	*GetResourcePinType (bool use_type = TRUE);
	EVP_VIPinType		*GetVIPinType (bool use_type = TRUE);
	EVP_SerDesPinType	*GetSerDesPinType (bool use_type = TRUE);
	EVP_RFPinType   	*GetRFPinType (bool use_type = TRUE);
	EVP_TMUPinType   	*GetTMUPinType (bool use_type = TRUE);
	void RemoveCellList ();
	void AddCellList ();
	void ProcessCellList ();

	virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;
	virtual void RenameActions__vtl (const char*);

	friend class EVP_BasePinType;
	friend class EVP_DigitalPinType;
	friend class EVP_DSPPinType;
	friend class EVP_ResourcePinType;
	friend class EVP_VIPinType;
	friend class EVP_HWCSPinType;
	friend class EVP_BasePowerPinType;
	friend class EVP_TMUPinType;
	friend class UTLSerdesPinType;
	friend class UTLVIPinType;
};



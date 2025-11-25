// ***************************************************************************** 
// UTL_LevelsSupport.cpp
// Model support library functions and classes
// ***************************************************************************** 

#include <dev/UTL_ModelSupport.h>
#include <utl_PinML.h>
#include <utl_Expression.h>
#include "Levels.hxx"
#include <string>
#include <mutex>

using namespace std;

#define UTLLEVELS_ID_SHIFT         0           // index info is at bit zero
#define UTLLEVELS_ID_MASK          0x0000FFFF  // 16 bits for index information
#define UTLLEVELS_COL_TYPE_SHIFT   16          // Col Type is at bit 16
#define UTLLEVELS_COL_TYPE_MASK    0x0000000F       // 4 bits for levels column type
#define UTLLEVELS_COL_NUM_SHIFT    20          // numOfCol is at bit 20
#define UTLLEVELS_COL_NUM_MASK     0x00000FFF       // 12 bits for number of col. 

static unsigned int CachedID = 0xFFFFFFFF;

static Levels *CachedPtr = NULL;

Expr* evD_CreateConstraintExpr(const char* resource_name, EVP_AllConstraint constraint_index, int column);

static void * GetPtr(unsigned int id)
{
    int index = (id >> UTLLEVELS_ID_SHIFT) & UTLLEVELS_ID_MASK;
    if (index != CachedID) {
        BaseSymbol *sym = EV_CURTP->GetLevels(index);
        if ((sym != NULL) && (sym->CheckType(EV_LEVELS))) {
            CachedPtr = (Levels *)sym;
            CachedID = index;
        }
	else {
            CachedPtr = NULL;
            CachedID = 0xFFFFFFFF;
	}
    }
    return CachedPtr;
}

void
UTLLevels::Init()
{
    m_levelsTypeMap.insert(make_pair(EVResource::LEVELS_COL_DIGITAL_PINS, UTL::DIGITAL_COLUMN));
    m_levelsTypeMap.insert(make_pair(EVResource::LEVELS_COL_POWER_PINS, UTL::VI_COLUMN));
    m_levelsTypeMap.insert(make_pair(EVResource::LEVELS_COL_SEQ_POWER_PINS, UTL::SEQ_POWER_COLUMN));
    m_levelsTypeMap.insert(make_pair(EVResource::LEVELS_COL_DC_TEST_PINS, UTL::DCTEST_COLUMN));
    m_levelsTypeMap.insert(make_pair(EVResource::LEVELS_COL_DC_REF_PINS, UTL::VI_COLUMN));
    m_levelsTypeMap.insert(make_pair(EVResource::LEVELS_COL_SERDES_PINS, UTL::SERDES_COLUMN));
    m_levelsTypeMap.insert(make_pair(EVResource::LEVELS_COL_CALIBRATION_PINS, UTL::DIGITAL_CAL_COLUMN));
     
}

UTLLevels::UTLLevels():UTLBaseWrapper(UTLBaseWrapper::CCELL)
{
    Init();
}

UTLLevels::UTLLevels(unsigned int id):UTLBaseWrapper(UTLBaseWrapper::CCELL,id)
{
    Init();
}

UTLLevels::UTLLevels(const UTLLevels &ot):UTLBaseWrapper(ot)
{
    Init();
}

UTLLevels::~UTLLevels()
{
}

UTLLevels &
UTLLevels::operator = (const UTLLevels &ot)
{
    SetID(ot.GetID());
    return *this;
}

inline Levels * UTL_GetLevelsObj(unsigned int id)
{
    return (Levels *)GetPtr(id);
}

int
UTLLevels::GetNumColumns() const
{
    Levels *levelsObj = static_cast<Levels *>(GetPtr(GetID()));
    return ((levelsObj != NULL) ? (levelsObj->GetNumOfColumns()):0);
}

const char *
UTLLevels::GetName() const
{
    Levels *levelsObj = static_cast<Levels *>(GetPtr(GetID()));
    return ((levelsObj != NULL) ? (levelsObj->GetName()):0);
}

UTL::LEVELS_COL_TYPE
UTLLevels::GetColumnType(int col_index) const
{
    Levels *levelsObj = static_cast<Levels *>(GetPtr(GetID()));
    LevelsColumnType type =  (levelsObj != NULL) ? 
        levelsObj->GetColumnType(col_index):MAX_LEVELS_COL_TYPE;
    std::map<int, int>::const_iterator pos;
    if ( (pos = m_levelsTypeMap.find(type)) != m_levelsTypeMap.end()) {
        return static_cast<UTL::LEVELS_COL_TYPE>(pos->second);
    }
    return (static_cast<UTL::LEVELS_COL_TYPE>(0));
}

UTL::LEVELS_COL_TYPE
UTLLevels::GetLevelsColType(int type) const
{
    std::map<int, int>::const_iterator pos;
    if ( (pos = m_levelsTypeMap.find(type)) != m_levelsTypeMap.end()) {
        return static_cast<UTL::LEVELS_COL_TYPE>(pos->second);
    }
    return (UTL::INVALID_COLUMN);
}

UTLDigitalColumn
UTLLevels::GetDigitalColumn(int col) const
{
    if ( GetColumnType(col) != UTL::DIGITAL_COLUMN ) {
        char buf[256];
        sprintf(buf, "Mismatch levels column and type. Column %d should be digital type.", col);
        // UTL_reportError
//        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
 //                       buf,
 //                       UTL_VOID, UTL_VOID, __FILE__, __LINE__);
    }
    unsigned int id = (((GetID() & UTLLEVELS_ID_MASK )<< UTLLEVELS_ID_SHIFT) |
                 ((evDigitalType & UTLLEVELS_COL_TYPE_MASK) << UTLLEVELS_COL_TYPE_SHIFT)|
                 ((col & UTLLEVELS_COL_NUM_MASK) << UTLLEVELS_COL_NUM_SHIFT));
    return UTLDigitalColumn(id);
}

UTLDigitalCalColumn
UTLLevels::GetDigitalCalColumn(int col) const
{
    if ( GetColumnType(col) != UTL::DIGITAL_CAL_COLUMN ) {
        char buf[256];
        sprintf(buf, "Mismatch levels column and type. Column %d should be digital type.", col);
//       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, UTL_VOID, UTL_VOID, __FILE__, __LINE__);
    }
    unsigned int id = (((GetID() & UTLLEVELS_ID_MASK )<< UTLLEVELS_ID_SHIFT) |
                 ((evCalibrationType & UTLLEVELS_COL_TYPE_MASK) << UTLLEVELS_COL_TYPE_SHIFT)|
                 ((col & UTLLEVELS_COL_NUM_MASK) << UTLLEVELS_COL_NUM_SHIFT));
    return UTLDigitalCalColumn(id);
}

UTLPowerSeqColumn
UTLLevels::GetPowerSeqColumn(int col) const
{
    if ( GetColumnType(col) != UTL::SEQ_POWER_COLUMN ) {
        char buf[256];
        sprintf(buf, "Mismatch levels column and type. Column %d should be seq power type.", col);
        // UTL_reportError
    }
    unsigned int id = (((GetID() & UTLLEVELS_ID_MASK )<< UTLLEVELS_ID_SHIFT) |
                 ((evSeqPowerType & UTLLEVELS_COL_TYPE_MASK) << UTLLEVELS_COL_TYPE_SHIFT)|
                 ((col & UTLLEVELS_COL_NUM_MASK) << UTLLEVELS_COL_NUM_SHIFT));

    return UTLPowerSeqColumn(id);
}

UTLVIColumn
UTLLevels::GetVIColumn(int col) const
{
    if ( GetColumnType(col) != UTL::VI_COLUMN ) {
        char buf[256];
        sprintf(buf, "Mismatch levels column and type. Column %d should be DCRef type.", col);        // UTL_reportError
    }

    unsigned int id = (((GetID() & UTLLEVELS_ID_MASK )<< UTLLEVELS_ID_SHIFT) |
                 ((evDCRefType & UTLLEVELS_COL_TYPE_MASK) << UTLLEVELS_COL_TYPE_SHIFT)|
                 ((col & UTLLEVELS_COL_NUM_MASK) << UTLLEVELS_COL_NUM_SHIFT));

    return UTLVIColumn(id);
}

UTLDCTestColumn
UTLLevels::GetDCTestColumn(int col) const
{
    if ( GetColumnType(col) != UTL::DCTEST_COLUMN ) {
        char buf[256];
        sprintf(buf, "Mismatch levels column and type. Column %d should be DCTest type.", col);        // UTL_reportError
    }
    unsigned int id = (((GetID() & UTLLEVELS_ID_MASK )<< UTLLEVELS_ID_SHIFT) |
                 ((evDCTestType & UTLLEVELS_COL_TYPE_MASK) << UTLLEVELS_COL_TYPE_SHIFT)|
                 ((col & UTLLEVELS_COL_NUM_MASK) << UTLLEVELS_COL_NUM_SHIFT));

    return UTLDCTestColumn(id);
}

UTLSerdesColumn
UTLLevels::GetSerdesColumn(int col) const
{
    if ( GetColumnType(col) != UTL::SERDES_COLUMN ) {
        //char buf[256];
        //sprintf(buf, "Mismatch levels column and type. Column %d should be Serdes type.", col);
    }
    unsigned int id = (((GetID() & UTLLEVELS_ID_MASK )<< UTLLEVELS_ID_SHIFT) |
                 ((evSerDesType & UTLLEVELS_COL_TYPE_MASK) << UTLLEVELS_COL_TYPE_SHIFT)|
                 ((col & UTLLEVELS_COL_NUM_MASK) << UTLLEVELS_COL_NUM_SHIFT));
    return UTLSerdesColumn(id);
}

UTLColumn::UTLColumn():UTLBaseWrapper(UTLBaseWrapper::CCELL)
{
}

UTLColumn::UTLColumn(unsigned int id):UTLBaseWrapper(UTLBaseWrapper::CCELL,id)
{ }

UTLColumn::UTLColumn(const UTLColumn &ot):UTLBaseWrapper(ot)
{
}

UTLColumn::~UTLColumn()
{
} 
void 
UTLColumn::AddHardwareCell(int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const
UTL::Expression &value, int modifier)
{
    LevelsColumn *levelsColObj = (LevelsColumn *)GetColumnObj(GetID());
    if (!levelsColObj ) {
        return;
    }
    EV_Mcl &mcl = levelsColObj->GetMcl();
    const utl_ObjHdr *hdpin = reinterpret_cast<const utl_ObjHdr*>(&pins);
    const EVO_PinGroupExpr *pinsExpr = static_cast<const EVO_PinGroupExpr *>(utl_Expression::GetExprPtr(*hdpin));

    const utl_ObjHdr *hdVal = reinterpret_cast<const utl_ObjHdr*>(&value);
    const Expr *valueExpr = utl_Expression::GetExprPtr(*hdVal);
    mcl.AddHwCell(valueExpr, pinsExpr, param, modifier, 0.0, hwtype, property_id, driver_id);
}

void *
UTLColumn::GetColumnObj(unsigned int id)
{
    static unsigned int lastId = 0xffffffff;
    static LevelsColumn *lastPtr = 0;
    if ( lastId == id ) {
        return lastPtr;
    }

    Levels *levelsObj = static_cast<Levels *>(GetPtr(id));
    
    if (levelsObj) {
        lastPtr = levelsObj->GetColumn((id >> UTLLEVELS_COL_NUM_SHIFT ) & UTLLEVELS_COL_NUM_MASK);
        lastId = id;
    }
    return lastPtr;
}

UTLLevels
UTLColumn::GetParent() const
{
    return UTLLevels((GetID() >>UTLLEVELS_ID_SHIFT) & UTLLEVELS_ID_MASK);
}

const UTL::StringS
UTLColumn::GetTitle() const
{
    LevelsColumn *levelsColObj = (LevelsColumn *)GetColumnObj(GetID());
    if (levelsColObj ) {
        return UTL::StringS(levelsColObj->GetTitle());
    }
    return UTL::StringS("");
}

const UTL::Expression
UTLColumn::GetPins() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVO_PinGroupExpr *pinExpr = levelsColObj->GetPinGroupExprPtr();
    if (pinExpr) {
        return ObtainUTLExpression(pinExpr);
    }
    return UTL::Expression();
}


UTLDigitalColumn::UTLDigitalColumn()
{
}

UTLDigitalColumn::UTLDigitalColumn(unsigned int id):UTLColumn(id)
{
}

UTLDigitalColumn::UTLDigitalColumn(const UTLDigitalColumn &ot):UTLColumn(ot)
{
}

UTLDigitalColumn::~UTLDigitalColumn()
{
}

UTLDigitalColumn & 
UTLDigitalColumn::operator = (const UTLDigitalColumn &ot)
{
    SetID(ot.GetID());
    return *this;
}

const UTL::Expression 
UTLDigitalColumn::GetDelay() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Delay");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL; 
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();   
}
 
const UTL::Expression 
UTLDigitalColumn::GetVil() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Vil");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}
 
const UTL::Expression 
UTLDigitalColumn::GetVih() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Vih");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetVol() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Vol");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetVoh() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Voh");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetIol() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Iol");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetIoh() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Ioh");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetVref() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Vref");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetRlv() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("Rlv");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetClampHi() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("ClampHi");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetClampLo() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
    int index = evr.GetResourceLabelIndex("ClampLo");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {   
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetVilVih() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    const Expr *exprObj = levelsColObj ? levelsColObj->GetVilVihExpr() : 0;
    if ( exprObj ) {   
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetVihVil() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    const Expr *exprObj = levelsColObj ? levelsColObj->GetVihVilExpr() : 0;
    if ( exprObj ) {   
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetClampLoHi() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    const Expr *exprObj = levelsColObj ? levelsColObj->GetClampLoHiExpr() : 0;
    if ( exprObj ) {   
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDigitalColumn::GetClampHiLo() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    const Expr *exprObj = levelsColObj ? levelsColObj->GetClampHiLoExpr() : 0;
    if ( exprObj ) {   
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

// UTLDigitalCalColumn

UTLDigitalCalColumn::
UTLDigitalCalColumn()
{
}

UTLDigitalCalColumn::
UTLDigitalCalColumn(unsigned int id) : UTLColumn(id)
{
}

UTLDigitalCalColumn::
UTLDigitalCalColumn(const UTLDigitalCalColumn &ot) : UTLColumn(ot)
{
}

UTLDigitalCalColumn::
~UTLDigitalCalColumn()
{
}

UTLDigitalCalColumn &UTLDigitalCalColumn::
operator = (const UTLDigitalCalColumn &ot)
{
    SetID(ot.GetID());
    return *this;
}

const UTL::Expression UTLDigitalCalColumn::
GetVref2Vih() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_CALIBRATION_PINS);
    int index = evr.GetResourceLabelIndex("Cal_Vref_Vih");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index) : NULL;
    if ( exprObj )
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    return UTL::Expression();
}

const UTL::Expression UTLDigitalCalColumn::
GetVref2Vil() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_CALIBRATION_PINS);
    int index = evr.GetResourceLabelIndex("Cal_Vref_Vil");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index) : NULL;
    if ( exprObj )
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    return UTL::Expression();
}

const UTL::Expression UTLDigitalCalColumn::
GetVih2Vref() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_CALIBRATION_PINS);
    int index = evr.GetResourceLabelIndex("Cal_Vih_Vref");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index) : NULL;
    if ( exprObj )
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    return UTL::Expression();
}

const UTL::Expression UTLDigitalCalColumn::
GetVil2Vref() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_CALIBRATION_PINS);
    int index = evr.GetResourceLabelIndex("Cal_Vil_Vref");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index) : NULL;
    if ( exprObj )
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    return UTL::Expression();
}

const UTL::Expression UTLDigitalCalColumn::
GetVil2Vih() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_CALIBRATION_PINS);
    int index = evr.GetResourceLabelIndex("Cal_Vil_Vih");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index) : NULL;
    if ( exprObj )
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    return UTL::Expression();
}

const UTL::Expression UTLDigitalCalColumn::
GetVih2Vil() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_CALIBRATION_PINS);
    int index = evr.GetResourceLabelIndex("Cal_Vih_Vil");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index) : NULL;
    if ( exprObj )
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    return UTL::Expression();
}

// UTLPowerSeqColumn

UTLPowerSeqColumn::UTLPowerSeqColumn()
{
}

UTLPowerSeqColumn::UTLPowerSeqColumn(unsigned int id):UTLColumn(id)
{
}

UTLPowerSeqColumn::UTLPowerSeqColumn(const UTLPowerSeqColumn &ot):UTLColumn(ot)
{
}

UTLPowerSeqColumn::~UTLPowerSeqColumn()
{
}

UTLPowerSeqColumn &
UTLPowerSeqColumn::operator = (const UTLPowerSeqColumn &ot)
{
    SetID(ot.GetID());
    return *this;
}

const UTL::Expression 
UTLPowerSeqColumn::GetDelay() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SEQ_POWER_PINS);
    int index = evr.GetResourceLabelIndex("Delay");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLPowerSeqColumn::GetVcc() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SEQ_POWER_PINS);
    int index = evr.GetResourceLabelIndex("PowerSupply");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLPowerSeqColumn::GetStepValue() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SEQ_POWER_PINS);
    int index = evr.GetResourceLabelIndex("StepSize");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {   
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();

}

const UTL::Expression 
UTLPowerSeqColumn::GetStepDelay() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SEQ_POWER_PINS);
    int index = evr.GetResourceLabelIndex("StepDelay");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

// UTLVIColumn

UTLVIColumn::UTLVIColumn()
{
}

UTLVIColumn::UTLVIColumn(unsigned int id):UTLColumn(id)
{
}

UTLVIColumn::UTLVIColumn(const UTLVIColumn &ot):UTLColumn(ot)
{
}

UTLVIColumn::~UTLVIColumn()
{
}

UTLVIColumn &
UTLVIColumn::operator = (const UTLVIColumn &ot)
{
    SetID(ot.GetID());
    return *this;
}

const UTL::Expression 
UTLVIColumn::GetDelay() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_REF_PINS);
    int index = evr.GetResourceLabelIndex("Delay");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLVIColumn::GetForceValue() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_REF_PINS);
    int index = evr.GetResourceLabelIndex("__ForceValue");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLVIColumn::GetForceRange() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_REF_PINS);
    int index = evr.GetResourceLabelIndex("__ForceRange");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLVIColumn::GetMeasureRange() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_REF_PINS);
    int index = evr.GetResourceLabelIndex("__MeasureRange");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLVIColumn::GetClampLo() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_REF_PINS);
    int index = evr.GetResourceLabelIndex("__LowClamp");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLVIColumn::GetClampHi() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_REF_PINS);
    int index = evr.GetResourceLabelIndex("__HighClamp");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

// UTLDCTestColumn

UTLDCTestColumn::UTLDCTestColumn()
{
}

UTLDCTestColumn::UTLDCTestColumn(unsigned int id):UTLColumn(id)
{
}

UTLDCTestColumn::UTLDCTestColumn(const UTLDCTestColumn &ot):UTLColumn(ot)
{
}

UTLDCTestColumn::~UTLDCTestColumn()
{
}

UTLDCTestColumn &
UTLDCTestColumn::operator = (const UTLDCTestColumn &ot)
{
    SetID(ot.GetID());
    return *this;
}

const UTL::Expression 
UTLDCTestColumn::GetDelay() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_TEST_PINS);
    int index = evr.GetResourceLabelIndex("Delay");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDCTestColumn::GetForceValue() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_TEST_PINS);
    int index = evr.GetResourceLabelIndex("__ForceValue");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDCTestColumn::GetForceRange() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_TEST_PINS);
    int index = evr.GetResourceLabelIndex("__ForceRange");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDCTestColumn::GetMeasureRange() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_TEST_PINS);
    int index = evr.GetResourceLabelIndex("__MeasureRange");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDCTestColumn::GetClampHi() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_TEST_PINS);
    int index = evr.GetResourceLabelIndex("__HighClamp");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDCTestColumn::GetClampLo() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_TEST_PINS);
    int index = evr.GetResourceLabelIndex("__LowClamp");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDCTestColumn::GetLimitHi() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_TEST_PINS);
    int index = evr.GetResourceLabelIndex("__HighLimit");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression 
UTLDCTestColumn::GetLimitLo() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_DC_TEST_PINS);
    int index = evr.GetResourceLabelIndex("__LowLimit");
    const Expr *exprObj = (levelsColObj != NULL) ?  levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

// ***************************************************************************** 
UTLSerdesColumn::UTLSerdesColumn()
{
  // intentionally blank
}

UTLSerdesColumn::UTLSerdesColumn(unsigned int id):UTLColumn(id)
{
  // intentionally blank
}

UTLSerdesColumn::UTLSerdesColumn(const UTLSerdesColumn &ot):UTLColumn(ot)
{
  // intentionally blank
}

UTLSerdesColumn::~UTLSerdesColumn()
{
  // intentionally blank
}

UTLSerdesColumn &
UTLSerdesColumn::operator = (const UTLSerdesColumn &ot)
{
    SetID(ot.GetID());
    return *this;
}

const UTL::Expression
UTLSerdesColumn::GetVswing() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Vswing");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression
UTLSerdesColumn::GetVil() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Vil");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression
UTLSerdesColumn::GetVih() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Vih");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression
UTLSerdesColumn::GetVob() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Vob");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression
UTLSerdesColumn::GetVcom() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Vcom");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression
UTLSerdesColumn::GetVod() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Vod");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression
UTLSerdesColumn::GetVref() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Vref");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression
UTLSerdesColumn::GetEmphasis() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Emphasis");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

const UTL::Expression
UTLSerdesColumn::GetEqualization() const
{
    LevelsColumn *levelsColObj = static_cast<LevelsColumn *>(GetColumnObj(GetID()));
    EVResource evr(EVResource::LEVELS_COL_SERDES_PINS);
    int index = evr.GetResourceLabelIndex("Equalization");
    const Expr *exprObj = (levelsColObj != NULL) ? levelsColObj->GetCell(index):NULL;
    if ( exprObj ) {
        return ObtainUTLExpression(const_cast<Expr*>(exprObj));
    }
    return UTL::Expression();
}

// ---------------------------------------------------------------------------

static int
ConvertPinTypeAllConstraintIndexToRowIndex (EVO_PinType *pt, int all_constraint_index)
{
    int row_index = all_constraint_index; // default row_index to same as all_constraint_index

    if (pt != NULL) {
        const evp_TSPinTypeData *pintype_data = pt->GetPinTypeData(pt->GetType());    //->GetAllPinTypeData();
        int num_rows = pt -> GetNumRows ();
        for (int row = 0; row < num_rows; row++) {
            if (pintype_data[row].Constraint == all_constraint_index) {
                row_index = row;
                break;
            } // if (pintype_data[row].Constraint == all_constraint_index)
        } // for (int row = 0; ...)
    } // if (pt != NULL)

    return (row_index);
} // ConvertPinTypeAllConstraintIndexToRowIndex ()

// ---------------------------------------------------------------------------

// *****************************************************************************
extern int utl_PinGetInternalConstraintType(const UTL::PintypeConstraintTypeS &type);

// Make these thread local as multiple threads might call this function
// which could result in these variables being assigned in mismatched orders.
static __thread unsigned int CachedPinTypeID = 0xFFFFFFFF;
static __thread EVO_PinType *CachedPinTypePtr = NULL;

static EVO_PinType *GetPinTypePtr(unsigned int id)
{
    if (id != CachedPinTypeID) {
        // THREAD_TODO SHM_TODO : GetObject is thread safe, 
        // but there is no guarantee another thread won't delete the BaseSymbol
        // In the future, when shared memory is gone, look into changing these to shared_ptr's.
        BaseSymbol *sym = EV_CURTP -> GetObject(id);
        if ((sym != NULL) && (sym->CheckType(EV_PIN_TYPE))) {
            CachedPinTypePtr = (EVO_PinType *)sym;
            CachedPinTypeID = id;
        }
	else {
	    CachedPinTypeID = 0xFFFFFFFF;
	    CachedPinTypePtr = NULL;
	}
    }
    return CachedPinTypePtr;
}

const unsigned int UTLPinType::ResetID = 0xFFFFFF;

UTLPinType::
UTLPinType() : UTLBaseWrapper(UTLBaseWrapper::PIN_TYPE)
{
}

UTLPinType::
UTLPinType(unsigned int id) : UTLBaseWrapper(UTLBaseWrapper::PIN_TYPE, id)
{
}

UTLPinType::
UTLPinType(const UTLPinType &ot) : UTLBaseWrapper(ot)
{
}

UTLPinType::
~UTLPinType()
{
}

UTLPinType &UTLPinType::
operator = (const UTLPinType &ot)
{
    SetID(ot.GetID());
    return *this;
}

UTL::PinType UTLPinType::
GetPinTypeObject() const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	UTL::PinType obj = pt -> GetName();
	return obj;
    }
    return UTL::UTL_VOID;
}

void UTLPinType::
SetResolveError()
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	EV_CURTP -> SetAdapterboardValid(FALSE);
    }
}

UTL::PintypeTypeS UTLPinType::
GetBasicType() const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	return UTL_GetPintypeType(pt -> GetType());
    }
    return UTL::PINTYPE_NULL_PIN;
}

const UTL::PinML UTLPinType::
GetPin() const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	int pgid = pt -> GetPGID();
        return UTL_GetPinMLFromPgid(pgid);
    }
    return (UTL::UTL_VOID);
}

UTL::Expression UTLPinType::
GetPinGroupExpr() const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	EVO_PinGroupExpr *expr = pt -> GetPinGroupExpr();
	if (expr != NULL)
	    return ObtainUTLExpression(expr);
    }
    return UTL::Expression();
}

UTL::Expression UTLPinType::
GetMaxAbsExpr(const UTL::PintypeConstraintTypeS &type) const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	int index = utl_PinGetInternalConstraintType(type);
	Expr *ee = (Expr *)pt -> GetUserAbsMaxExpr(index);
	if (ee != NULL)
	    return ObtainUTLExpression(ee);
    }
    return UTL::Expression();
}

bool UTLPinType::
HasUserDefinedValues(const UTL::PintypeConstraintTypeS &type, bool IsMaxConstraint) const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	int index = utl_PinGetInternalConstraintType(type);
	return (pt -> GetIsDefault(index, IsMaxConstraint ? EVP_ColumnMax : EVP_ColumnMin) == FALSE) ? true : false;
    }
    return false;
}

bool UTLPinType::
GetUserConstraints(const UTL::PintypeConstraintTypeS &type, UTL::FloatS &Min, UTL::FloatS &Max) const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	int index = utl_PinGetInternalConstraintType(type);
	// Convert all constraint index to row_index for the PinType
	int row_index = ConvertPinTypeAllConstraintIndexToRowIndex (pt, index);
	const Expr *emin = pt -> GetUserExpr(row_index, EVP_ColumnMin);
	const Expr *emax = pt -> GetUserExpr(row_index, EVP_ColumnMax);
	bool ret = false;
	if (emin != NULL) { 
	    Min = emin -> GetValue();
	    ret = true;
	}
	else
	    Min = UTL::UTL_VOID;
	if (emax != NULL) {
	    Max = emax -> GetValue();
	    ret = true;
	}
	else
	    Max = UTL::UTL_VOID;
	return ret;
    }
    return false;
}

namespace
{
    std::recursive_mutex & UpdateConstraintMutex()
    {
        static std::recursive_mutex * instance = new std::recursive_mutex;
        return *instance;   
    }
}

void UTLPinType::
UpdateHWConstraint(int hw_type, const UTL::PintypeConstraintTypeS &type, double min_constraint, double max_constraint)
{
    std::lock_guard<std::recursive_mutex> lock(UpdateConstraintMutex());
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
        int index = utl_PinGetInternalConstraintType(type);
        pt -> UpdateHardwareConstraintExpr(hw_type, index, min_constraint, max_constraint);
    }
}

static void AddHardwareCell(EV_Mcl &mcl, int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const UTL::Expression &value, int modifier)
{
    const utl_ObjHdr *hdpin = reinterpret_cast<const utl_ObjHdr*>(&pins);
    const EVO_PinGroupExpr *pinsExpr = (hdpin != NULL) ? static_cast<const EVO_PinGroupExpr *>(utl_Expression::GetExprPtr(*hdpin)) : NULL;

    const utl_ObjHdr *hdVal = reinterpret_cast<const utl_ObjHdr*>(&value);
    const Expr *valueExpr = (hdVal != NULL) ? utl_Expression::GetExprPtr(*hdVal) : NULL;
    if ((pinsExpr != NULL) && (valueExpr != NULL))
        mcl.AddHwCell(valueExpr, pinsExpr, param, modifier, 0.0, hwtype, property_id, driver_id);
}

void UTLPinType::
AddCellToPTRanges(int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const UTL::Expression &value, int modifier)
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL)
	AddHardwareCell(EV_CURTP -> GetPTRanges(), hwtype, property_id, driver_id, param, pins, value, modifier);
}

void UTLPinType::
AddCellToPTOneTime(int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const UTL::Expression &value, int modifier)
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL)
	AddHardwareCell(EV_CURTP -> GetPTOneTime(), hwtype, property_id, driver_id, param, pins, value, modifier);
}

UTLVIPinType UTLPinType::
GetVIPinType()
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if ((pt != NULL) && (pt -> GetType() == POWER_PIN))
	return UTLVIPinType(GetID());
    return UTLVIPinType();
}

const UTLVIPinType UTLPinType::
GetVIPinType() const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if ((pt != NULL) && (pt -> GetType() == POWER_PIN))
	return UTLVIPinType(GetID());
    return UTLVIPinType();
}

UTLSerdesPinType UTLPinType::
GetSerdesPinType ()
{
    EVO_PinType *pt = GetPinTypePtr (GetID ());
    if ((pt != NULL) && (pt -> GetType() == SERDES_PIN)) {
	return UTLSerdesPinType(GetID ());
    } // if ((pt != NULL) && ...)
    return (UTLSerdesPinType ());
} // UTLPinType::GetSerdesPinType ()

const UTLSerdesPinType UTLPinType::
GetSerdesPinType () const
{
    EVO_PinType *pt = GetPinTypePtr (GetID ());
    if ((pt != NULL) && (pt -> GetType() == SERDES_PIN)) {
	return UTLSerdesPinType(GetID ());
    } // if ((pt != NULL) && ...)
    return (UTLSerdesPinType ());
} // UTLPinType::GetSerdesPinType ()

extern int utl_PinGetInternalConstraintType(const UTL::PintypeConstraintTypeS &type);
bool UTLPinType::
GetConstraintExpr(const utl_IPinML &pins, const UTL::PintypeConstraintTypeS &type, bool MaxExpr, UTL::Expression &ResExpr)
{
    int pgid = pins.GetPgid();
        // VerifyPinGroup will return false when inside an ART or SUT
    if (EV_CURTP->GetCSIndex(pgid) != 0 || VerifyPinGroup(pgid)) {
	EVO_PTConstraint *ptcs = EV_CURTP->GetConstraint(pgid);
	int index = utl_PinGetInternalConstraintType(type);
	if ((ptcs != NULL) && (index >= 0)) {
	    Expr *ee = NULL;
	    if (MaxExpr)
		ee = ptcs -> GetMaxConstraint(index);
	    else
		ee = ptcs -> GetMinConstraint(index);
	    if (ee != NULL) {
		ResExpr = ObtainUTLExpression(ee);
                return true;
            }
        }
    }
    ResExpr = UTL::Expression();
    return false;
}

void UTLPinType::
CreateHWTypeConstraintExpr (int hwtype, 
	const UTL::PintypeConstraintTypeS &type, double min, double max)
{
    const char* hw_type_name = 
    	UTL_RESOURCE_MANAGER::GetResourceManager()->GetHardwareTypeName(hwtype);    

	EVP_AllConstraint cs_index = 
    	(EVP_AllConstraint)utl_PinGetInternalConstraintType(type);

	Expr* min_cell = evD_CreateConstraintExpr (hw_type_name, cs_index, 
    										   EVP_ColumnMin);
	Expr* max_cell = evD_CreateConstraintExpr (hw_type_name, cs_index, 
    										   EVP_ColumnMax);
    min_cell->Jam(min);
    max_cell->Jam(max);
}

// ***************************************************************************** 

UTLVIPinType::
UTLVIPinType() : UTLBaseWrapper(UTLBaseWrapper::PIN_TYPE)
{
}
 
UTLVIPinType::
UTLVIPinType(unsigned int id) : UTLBaseWrapper(UTLBaseWrapper::PIN_TYPE, id)
{
}

UTLVIPinType::
UTLVIPinType(const UTLVIPinType &ot) : UTLBaseWrapper(ot)
{
}

UTLVIPinType::
~UTLVIPinType()
{
}

UTLVIPinType &UTLVIPinType::
operator = (const UTLVIPinType &ot)
{
    SetID(ot.GetID());
    return *this;
}

UTL::PinType UTLVIPinType::
GetPinTypeObject() const
{
    return UTLPinType(GetID()).GetPinTypeObject();
}

const UTL::PinML UTLVIPinType::
GetPin() const
{
    return UTLPinType(GetID()).GetPin();
}

UTL::Expression UTLVIPinType::
GetPinGroupExpr() const
{
    return UTLPinType(GetID()).GetPinGroupExpr();
}

const UTL::FloatS UTLVIPinType::
GetMaxAbsoluteCurrent() const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    if (pt != NULL) {
	double val = pt -> GetMaxCurrent();
	if (val > 0.0)
	    return val;
    }
    return UTL::UTL_VOID;
}

bool UTLVIPinType::
CheckControlFlag(ControlFlags flag) const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    EVP_VIPinType           *vipt = (pt != NULL) ? pt -> GetVIPinType() : NULL;
    if (vipt != NULL) {
	switch(flag) {
	    case AllowGanging:
		return vipt -> GetBehaviorFlag(EVP_VIPinType::AllowGanging);
	    default:
		break;
	}
    }
    return false;
}

bool UTLVIPinType::
HasUserDefinedValues(Fields field) const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    EVP_BasePowerPinType *ppt = (pt != NULL) ? pt -> GetBasePowerPinType() : NULL;
    if (ppt != NULL) {
	EVP_UTLPwrFields pfield = EVP_UTL_PWR_FIELD_MAX;
	switch(field) {
	    case AbsLoadComp:	pfield = EVP_UTL_PWR_ABS_LOAD_COMP; break;
	    case AbsICCMax:		pfield = EVP_UTL_PWR_ABS_ICC_MAX; break;
	    case PowerSupplyMin:	pfield = EVP_UTL_PWR_VCC_MIN; break;
	    case PowerSupplyMax:	pfield = EVP_UTL_PWR_VCC_MAX; break;
	    case TimeConst:		pfield = EVP_UTL_PWR_TIME_CONST; break;
	    case Gain:		pfield = EVP_UTL_PWR_GAIN; break;
	}
	if ((pfield < EVP_UTL_PWR_FIELD_MAX) && (ppt -> GetDefaultFlag(pfield) == FALSE))
	     return true;
    }
    return false;
}

UTL::Expression UTLVIPinType::
GetFieldExpression(Fields field) const
{
    EVO_PinType *pt = GetPinTypePtr(GetID());
    EVP_BasePowerPinType *ppt = (pt != NULL) ? pt -> GetBasePowerPinType() : NULL;
    if (ppt != NULL) {
	if (HasUserDefinedValues(field)) {
	     EVP_UTLPwrFields pfield = EVP_UTL_PWR_FIELD_MAX;
	     switch(field) {
		case AbsLoadComp:	pfield = EVP_UTL_PWR_ABS_LOAD_COMP; break;
		case AbsICCMax:		pfield = EVP_UTL_PWR_ABS_ICC_MAX; break;
		case PowerSupplyMin:	pfield = EVP_UTL_PWR_VCC_MIN; break;
		case PowerSupplyMax:	pfield = EVP_UTL_PWR_VCC_MAX; break;
		case TimeConst:		pfield = EVP_UTL_PWR_TIME_CONST; break;
		case Gain:		pfield = EVP_UTL_PWR_GAIN; break;
	     }
	     if (pfield < EVP_UTL_PWR_FIELD_MAX) {
		Expr *ee = ppt -> GetUTLPowerExpr(pfield);
		if (ee != NULL)
		    return ObtainUTLExpression(ee);
	     }
	}
    }
    return UTL::Expression();
}

// ***************************************************************************** 

UTLSerdesPinType::
UTLSerdesPinType () :
    UTLBaseWrapper (UTLBaseWrapper::PIN_TYPE)
{
    // Intentionally left blank
} // UTLSerdesPinType::UTLSerdesPinType ()
 
UTLSerdesPinType::
UTLSerdesPinType (unsigned int id) :
    UTLBaseWrapper (UTLBaseWrapper::PIN_TYPE, id)
{
    // Intentionally left blank
} // UTLSerdesPinType::UTLSerdesPinType ()

UTLSerdesPinType::
UTLSerdesPinType (const UTLSerdesPinType &ot) :
    UTLBaseWrapper (ot)
{
    // Intentionally left blank
} // UTLSerdesPinType::UTLSerdesPinType ()

UTLSerdesPinType::
~UTLSerdesPinType ()
{
    // Intentionally left blank
} // UTLSerdesPinType::~UTLSerdesPinType ()

UTLSerdesPinType &UTLSerdesPinType::
operator= (const UTLSerdesPinType &ot)
{
    SetID (ot.GetID ());
    return (*this);
} // UTLSerdesPinType::operator= ()

UTL::PinType UTLSerdesPinType::
GetPinTypeObject () const
{
    return (UTLPinType(GetID()).GetPinTypeObject ());
} // UTLSerdesPinType::GetPinTypeObject ()

UTL::Expression UTLSerdesPinType::
GetPinGroupExpr () const
{
    return UTLPinType (GetID ()).GetPinGroupExpr ();
} // UTLSerdesPinType::GetPinGroupExpr ()

UTL::Expression UTLSerdesPinType::
GetFieldExpression (Fields field) const
{
    EVO_PinType *pt = GetPinTypePtr (GetID ());
    EVP_SerDesPinType *spt = (pt != NULL) ? pt -> GetSerDesPinType () : NULL;
    if ((spt != NULL) && (field == SyncKey)) {
	Expr *utlSyncWordExpr = spt -> GetUTLSyncWordExpr ();
	if (utlSyncWordExpr != NULL) {
	    return (ObtainUTLExpression (utlSyncWordExpr));
	} // if (utlSyncWordExpr != NULL)
    } // if (spt != NULL)
    return (UTL::Expression ());
} // UTLSerdesPinType::GetFieldExpression ()

void UTLSerdesPinType::
AddCellToPTOneTime (int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression &pins, const UTL::Expression &value, int modifier)
{
    UTLPinType (GetID ()).AddCellToPTOneTime (hwtype, property_id, driver_id, param, pins, value, modifier);
} // UTLSerdesPinType::AddCellToPTOneTime ()

// returns the coupling type for the pin type
UTLSerdesPinType::CouplingType UTLSerdesPinType::
GetCoupingType () const
{
    CouplingType couplingType = DC_Coupling;
    EVO_PinType *pt = GetPinTypePtr (GetID ());
    if ((pt != NULL) && (pt -> ValidCoupling ()) && (pt -> GetCoupling () == EVP_COUPLING_AC)) {
	couplingType = AC_Coupling;
    } // if ((pt != NULL) && ...)
    return (couplingType);
} // UTLSerdesPinType::GetCoupingType ()

// ***************************************************************************** 

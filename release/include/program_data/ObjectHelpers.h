#pragma once
#include "Field.h"
#include <type_traits>

namespace stgcore { namespace ProgramData {
    class AdapterBoard;
    class AliasMap;
    class ApplicationLibrary;
    class Axis;
    class BaseObject;
    class Bin;
    class BinMap;
    class Breakpoint;
    class Calibration;
    class ConcurrentTestGroup;
    class DeviceSetup;
    class Expression;
    class ExternalInterface;
    class ExternalReference;
    class Flow;
    class FlowNode;
    class FlowNode_Base;
    class FormatSet;
    class FunctionCall;
    class GraphicalDebug;
    class ImmediateMode;
    class Levels;
    class LimitTable;
    class Margin;
    class Mask;
    class MemoryBitMap;
    class MemoryDescriptor;
    class MTDPattern;
    class OperatorVariable;
    class Pattern;
    class PatternDebug;
    class PatternSetup;
    class PatternSetup_PatternBurst;
    class PinGroup;
    class PinState;
    class PinType;
    class Shmoo;
    class Spec;
    class SubFlow;
    class SuspendState;
    class SyncTable;
    class TestGroup;
    class TestProgram;
    class WaferDescriptor;
    class WaveformCapture;
    class WaveformTable;
    class TestGroup_TestBlockAddExecArgument;
    class TestGroup_TestBlock;
    class TestGroup_ArrayOfGroup;
    class Pattern_ScanDefinition;
    enum class PinType_ConstraintName;
    class WaveformTable_Section;
    enum class PinType_BehaviorFlags;
    enum class OperatorVariable_Direct;
    class ObjectReference;
    class PatternSetup_Reference;
    class ExternalReference_Reference;
    class Bin_Reference;
    class Margin_Reference;
    class Mask_Reference;
    class OperatorVariable_Reference;
    class ExternalInterface_Reference;
    class MemoryBitMap_Reference;
    class ImmediateMode_Reference;
    class Spec_Reference;
    class AliasMap_Reference;
    class WaveformCapture_Reference;
    class Calibration_Reference;
    class SubFlow_Reference;
    class Breakpoint_Reference;
    class PinType_Reference;
    class Shmoo_Reference;
    class AdapterBoard_Reference;
    class LimitTable_Reference;
    class ConcurrentTestGroup_Reference;
    class SyncTable_Reference;
    class FlowNode_Reference;
    class PatternDebug_Reference;
    class MemoryDescriptor_Reference;
    class FunctionCall_Reference;
    class Pattern_Reference;
    class Flow_Reference;
    class FormatSet_Reference;
    class WaferDescriptor_Reference;
    class TestProgram_Reference;
    class PinGroup_Reference;
    class GraphicalDebug_Reference;
    class PinState_Reference;
    class Levels_Reference;
    class WaveformTable_Reference;
    class Axis_Reference;
    class ApplicationLibrary_Reference;
    class BinMap_Reference;
    class SuspendState_Reference;
    class TestGroup_Reference;
    class DeviceSetup_Reference;

    // Assign an expression inputString by assigning a string to the Expression object
    template <>
    Expression from_string<Expression>(const std::string& inputString);
    
    // Assign an object reference using the name of the object.
    template<> ObjectReference from_string<ObjectReference>(const std::string& name);
    template<> PatternSetup_Reference from_string<PatternSetup_Reference>(const std::string& name);
    template<> ExternalReference_Reference from_string<ExternalReference_Reference>(const std::string& name);
    template<> Bin_Reference from_string<Bin_Reference>(const std::string& name);
    template<> Margin_Reference from_string<Margin_Reference>(const std::string& name);
    template<> Mask_Reference from_string<Mask_Reference>(const std::string& name);
    template<> OperatorVariable_Reference from_string<OperatorVariable_Reference>(const std::string& name);
    template<> ExternalInterface_Reference from_string<ExternalInterface_Reference>(const std::string& name);
    template<> MemoryBitMap_Reference from_string<MemoryBitMap_Reference>(const std::string& name);
    template<> ImmediateMode_Reference from_string<ImmediateMode_Reference>(const std::string& name);
    template<> Spec_Reference from_string<Spec_Reference>(const std::string& name);
    template<> AliasMap_Reference from_string<AliasMap_Reference>(const std::string& name);
    template<> WaveformCapture_Reference from_string<WaveformCapture_Reference>(const std::string& name);
    template<> Calibration_Reference from_string<Calibration_Reference>(const std::string& name);
    template<> SubFlow_Reference from_string<SubFlow_Reference>(const std::string& name);
    template<> Breakpoint_Reference from_string<Breakpoint_Reference>(const std::string& name);
    template<> PinType_Reference from_string<PinType_Reference>(const std::string& name);
    template<> Shmoo_Reference from_string<Shmoo_Reference>(const std::string& name);
    template<> AdapterBoard_Reference from_string<AdapterBoard_Reference>(const std::string& name);
    template<> LimitTable_Reference from_string<LimitTable_Reference>(const std::string& name);
    template<> ConcurrentTestGroup_Reference from_string<ConcurrentTestGroup_Reference>(const std::string& name);
    template<> SyncTable_Reference from_string<SyncTable_Reference>(const std::string& name);
    template<> FlowNode_Reference from_string<FlowNode_Reference>(const std::string& name);
    template<> PatternDebug_Reference from_string<PatternDebug_Reference>(const std::string& name);
    template<> MemoryDescriptor_Reference from_string<MemoryDescriptor_Reference>(const std::string& name);
    template<> FunctionCall_Reference from_string<FunctionCall_Reference>(const std::string& name);
    template<> Pattern_Reference from_string<Pattern_Reference>(const std::string& name);
    template<> Flow_Reference from_string<Flow_Reference>(const std::string& name);
    template<> FormatSet_Reference from_string<FormatSet_Reference>(const std::string& name);
    template<> WaferDescriptor_Reference from_string<WaferDescriptor_Reference>(const std::string& name);
    template<> TestProgram_Reference from_string<TestProgram_Reference>(const std::string& name);
    template<> PinGroup_Reference from_string<PinGroup_Reference>(const std::string& name);
    template<> GraphicalDebug_Reference from_string<GraphicalDebug_Reference>(const std::string& name);
    template<> PinState_Reference from_string<PinState_Reference>(const std::string& name);
    template<> Levels_Reference from_string<Levels_Reference>(const std::string& name);
    template<> WaveformTable_Reference from_string<WaveformTable_Reference>(const std::string& name);
    template<> Axis_Reference from_string<Axis_Reference>(const std::string& name);
    template<> ApplicationLibrary_Reference from_string<ApplicationLibrary_Reference>(const std::string& name);
    template<> BinMap_Reference from_string<BinMap_Reference>(const std::string& name);
    template<> SuspendState_Reference from_string<SuspendState_Reference>(const std::string& name);
    template<> TestGroup_Reference from_string<TestGroup_Reference>(const std::string& name);

    // Normal this is the name of the object, however in special cases where the object is not named
    // (e.g. ExternalReference) construct a string we can use to identify the object.
    std::string GetLookupName(BaseObject const& object);
    void        BinMapAddBin(BinMap& object, std::string const& binName, int hwBinNumber);
    void        LevelsAddSerdesColumn(Levels& object, std::string const& Group, std::string const& ExecSeq, std::string const& Vswing, std::string const& Vil, std::string const& Vih, std::string const& Vob, std::string const& Vod, std::string const& Vcom, std::string const& Vref, std::string const& Emphasis, std::string const& Equalization);
    void        LevelsAddVIColumn(Levels& object, std::string const& Group, std::string const& ExecSeq, std::string const& ForceValue, std::string const& ForceRange, std::string const& MeasureRange, std::string const& LowClamp, std::string const& HighClamp, std::string const& Delay);
    void        LevelsAddDigitalColumn(Levels& object, std::string const& Group, std::string const& ExecSeq, std::string const& Vil, std::string const& Vih, std::string const& Vol, std::string const& Voh, std::string const& Voc, std::string const& Iol, std::string const& Ioh, std::string const& Vref, std::string const& Rlv, std::string const& ClampLo, std::string const& ClampHi, std::string const& Delay);
    void        LevelsAddDCTestColumn(Levels& object, std::string const& Group, std::string const& ExecSeq, std::string const& ForceValue, std::string const& ForceRange, std::string const& MeasureRange, std::string const& LowClamp, std::string const& HighClamp, std::string const& LowLimit, std::string const& HighLimit);
    void        LevelsAddSeqPowerColumn(Levels& object, std::string const& Group, std::string const& ExecSeq, std::string const& PowerSupply, std::string const& StepSize, std::string const& StepDelay, std::string const& Delay);
    void        LevelsAddCalibrationColumn(Levels& object, std::string const& Group, std::string const& Cal_Vref_Vih, std::string const& Cal_Vref_Vil, std::string const& Cal_Vih_Vref, std::string const& Cal_Vil_Vref, std::string const& Cal_Vil_Vih, std::string const& Cal_Vih_Vil);
    void        TestGroupAddMask(TestGroup& object, std::string const& name);
    void        TestGroupAddEntryObject(TestGroup& object, std::string const& name);
    void        TestGroupAddExitObject(TestGroup& object, std::string const& name);
    void        TestGroupInheritExecute(TestGroup& object, std::string const& exec);
    void        TestGroup_TestBlockAddExecArgument(TestGroup_TestBlock& object, std::string const& argumentName, std::string const& argumentValue);
    void        TestGroup_TestBlockAddArrayOfArgument(TestGroup_TestBlock& object, TestGroup_ArrayOfGroup const& arrayOfGroup);
    void        TestGroup_ArrayOfGroupAddArgument(TestGroup_ArrayOfGroup& object, std::string const& argumentName, std::vector<std::string> const& values);
    void        TestGroupAddSpecDotCat(TestGroup& node, std::string const& specDotCat);
    void        TestGroupAddSpecCat(TestGroup& node, std::string const& specName, std::string const& catExpr);
    // get the port index in the test group with the matching port expression. If one does not exist it will be created.
    int         TestGroupGetPort(TestGroup& testgroup, std::string const& portExpression);
    // get the port index in the test group with the expression: ".Result = TM_RESULT:TM_PASS". If one does not exist it will be created.
    int         TestGroupGetPassingPort(TestGroup& node);
    // get the port index in the test group with the expression: "TRUE". If one does not exist it will be created.
    int         TestGroupGetDefaultPort(TestGroup& node);
    void        FlowNodeAddSpecDotCat(FlowNode& node, std::string const& specDotCat);
    void        FlowNodeAddSpecCat(FlowNode& node, std::string const& specName, std::string const& catExpr);
    void        FlowUpdateEntryPoint(Flow& flow, std::string const& entryPoint, std::string const& subflow);
    void        MaskAddParamColMask(Mask& mask, std::string const& paramName, std::string const& col);
    void        SpecAddParam(Spec& spec, std::string const& paramName, std::string const& categoryName, std::string const& minV, std::string const& typV, std::string const& maxV, std::string const& exprType);
    void        PatternAddSubsetPins(Pattern& pattern, std::string const& name, std::string const& pins);
    void        PatternAddPinUsage(Pattern& pattern, std::string const& digitalType, std::string const& pins);
    void        PatternAddBusDefinition(Pattern& pattern, std::string const& name, std::string const& pins, std::string const& radix);
    void        PatternAddDataRatio(Pattern& pattern, std::string const& pins, int value);
    void        Pattern_ScanDefinitionAddRecord(Pattern_ScanDefinition& scanDefinition, std::string const& pins, int chainLength, std::string const& fill, std::string const& fillAlias);
    void        PatternAddScanDefinition(Pattern& pattern, Pattern_ScanDefinition const& scanDefinition);
    void        PatternAddPinAliasMap(Pattern& pattern, std::string const& pins, std::string const& aliasMap);
    void        PatternAddSendReference(Pattern& pattern, std::string const& name, std::string const& pins);
    void        PatternAddRegisterSendReference(Pattern& pattern, std::string const& name, std::string const& pins);
    void        PatternAddCaptureReference(Pattern& pattern, std::string const& name, std::string const& pins);
    void        PatternAddAlignReference(Pattern& pattern, std::string const& name, std::string const& pins);
    void        PatternAddBackgroundVector(Pattern& pattern, std::string const& name, std::string const& vectorData);
    void        PatternAddVector(Pattern& pattern, std::string const& label, std::string const& vectorData, std::string const& WFTRef, std::string const& headerName, std::string const& backgroundName, std::string const& triggers, std::string const& microInstructions, std::string const& comment);
    void        PatternSetupAddPattern(PatternSetup& patternSetup, std::string const& patternName, std::string const& patternFile, std::string const& sourcePath, std::string const& binaryPath);
    void        PatternSetupInheritPattern(PatternSetup& patternSetup, std::string const& inheritedPattern);
    void        PatternSetupInheritBurst(PatternSetup& patternSetup, std::string const& inheritedBurst);
    void        PatternBurstAddRow(PatternSetup_PatternBurst& patternBurst, std::string const& pattern, std::string const& action, std::string const& startLabel, std::string const& endLabel);
    std::string PinTypeGetMinValue(PinType const& object, PinType_ConstraintName const& name);
    std::string PinTypeGetMaxValue(PinType const& object, PinType_ConstraintName const& name);
    void        PinTypeSetMinValue(PinType& object, PinType_ConstraintName const& name, std::string const& value);
    void        PinTypeSetMaxValue(PinType& object, PinType_ConstraintName const& name, std::string const& value);
    bool        PinTypeGetBehaviorFlag(PinType const& object, PinType_BehaviorFlags flag);
    void        PinTypeSetBehaviorFlag(PinType& object, PinType_BehaviorFlags flag, bool setting);
    void        PinTypeSetBehaviorFlag(PinType& object, PinType_BehaviorFlags flag, std::string const& setting);
    void        OpVarSetDirection(OperatorVariable& object, OperatorVariable_Direct const& direction);
    void        OpVarSetContent(OperatorVariable& object, std::string const& content);
    // search for subflow node by flow node name or by exec name
    std::shared_ptr<FlowNode_Base> SubFlowFindNode(SubFlow& object, std::string const& nodeName);
    // create a new flownode in the subflow for the named bin object. Returns the new flow node name.
    std::string SubFlowAddBinNode(SubFlow& object, std::string const& binName);
    // create a new flownode in the subflow for the named subflow object. Returns the new flow node name.
    std::string SubFlowAddSubFlowNode(SubFlow& object, std::string const& subflowName);
    // add the flownode object to the subflow. Returns the new flow node name.
    std::string SubFlowAddNode(SubFlow& object, std::shared_ptr<BaseObject> const& flownode);
    // add the testgroup object to the subflow. Returns the new flow node name.
    std::string SubFlowAddTestGroupNode(SubFlow& object, std::shared_ptr<BaseObject> const& testgroup);
    // add a port connection from fromName to toName on port port_index. The names can be FlowNode names or Bin/SubFlow names.
    void        SubFlowAddPortConnection(SubFlow& object, std::string const& fromName, std::string const& toName, int portIndex);
    void        WaveformTableAddPerPinFormatSet(WaveformTable& object, std::string const& formatSet, std::string const& pins);
    void        WaveformTableAddPerPinAliasMap(WaveformTable& object, std::string const& aliasMap, std::string const& pins);
    void        WaveformTable_SectionAddFormatEdge(WaveformTable_Section& object, std::string const& timing);
    void        WaveformTable_SectionAddEventEdge(WaveformTable_Section& object, std::string const& event, std::string const& timing);
    WaveformTable_Section WaveformTable_SectionCreateFormatBasedSection(std::string const& format, std::vector<std::string> const& timingList);
    WaveformTable_Section WaveformTable_SectionCreateEdgeBasedSection(std::vector< std::pair<std::string, std::string> > const& edgeList);
    void        DeviceSetupAddRow(DeviceSetup& object, std::string const& tag, std::string const& task, std::string const& pins, std::string const& value, std::string const& comment);
}}

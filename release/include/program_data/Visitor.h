#pragma once
// Implementation of the Visitor pattern over the Meta Objects

// First, we need predeclarations of everything to avoid header hell
// (we can't include all.h here because the objects depend on this class):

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
    class ExternalInterface;
    class ExternalReference;
    class Flow;
    class FlowNode;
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

    // Non-const visitor class.
    // Note: visit functions need to return true/false to flag whether a
    // change was made to the object.
    class Visitor
    {
    public:
        virtual ~Visitor()                       { }
        virtual bool visit(BaseObject&)          { return false; }
        virtual bool visit(AdapterBoard&)        { return false; }
        virtual bool visit(AliasMap&)            { return false; }
        virtual bool visit(ApplicationLibrary&)  { return false; }
        virtual bool visit(Axis&)                { return false; }
        virtual bool visit(Bin&)                 { return false; }
        virtual bool visit(BinMap&)              { return false; }
        virtual bool visit(Breakpoint&)          { return false; }
        virtual bool visit(Calibration&)         { return false; }
        virtual bool visit(ConcurrentTestGroup&) { return false; }
        virtual bool visit(DeviceSetup&)            { return false; }
        virtual bool visit(ExternalInterface&)   { return false; }
        virtual bool visit(ExternalReference&)   { return false; }
        virtual bool visit(Flow&)                { return false; }
        virtual bool visit(FlowNode&)            { return false; }
        virtual bool visit(FormatSet&)           { return false; }
        virtual bool visit(FunctionCall&)        { return false; }
        virtual bool visit(GraphicalDebug&)      { return false; }
        virtual bool visit(ImmediateMode&)       { return false; }
        virtual bool visit(Levels&)              { return false; }
        virtual bool visit(LimitTable&)          { return false; }
        virtual bool visit(Margin&)              { return false; }
        virtual bool visit(Mask&)                { return false; }
        virtual bool visit(MemoryBitMap&)        { return false; }
        virtual bool visit(MemoryDescriptor&)    { return false; }
        virtual bool visit(MTDPattern&)          { return false; }
        virtual bool visit(OperatorVariable&)    { return false; }
        virtual bool visit(Pattern&)             { return false; }
        virtual bool visit(PatternDebug&)        { return false; }
        virtual bool visit(PatternSetup&)        { return false; }
        virtual bool visit(PinGroup&)            { return false; }
        virtual bool visit(PinState&)            { return false; }
        virtual bool visit(PinType&)             { return false; }
        virtual bool visit(Shmoo&)               { return false; }
        virtual bool visit(Spec&)                { return false; }
        virtual bool visit(SubFlow&)             { return false; }
        virtual bool visit(SuspendState&)        { return false; }
        virtual bool visit(SyncTable&)           { return false; }
        virtual bool visit(TestGroup&)           { return false; }
        virtual bool visit(TestProgram&)         { return false; }
        virtual bool visit(WaferDescriptor&)     { return false; }
        virtual bool visit(WaveformCapture&)     { return false; }
        virtual bool visit(WaveformTable&)       { return false; }
        // These functions are called after the ExternalReference visitor.
        // Before and after iterating over the child objects of the External Reference.
        virtual bool beginExternalReference(ExternalReference&)   { return false; }
        virtual bool endExternalReference(ExternalReference&)     { return false; }
    };

    class ConstVisitor
    {
    public:
        virtual ~ConstVisitor()                        { }

        virtual void visit(BaseObject const&)          { }
        virtual void visit(AdapterBoard const&)        { }
        virtual void visit(AliasMap const&)            { }
        virtual void visit(ApplicationLibrary const&)  { }
        virtual void visit(Axis const&)                { }
        virtual void visit(Bin const&)                 { }
        virtual void visit(BinMap const&)              { }
        virtual void visit(Breakpoint const&)          { }
        virtual void visit(Calibration const&)         { }
        virtual void visit(ConcurrentTestGroup const&) { }
        virtual void visit(DeviceSetup const&)            { }
        virtual void visit(ExternalInterface const&)   { }
        virtual void visit(ExternalReference const&)   { }
        virtual void visit(Flow const&)                { }
        virtual void visit(FlowNode const&)            { }
        virtual void visit(FormatSet const&)           { }
        virtual void visit(FunctionCall const&)        { }
        virtual void visit(GraphicalDebug const&)      { }
        virtual void visit(ImmediateMode const&)       { }
        virtual void visit(Levels const&)              { }
        virtual void visit(LimitTable const&)          { }
        virtual void visit(Margin const&)              { }
        virtual void visit(Mask const&)                { }
        virtual void visit(MemoryBitMap const&)        { }
        virtual void visit(MemoryDescriptor const&)    { }
        virtual void visit(MTDPattern const&)          { }
        virtual void visit(OperatorVariable const&)    { }
        virtual void visit(Pattern const&)             { }
        virtual void visit(PatternDebug const&)        { }
        virtual void visit(PatternSetup const&)        { }
        virtual void visit(PinGroup const&)            { }
        virtual void visit(PinState const&)            { }
        virtual void visit(PinType const&)             { }
        virtual void visit(Shmoo const&)               { }
        virtual void visit(Spec const&)                { }
        virtual void visit(SubFlow const&)             { }
        virtual void visit(SuspendState const&)        { }
        virtual void visit(SyncTable const&)           { }
        virtual void visit(TestGroup const&)           { }
        virtual void visit(TestProgram const&)         { }
        virtual void visit(WaferDescriptor const&)     { }
        virtual void visit(WaveformCapture const&)     { }
        virtual void visit(WaveformTable const&)       { }
        // These functions are called after the ExternalReference visitor.
        // Before and after iterating over the child objects of the External Reference.
        virtual void beginExternalReference(ExternalReference const&)   { }
        virtual void endExternalReference(ExternalReference const&)     { }
    };
}}

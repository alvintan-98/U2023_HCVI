This describes how to go about adding a derived rf measurement class to the library. Replace fictional example MorseCode with your own measurement.

//////////////////////////////////////////////////////////////////////////////////////
///User Interface (Put in new file UTL_ModDemodMorseCodeRfMeasurement.h in the includes directory)
//////////////////////////////////////////////////////////////////////////////////////

User facing class. Should not have any functions in common with BaseRfMeasurement. Inheritance is taken care of using the internal classes.

Make sure that:
- destructor is virtual
- copy and move operations are marked with delete;
- class doesn't have any data in it (not even a pointer!)
- anything that can be marked const is const. This includes input params to functions, and any api's that don't modify data

class MorseCodeRFMeasurement : public BaseRfMeasurement
{
    public:
    
  
        explicit MorseCodeRFMeasurement(const StringS &measurementIdString);
        
        virtual ~MorseCodeRFMeasurement();
        MorseCodeRFMeasurement(const MorseCodeRFMeasurement&) = delete;
        MorseCodeRFMeasurement& operator=(MorseCodeRFMeasurement&) = delete;
        MorseCodeRFMeasurement(MorseCodeRFMeasurement&& other) = delete;
        MorseCodeRFMeasurement& operator=(MorseCodeRFMeasurement&& other) = delete;
     
        friend std::ostream& operator<<(std::ostream& os, const MorseCodeRFMeasurement& MorseCodeMeasurement);
        
 
    private:
        class MorseCodeRFMeasurementImpl;
        auto meas() -> MorseCodeRFMeasurementImpl*;
        auto meas() const -> MorseCodeRFMeasurementImpl const*;

};


//////////////////////////////////////////////////////////////////////////////////////
///Implementation code (Put in new file MorseCodeRfMeasurement.cpp)
//////////////////////////////////////////////////////////////////////////////////////

This is the structure of the implementation class. Just change the prefix to the new prefix name and change Internal class parameter of the GetObject to be the new internal class you will create.

Best practices at this level:
- don't hold any data in the implementation class. The shared pointer to your internal class is held in the base class, you just access it through the setup() function.

- inside the MorseCodeRFMeasurement functions, just forward down to the internal class by calling meas()->setup()->foo(). functions in the internal class should match one to one with the MorseCodeRFMeasurement class to keep it simple.

class MorseCodeRFMeasurement::MorseCodeRFMeasurementImpl : public BaseRfMeasurement::BaseRfMeasurementImpl
{
    public:
        explicit MorseCodeRFMeasurementImpl(const StringS &measurementIdString) 
        : BaseRfMeasurementImpl(measManager().GetObject<Internal_MorseCodeMeasure>(std::string(measurementIdString)))
        {}

        inline Internal_MorseCodeMeasure* setup() { return static_cast<Internal_MorseCodeMeasure*>(BaseRfMeasurementImpl::setup()); }
        inline Internal_MorseCodeMeasure const* setup() const { return static_cast<Internal_MorseCodeMeasure const*>(BaseRfMeasurementImpl::setup()); }

        virtual ~MorseCodeRFMeasurementImpl() = default;
        
};



auto MorseCodeRFMeasurement::meas() -> MorseCodeRFMeasurementImpl* 
{ return static_cast<MorseCodeRFMeasurementImpl*>(BaseRfMeasurement::meas()); }

auto MorseCodeRFMeasurement::meas() const -> MorseCodeRFMeasurementImpl const* 
{ return static_cast<MorseCodeRFMeasurementImpl const*>(BaseRfMeasurement::meas());}

MorseCodeRFMeasurement::~MorseCodeRFMeasurement() = default;

MorseCodeRFMeasurement::MorseCodeRFMeasurement(const StringS &measurementIdString)
    :BaseRfMeasurement(std::unique_ptr<MorseCodeRFMeasurementImpl>(new MorseCodeRFMeasurementImpl(measurementIdString)))
{


}


//////////////////////////////////////////////////////////////////////////////////////
///Internal code (Add to Internal_RfMeasurements.h and .cpp)
//////////////////////////////////////////////////////////////////////////////////////

This is where the meat of the implementation is. This class will inherit from the internal base class implement all the specific functionality. When the user creates the top level measurement, a separate instance of this class will be created and stored for every unique string.

.
Below is the minimum that has to be implemented for a new internal measure.

Things to make sure of here:
- do not redefine a variable that is available in the Internal_BaseMeasure class. You have access to the base class variables, just use that instead.
- make everything const by default. if it cannot be const, look for a way to make it const before just removing it. Some things cannot be const (member variables and api's that set them).

class Internal_MorseCodeMeasure : public Internal_BaseMeasure
{
    public:
    explicit Internal_MorseCodeMeasure(const std::string& measureName);
    
    InternalMeasureType getObjectType() override { return InternalMeasureType::MORSE; }
    static  InternalMeasureType getClassType()  { return InternalMeasureType::MORSE; }
    void Prepare() override;
    void Display() override;
    void StartProcessing() override;
    void PlotResults(const PinM &pin) override;

    friend std::ostream& operator<<(std::ostream& os, const Internal_MorseCodeMeasure& meas);

    virtual ~Internal_MorseCodeMeasure() = default;

    private:
    void DetermineSamplingParameters() override;
    bool ValidateSetup() override;
    
};
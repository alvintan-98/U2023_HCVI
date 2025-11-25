// 03-24-04 JT  Remove EVO_CalDataId

#ifndef CAL_ID_HXX
#define CAL_ID_HXX
#include <BaseSharedObject.hxx>
#define EVC_STANDARD_CALIBRATION  "Standard Calibration"

class EVO_CalId		// There is one of these per flow node. Each references
			// an EVO_CalData. There can be at most one EVO_CalData
			// per flow node. EVO_CalDatas can be shared from on
			// eflow node to the next. When they are shared, their
			// usage count will be greater than one. An EVO_CalId
			// with value StandardCalId (defined below) indicates
			// that no focus cal is to be used at that flow
			// node. Typical usage would be as follows: EVO_CalId id
			// = EV_CURTP->GetCalDataArray().AllocCalData();
			// EVO_CalData *data = id.GetCalData(); fill up the data
			// area here id.Collapse() 
{
  public:
    EVO_CalId() : CalTabId(StandardCalId) {}
			// StandardCalId indicates that no EVO_CalData has been
			// allocated for this CalId, and to use standard cal at
			// the flow node that contains this EVO_CalId 
    EVO_CalId(const int id) : CalTabId(id) {}
    EVO_CalId(const EVO_CalId &id) : CalTabId(id.CalTabId) {}
    ~EVO_CalId() {}

    boolean operator==(const EVO_CalId &id) const { return boolean(CalTabId == id.CalTabId); }
    boolean operator!=(const EVO_CalId &id) const { return boolean( ! operator == ( id ) ); }
    boolean operator==(int id) const { return boolean( CalTabId == id ); }
    boolean operator!=(int id) const { return boolean( CalTabId != id ); }
      operator int() const { return CalTabId; }
      
    int GetCalId();
    boolean Collapse(); // This walks through all of the CalTabId's that are
			// different that this one, comparing them to see if the
			// data they reference is equivalent. If one whose data
			// is equivalent is found, decrement the usage count on
			// the current one, and reference the new
			// one. Essentially this is accomplished by walking
			// through the valid CalTabIds, and calling:
			// *GetCalData() == *id.GetCalData(). If this ever
			// returns true, then the EVO_CalData for the current
			// EVO_CalId, and the one referenced by 'id' (whichever
			// that might be) can be collapsed together. 
    boolean Valid() const { return boolean(CalTabId >= 0); }
			// returns whether or not CalTabId is within a valid range
    boolean StandardCal() { return boolean(CalTabId == StandardCalId); }
    static const char *GetStandardCalIdStr();

    int RetCalTabId() const;
			// get access to the cal table id
    void PutCalTabId(int k);
			// set a value into the cal table id


  private:
    static const int StandardCalId;
			// This holds the default value for cal which indicates
			// to use standard cal instead of focus cal 
    int CalTabId;	// This is used as an index into the EVO_CalDataArray
			// which is in the TestProgram object. There should be
			// one of these per flow node. More than one flow node
			// can contain the same EVO_CalId. In that case, the
			// UsageCount for the EVO_CalData would be bumped to
			// reflect this. 
};

#endif

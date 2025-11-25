//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_WaferDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_WAFERDLOG_HXX
#define EV_WAFERDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>

enum EV_WaferSortMethod
{
    EV_Wafer_AscX_AscY,      /* Ascending X inside Ascending Y */
    EV_Wafer_DesX_AscY,      /* Decending X inside Ascending Y */
    EV_Wafer_AscX_DesY,      /* Ascending X inside Decending Y */
    EV_Wafer_DesX_DesY,      /* Decending X inside Decending Y */
    EV_Wafer_SerialNum       /* sort by serial number */
};

struct EV_WaferDataPoint
{
    int Xcoord;                 /* physical coord of die */
    int Ycoord;
    int SWBin;                  /* software bin number */
    int HWBin;                  /* hardware bin number */
    unsigned int SerialN;       /* serial number */
    ev_wfr_TestState DStatus;   /* status, EV_WaferNotest, EV_WaferPass, or EV_WaferFail */
    ev_SiteNumber Site;         /* site this point was tested in */
};

class EV_WaferDlog
  : public EV_DlogHeaderBase
{
  public:
    EV_WaferDlog ();
    ~EV_WaferDlog ();

    EV_DATALOG_ENUM GetEvent() { return EV_WAFERMAP_DLOG; }

    void  DebugDump();

    void SetNumDie (int num);
    void SetNumTested (int num);
    void SetNumPoints (int num);        /* will allocate space for data also, needs to be called before SetInfo */
    void SetInfo (int which, int x, int y, int sw_bin, int hw_bin, unsigned sn,
                  ev_wfr_TestState stat, boolean retest, ev_SiteNumber site);
    void SetDimensions (int Xdim, int Ydim);
    void SetRefCoords (int Xmin, int Ymin, int Xmax, int Ymax);
    void SetComment (const char *str);
    void SetDeviceName (const char *str);
    void SetLotID (const char *str);
    void SetWaferID (const char *str);

    void SetDisplayMode (ev_wfr_DisplayMode mode)       { DisplayMode = mode; };
    ev_wfr_DisplayMode GetDisplayMode () const      { return DisplayMode; };

    boolean CheckFileOpenEvent();
    boolean CheckFileCloseEvent();

  private:
    int NumDie;             /* user entered number of die */
    int NumTested;              /* number tested this wafer */
    int NumPoints;              /* number of points in following array */
    struct EV_WaferDataPoint *Points;   /* array of sorted data */
    int Xdimension;             /* number of X points, X direction in polarity (positive = ascending X) */
    int Ydimension;             /* number of Y points, Y direction in polarity (positive = ascending Y) */
    int MinX;               /* minimum X coord */
    int MinY;               /* minimum Y coord */
    int MaxX;               /* maximum X coord */
    int MaxY;               /* maximum Y coord */
    int NumPass;
    int NumFail;
    int NumRetest;
    const char *Comment;
    const char *DeviceName;
    const char *LotID;
    const char *WaferID;
    double TestYield;
    double NormalizedYield;
    ev_wfr_DisplayMode DisplayMode;

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
    boolean ForceUserDlog(unsigned32 filter_bits, boolean immediate);
    boolean DoUserDlog(unsigned32 filter_bits, boolean);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif


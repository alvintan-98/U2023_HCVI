#ifndef WAFER_DESCRIPTOR_HXX
#define WAFER_DESCRIPTOR_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

        Module: WaferDescriptor.hxx

        Created: Don Organ  April 21, 1994


 ***************************************************************************/

#include <symtab.hxx>
#include <EnvisionExternals.hxx>
#include <FlatArray.hxx>
#include <stage_dependencies.h>
#include <Multi_Int32.hxx>



 /* These following two enumerations should be publicly defined within EVO_WaferDescriptor below.
	However, the compiler said "NO" and wouldn't negotiate.  DVO 4/94 */

enum ev_wfr_Direction { Undefined_direction, Left, Right, Top, Bottom };
const char* Name( ev_wfr_Direction );

enum ev_wfr_Indicator { Undefined_indicator, Flat, Notch };
const char* Name ( ev_wfr_Indicator );

const char* Name ( ev_wfr_TestState );
const char* Name ( ev_wfr_DisplayMode );

class EVW_WaferPoint {
    public:
	EVW_WaferPoint ();
	~EVW_WaferPoint ();

	void SetCoord (int x, int y);
        void SetInfo (int SWBin, boolean P_F, int HWBin, unsigned SN,
                      ev_SiteNumber site, const char *bin_name = NULL);
        void SetRetestFlag (boolean flag);
	void Reset ();

	boolean CheckCoord (int x, int y) const;
	int GetXCoord () const;
	int GetYCoord () const;
	int GetSWBin () const;
	int GetHWBin () const;
	unsigned GetSerialN () const;
	ev_wfr_TestState GetState () const;
	ev_SiteNumber GetSite () const;
        const char *GetSWBinName() const;
        boolean GetRetestFlag () const;
  private:
        int XCoord;
	int YCoord;
	int SWBin;
	int HWBin;
        sm_chrptr SWBinName;
        unsigned SerialN;
	ev_wfr_TestState State;
	ev_SiteNumber Site;
        boolean RetestFlag;
};
inline boolean EVW_WaferPoint::CheckCoord (int x, int y) const	{ return boolean ((XCoord == x) && (YCoord == y)); };
inline int EVW_WaferPoint::GetXCoord () const			{ return XCoord; };
inline int EVW_WaferPoint::GetYCoord () const			{ return YCoord; };
inline int EVW_WaferPoint::GetSWBin () const			{ return SWBin; };
inline int EVW_WaferPoint::GetHWBin () const			{ return HWBin; };
inline unsigned EVW_WaferPoint::GetSerialN () const		{ return SerialN; };
inline ev_wfr_TestState EVW_WaferPoint::GetState () const	{ return State; };
inline ev_SiteNumber EVW_WaferPoint::GetSite () const		{ return Site; };
inline const char *EVW_WaferPoint::GetSWBinName() const         { return SWBinName.dref(); };
inline boolean EVW_WaferPoint::GetRetestFlag() const            { return RetestFlag; };


class EVO_WaferDescriptor : public BaseSymbol
{
    public:
        EVO_WaferDescriptor(const char* name = NULL);
        EVO_WaferDescriptor(const EVO_WaferDescriptor&);

        void                    SetSubstrateType(const char *type);  /* Will be "Wafer", "Strip", or "Tray" */
        const char *            GetSubstrateType() const;
        Expr*	GetDiamterExpr();
        boolean	CheckDiameterExpr() const;

        Expr*	GetDieXExpr();
        Expr*	GetDieYExpr();
        Expr*	GetNumXDieExpr();
        Expr*	GetNumYDieExpr();

        bool                    IsWaferSubstrate() const;   /* Will be true for wafer, false for Strip / Tray */
        void			Indicator(ev_wfr_Indicator);
        ev_wfr_Indicator        GetIndicator() { return Indicator_; };

        void                    SetOriginLocation(const char *location); /* Will be LowerLeft, UpperRight, LowerRight, UpperLeft, or Center */
        const char *            GetOriginLocation() const;

        unsigned	 	NumberOfDie() const;
        void		 	NumberOfDie(unsigned);

        void			Coord1stDie(int x,int y);
        int		 	XCoord1stDie() const;
        void		 	XCoord1stDie(int);
        int		 	YCoord1stDie() const;
        void		 	YCoord1stDie(int);

        void	 		Position1stDie(int x, int y);
        int	 		XPosition1stDie() const;
        void	 		XPosition1stDie(int);
        int	 		YPosition1stDie() const;
        void	 		YPosition1stDie(int);

        void			IncreasingDirection(ev_wfr_Direction x,ev_wfr_Direction y);
        ev_wfr_Direction	IncreasingXDirection() const;
        void			IncreasingXDirection(ev_wfr_Direction);
        ev_wfr_Direction	IncreasingYDirection() const;
        void			IncreasingYDirection(ev_wfr_Direction);
	void			Orientation(ev_wfr_Direction oo){ Orientation_ = oo; };
	ev_wfr_Direction	Orientation() const		{ return Orientation_; };

	void			ResetPoints ();
        void                    SetPoint (int SWBin, boolean P_F, int HWBin, unsigned SN,
                                          ev_SiteNumber site, const char *bin_name = NULL);
	int			GetNumPoints () const		{ return NumPoints; };
	int			GetNumTested () const		{ return NumTested; };
	EVW_WaferPoint *	GetPoints () const		{ return (EVW_WaferPoint *) Points.GetArray (); };
	ev_wfr_DisplayMode	GetDisplayMode () const;
	boolean			GetSiteControl () const;

        EVW_WaferPoint *	GetPoint ( int );  // returns a waferpoint (die) at a specific index
        EVW_WaferPoint *	GetRunPoint(ev_SiteNumber); // returns the last die ran or NULL for site
        ev_multi_int32          GetRunPoints();  // returns native indexes from the last test series
        void                    StuffRunPoint (int,int); // sets the last die index ran
    
    const char* SaveDestination  () const;
    void        SaveDestination  (const char*);

    Expr*     GetAutoSaveEnableExpr ();

#if PHASE_EXEC_LIB
	void			ProcessDatalog ();		/* execute datalog interface */
#endif
    protected:
        ~EVO_WaferDescriptor();

    private:
        EVO_WaferDescriptor& operator=(EVO_WaferDescriptor*);	/* Not implemented */

        void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;
	const char *Id__vtl() const;


        Expr                    SubstrateType_;                 /* String identifying substrate type: Wafer, Strip, or Tray currently */
        Expr                    NumXDie_, NumYDie_;             /* Used for Strip / Tray to identify rectangle in integer form */
        Expr                    OriginLocation_;		/* Used for Strip / Tray to identify origin: LowerLeft, UpperRight, LowerRight, UpperLeft, Center */
        Expr			Diameter_;			/* Wafer size (in inches or meters) */
        Expr			DieXLength_, DieYLength_;	/* Used for Wafer only, Die size (in inches or meters) */
        ev_wfr_Direction	Orientation_;			/* Where is the "flat"?  */
        ev_wfr_Indicator	Indicator_;			/* Usually a "flat" */
        unsigned	 	NumberOfDie_;			/* Maximum number of possible good die */
        int		 	XCoord1stDie_, YCoord1stDie_;	/* In user's coordinate system */
        int	 		XPosition1stDie_, YPosition1stDie_;	/* In unison's coordinate system */
        ev_wfr_Direction	IncreasingXDirection_;		/* In users view (either Left or Right) */
        ev_wfr_Direction	IncreasingYDirection_;		/* In users view (either Top or Bottom) */
	LoadboardPtr		DieDescriptor_;			/* Optional adapterboard that describes
									the die's bond-out. */
	int			NumPoints;			/* number of points in Points array */
	int			NumTested;			/* number tested on this die */
	FlatArray		Points;				/* array of information to be cached */
	ev_wfr_DisplayMode	DisplayMode;			/* controls what data is displayed at points */
	boolean			SiteSensitive;			/* If TRUE, per site displays will also be done */
        boolean                 IsWafer;                        /* TRUE for Wafer, False for Strip and Tray */

	// defined this here from WaferDescriptor.cxx for gcc port -Brune 4/2004
	const SharedString * GetSharedString (const char *string);

        ev_multi_int32 RanPointIndex; // last die indexes tested 102168

        sm_chrptr SaveDestination_;
        Expr AutoSaveEnable_;

};		/* EVO_WaferDescriptor */


#endif




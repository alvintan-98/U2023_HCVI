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

#include <list>
#include <vector>
#include "UnisonVars.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Analog/calibration bus connection data and services.
    @ingroup Drivers */

/// The UTL namespace
namespace UTL
{

/// Analog and calibration bus lines
enum UTL_ABUS_LINE
{
    UTL_ABUS_DISCONNECTED =     0,  /// Default value for initialization
    UTL_CALBUS_HF =    0x00000001,  /// Calibration bus high force line
    UTL_CALBUS_HS =    0x00000002,  /// Calibration bus high sense line
    UTL_CALBUS_LF =    0x00000004,  /// Calibration bus low force line    
    UTL_CALBUS_LS =    0x00000008,  /// Calibration bus low sense line    
    UTL_CALBUS_I  =    0x00000010,  /// Calibration bus current measure line  
    UTL_CALBUS_GUARD = 0x00000020,  /// Calibration bus guard line
    UTL_ABUS_1 =       0x00000040,  /// Analog bus line 1     
    UTL_ABUS_2 =       0x00000080,  /// Analog bus line 2    
    UTL_ABUS_3 =       0x00000100,  /// Analog bus line 3    
    UTL_ABUS_4 =       0x00000200,  /// Analog bus line 14    
    UTL_ABUS_LOCAL =   0x00000400,  /// Digital local bus  (connection ID = slot used)
    UTL_CAL_LF_ANA1 =  0x00000800,  /// K8
    UTL_CAL_LS_ANA2 =  0x00001000,  /// K9
    UTL_CAL_HF_ANA1 =  0x00002000,  /// K10
    UTL_CAL_HS_ANA2 =  0x00004000,  /// K11
    UTL_CAL_HF_ANA3 =  0x00008000,  /// K12
    UTL_CAL_HS_ANA4 =  0x00010000,  /// K13
    UTL_ABUS_MAX_LINE= 0x00010000  
};

// Define some common combinations

/// Analog bus lines 1 and 2
#define UTL_ABUS_12    (UTL_ABUS_1 | UTL_ABUS_2)

/// Analog bus lines 3 and 4
#define UTL_ABUS_34    (UTL_ABUS_3 | UTL_ABUS_4)

/// Analog bus lines 1 through 4
#define UTL_ANY_ABUS   (UTL_ABUS_1 | UTL_ABUS_2 | UTL_ABUS_3 | UTL_ABUS_4)

/// All calibration bus lines
#define UTL_ANY_CALBUS (UTL_CALBUS_HF | UTL_CALBUS_HS | UTL_CALBUS_LF | UTL_CALBUS_LS | UTL_CALBUS_I | UTL_CALBUS_GUARD )

/// All calibration bus lines
#define UTL_ANY_CALBUS_TO_ANA (UTL_CALBUS_HF | UTL_CALBUS_HS | UTL_CALBUS_LF | UTL_CALBUS_LS  )

/// All calibration bus lines
#define UTL_ANY_ANA_TO_CALBUS (UTL_CAL_LF_ANA1 | UTL_CAL_LS_ANA2 | UTL_CAL_HF_ANA1 | UTL_CAL_HS_ANA2 | UTL_CAL_HF_ANA3 | UTL_CAL_HS_ANA4 )


/// Analog/calibration bus IDs.
/** There can be one system level analog bus that is connectable to the cage
    analog buses. */
enum UTL_SYS_BUS
{
	/// System analog/calibration bus
    UTL_SYS_BUS_SYSTEM_ABUS,

	/// Analog/calibration bus in cage 0
	UTL_SYS_BUS_CAGE0_ABUS,

	/// Analog/calibration bus in cage 1
	UTL_SYS_BUS_CAGE1_ABUS,

	/// Analog/calibration bus in cage 2
	UTL_SYS_BUS_CAGE2_ABUS,

	/// Analog/calibration bus in cage 3
	UTL_SYS_BUS_CAGE3_ABUS,

	/// Analog/calibration bus in cage 4
	UTL_SYS_BUS_CAGE4_ABUS,

	UTL_SYS_BUS_NUM
};


/// Pin-to-pin connection data
/** This object stores the connection information as passed to the 
    SYS.Connect user API plus other information pertaining to the connection path. */
class UTL_SYS_CONNECTION
{
	PinML Pins1, Pins2;
	SYSConnectPathS Path1, Path2;
	SYSConnectModeS Mode1, Mode2;
	UnsignedM1D ConnectionID1, ConnectionID2;
	UnsignedM1D ConnectionPoints1, ConnectionPoints2;
	Sites ActiveSites;
	BoolS CpmuConnection;
	PinML RefPins1, RefPins2;
public:
	/// Constructor
    /** Takes to sets of pins, paths (e.g. instrument, DUT), modes 
        (e.g. local, remote, single-ended, differential, etc.), 
        connection IDs (optained from the physical drivers to indicate the connection
        points), connection points (ABUS1, ABUS2, ..., CAL HF, etc. bitwise
        combinations of the UTL_ABUS_LINE enumerated values)
        plus the active sites and a flag indicating if this connection is
        produced by the CPMU driver instead of directly by the user. */
	UTL_SYS_CONNECTION(const PinML &pins1, const PinML &pins2,
                           const SYSConnectPathS &path1, const SYSConnectPathS &path2,
                           const SYSConnectModeS &mode1, const SYSConnectModeS &mode2,
                           const UnsignedM1D &connection_id1, const UnsignedM1D &connection_id2,
                           const UnsignedM1D &connection_points1, const UnsignedM1D &connection_points2,
                           const Sites &sites, const BoolS &cpmu_connection) :
            Pins1(pins1), Pins2(pins2), Path1(path1), Path2(path2), Mode1(mode1), Mode2(mode2),
            ConnectionID1(connection_id1), ConnectionID2(connection_id2), 
            ConnectionPoints1(connection_points1), ConnectionPoints2(connection_points2),
            ActiveSites(sites), CpmuConnection(cpmu_connection), RefPins1(UTL_VOID), RefPins2(UTL_VOID)
	{}

	UTL_SYS_CONNECTION(const PinML &pins1, const PinML &pins2,
                           const SYSConnectPathS &path1, const SYSConnectPathS &path2,
                           const SYSConnectModeS &mode1, const SYSConnectModeS &mode2,
                           const UnsignedM1D &connection_id1, const UnsignedM1D &connection_id2,
                           const UnsignedM1D &connection_points1, const UnsignedM1D &connection_points2,
                           const Sites &sites, const BoolS &cpmu_connection, const PinML &refPins1, const PinML &refPins2) :
            Pins1(pins1), Pins2(pins2), Path1(path1), Path2(path2), Mode1(mode1), Mode2(mode2),
            ConnectionID1(connection_id1), ConnectionID2(connection_id2), 
            ConnectionPoints1(connection_points1), ConnectionPoints2(connection_points2),
            ActiveSites(sites), CpmuConnection(cpmu_connection), RefPins1(refPins1), RefPins2(refPins2)
	{}

    /// Copy constructor
	UTL_SYS_CONNECTION(const UTL_SYS_CONNECTION &other) :
            Pins1(other.Pins1), Pins2(other.Pins2), Path1(other.Path1), Path2(other.Path2),
            Mode1(other.Mode1), Mode2(other.Mode2), ConnectionID1(other.ConnectionID1),
            ConnectionID2(other.ConnectionID2), ConnectionPoints1(other.ConnectionPoints1),
            ConnectionPoints2(other.ConnectionPoints2), ActiveSites(other.ActiveSites),
            CpmuConnection(other.CpmuConnection), RefPins1(other.RefPins1), RefPins2(other.RefPins2)
	{}

    /// Operator equal 
	UTL_SYS_CONNECTION &operator=(const UTL_SYS_CONNECTION &other)
	{
		Pins1 = other.Pins1;
		Pins2 = other.Pins2;
		Path1 = other.Path1;
		Path2 = other.Path2;
		Mode1 = other.Mode1;
		Mode2 = other.Mode2;
		ConnectionID1 = other.ConnectionID1;
		ConnectionID2 = other.ConnectionID2;
		ConnectionPoints1 = other.ConnectionPoints1;
		ConnectionPoints2 = other.ConnectionPoints2;
		ActiveSites = other.ActiveSites;
		CpmuConnection = other.CpmuConnection;
		RefPins1 = other.RefPins1;
		RefPins2 = other.RefPins2;
		return *this;
	}

    /// Returns the first group of pins in the connection.
	const PinML &GetPin1() const { return Pins1; }

    /// Returns the second group of pins in the connection.
	const PinML &GetPin2() const { return Pins2; }

    /// Returns the ref pins in the connection.
	const PinML &GetRefPin1() const { return RefPins1; }

    /// Returns the ref pins in the connection.
	const PinML &GetRefPin2() const { return RefPins2; }

    /// Returns the path for the first group of pins in the connection.
	const SYSConnectPathS &GetPath1() const { return Path1; }

    /// Returns the path for the second group of pins in the connection.
	const SYSConnectPathS &GetPath2() const { return Path2; }

    /// Returns the mode for the first group of pins in the connection.
	const SYSConnectModeS &GetMode1() const { return Mode1; }

    /// Returns the mode for the second group of pins in the connection.
	const SYSConnectModeS &GetMode2() const { return Mode2; }

    /// Returns the connection ID for the first group of pins in the connection.
	const UnsignedM1D &GetConnectionID1() const { return ConnectionID1; }

    /// Returns the connection ID for the second group of pins in the connection.
	const UnsignedM1D &GetConnectionID2() const { return ConnectionID2; }

    /// Returns the connection points for the first group of pins in the connection.
    /** This is a bitwise combination of the UTL_ABUS_LINE enumerations. */
	const UnsignedM1D &GetConnectionPoints1() const { return ConnectionPoints1; }

    /// Returns the connection points for the second group of pins in the connection.
    /** This is a bitwise combination of the UTL_ABUS_LINE enumerations. */
	const UnsignedM1D &GetConnectionPoints2() const { return ConnectionPoints2; }

    /// Returns the active sites at the time the connection was made.
	const Sites &GetActiveSites() const { return ActiveSites; }

    /// Returns the flag indicating if the connection was made by the CPMU driver as oppose dto the user.
	const BoolS &GetCpmuConnection() const { return CpmuConnection; }

    /// Sets the Mode 
	void SetMode1(const SYSConnectModeS mode) { Mode1 = mode; }
	void SetMode2(const SYSConnectModeS mode) { Mode2 = mode; }

};

/// The connection manager singleton keeps track of the pin-to-pin connections.
/** Such connections can be produced by the user through the SYS.Connect statement
    or internally by CPMU drivers. These connections are established over
    the analog or calibration buses. The system driver queries the physical
    drivers of the two pin groups for the possible system lines they can use.
    They reply back with a list of connections and an ID for each of them. 
    The system driver allocates such a path where the two parties can meet.
    Then it calls the drivers to connect to the paths with the corresponding IDs.
    The system driver may need to take care of inter-cage connections as 
    applicable to the tester infrastructure. Once the connection is made, the
    related information is stored into an object of the UTL_SYS_CONNECTION type by
    the connection manager. It's used for the following purposes: 1) to know 
    what system analog/cal bus resources are available, 2) to know what 
    connection IDs need to be addressed at disconnect time, and 3) for GDT purposes.*/
class UTL_SYS_CONNECTION_MANAGER
{
	std::list<UTL_SYS_CONNECTION> Connections;
	std::vector<unsigned> ABUSUsage;
	static UTL_SYS_CONNECTION_MANAGER *m_instance;

	UTL_SYS_CONNECTION_MANAGER()
	{
		for (int id = 0; id < UTL_SYS_BUS_NUM; ++id)
			ABUSUsage.push_back(0);
	}
public:

    /// Returns a pointer to the singleton.
	static UTL_SYS_CONNECTION_MANAGER *GetInstance();

    /// Destructor
	~UTL_SYS_CONNECTION_MANAGER();

	/// Adds a connection.
    /** Takes to sets of pins, paths (e.g. instrument, DUT), modes 
        (e.g. local, remote, single-ended, differential, etc.), 
        connection IDs (optained from the physical drivers to indicate the connection
        points), connection points (ABUS1, ABUS2, ..., CAL HF, etc. bitwise
        combinations of the UTL_ABUS_LINE enumerated values)
        plus the active sites and a flag indicating if this connection is
        produced by the CPMU driver instead of directly by the user. */
	void AddConnection(const PinML &pins1, const PinML &pins2, const SYSConnectPathS &path1, const SYSConnectPathS &path2,
		const SYSConnectModeS &mode1, const SYSConnectModeS &mode2, const UnsignedM1D &connection_id1,
		const UnsignedM1D &connection_id2, const UnsignedM1D &connection_points1,
        const UnsignedM1D &connection_points2, const Sites &active_sites, const BoolS cpmu_connection, const PinML &refPin1 = UTL_VOID, const PinML &refPin2 = UTL_VOID);

        // Tests for an existing connection
        bool IsConnected(const PinML &Pins1, const PinML &Pins2, 
                         const SYSConnectPathS &path1, const SYSConnectPathS &path2, 
                         const SYSConnectModeS &mode1, const SYSConnectModeS &mode2);
        
	/// Returns the number of active connections.
	int GetConnectionNum();

	/// Returns the number of connections a PinML has active.
	int GetPinConnectionNum(const PinML &Pins);


	/// Searches the vector for a Pin and returns the other pin in the
	/// connection. If mode is not UTL_VOID, it sets the matching pin's mode
	/// to that value.  It searches in reverse so the most recent connection is
	/// returned.
        PinML GetDMMConnectionPin(const PinML &Pins, const SYSConnectModeS mode = UTL_VOID);


	/// Returns the number of connections using a specified slot.
        /// A slot is the ConnectionID when the ConnectionPoints contains UTL_ABUS_LOCAL
	int GetSlotConnectionNum(const int slot);

	/// Returns the connect state of a PinML, i.e. if it has an active analog/cal bus connection.
	ConnectStateM1D GetConnectState(const PinML &Pins);

        /// Returns a reference to a connection by index.
	const UTL_SYS_CONNECTION &GetConnection(int index);


	/// Deletes a connection that matches Pins1 and Pins2 in forward or reverse order.
	void DeleteConnection(const PinML &Pins1, const PinML &Pins2);

	/// Deletes a connection identified by index.
	void DeleteConnection(int index);

	/// Deletes all connections and clears the analog/cal bus resource all usage.
	void ClearConnections();

	/// Dumps the contents of the connection indicated by index. -1 dumps all connections.
	void DumpConnection(int index);


	/// Sets the bus usage information that indicates which lines in which cages are in use. 
    /** The usage is a bitwise combination of the UTL_ABUS_LINE enumeration. */
	void SetBusUsage(UTL_SYS_BUS bus_id, unsigned usage);

	/// Adds bus usage information that indicates which lines in which cages are in use. 
    /** The usage is a bitwise combination of the UTL_ABUS_LINE enumeration. */
	void AddBusUsage(UTL_SYS_BUS bus_id, unsigned usage);

	/// Removes bus usage information that indicates which lines in which cages are in use. 
    /** The usage is a bitwise combination of the UTL_ABUS_LINE enumeration. */
	void RemoveBusUsage(UTL_SYS_BUS bus_id, unsigned usage);
    
    /// Returns the usage of the lines for the given analog/cal bus.
	unsigned GetBusUsage(UTL_SYS_BUS bus_id);
};

} // namespace UTL


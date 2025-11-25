#ifndef  _CSC_DATALOG_MAP_CONFIGURATION_RECORD_H_

#include <map>
#include <string>
#include "CSCDatalogRecord.h"
#include <time.h>

namespace CSC {
namespace Datalog {

class MapConfigurationRecord : public Record
/// The map configuration record contains information about the maps. One
/// record is created at lot start if map testing.  The record can be modified
/// in the \p user_lot_start() callback.  Any changes made in
/// \p user_lot_start() will appear in the final datalog.
{
public:
	MapConfigurationRecord()
	  : Record(MapConfiguration, Record::MapConfigurationName),
		m_size(MissingDouble),
		m_dieHeight(MissingDouble),
		m_dieWidth(MissingDouble),
		m_units(NoMapUnits),
		m_orientation(NoMapOrientation),
		m_centerX(MissingLong),
		m_centerY(MissingLong),
		m_positiveX(NoMapOrientation),
		m_positiveY(NoMapOrientation) {}
	MapConfigurationRecord(const MapConfigurationRecord& source)
	  : Record(source) {
		copyData(source);
	}
	virtual ~MapConfigurationRecord() {}

	MapConfigurationRecord& operator=(const MapConfigurationRecord& source) {
		if (this != &source) {
			Record::operator=(source);
			copyData(source);
		}
		return *this;
	}

	/// \brief Set map size.
	///
	/// Set the size of the map. Set the size to CSC::Datalog::MissingDouble
	/// for no map size.
	void setSize(double size) { m_size = size; }

	/// \brief Get map size.
	///
	/// Returns the size of the map. CSC::Datalog::MissingDouble is returned
	/// if this value has not been set.
	double getSize() const { return m_size; }

	/// \brief Set die height.
	///
	/// Set the height of a die. Set the height to CSC::Datalog::MissingDouble
	/// for no die height.
	void setDieHeight(double height) { m_dieHeight = height; }

	/// \brief Get die height.
	///
	/// Returns the height of a die. CSC::Datalog::MissingDouble is returned
	/// if this value has not been set.
	double getDieHeight() const { return m_dieHeight; }

	/// \brief Set die width.
	///
	/// Set the width of a die. Set the width to CSC::Datalog::MissingDouble
	/// for no die width.
	void setDieWidth(double width) { m_dieWidth = width; }

	/// \brief Get die width.
	///
	/// Returns the width of a die. CSC::Datalog::MissingDouble is returned
	/// if this value has not been set.
	double getDieWidth() const { return m_dieWidth; }

	/// \brief Set map units.
	///
	/// Set the units of the map size, die height and width. Set the units to
	/// CSC::Datalog::NoUnits for no map units. 
	void setUnits(MapUnits units) { m_units = units; }

	/// \brief Get map units.
	///
	/// Returns the units of the map size, die height and width.
	/// CSC::Datalog::NoMapUnits is returned if this value has not been set.
	MapUnits getUnits() const { return m_units; }

	/// \brief Set map orientation.
	///
	/// Set the orientation of the map. Set the orientation to
	/// CSC::Datalog::NoMapOrientation for no map orientation.
	void setOrientation(MapOrientation orientation) {
		m_orientation = orientation;
	}

	/// \brief Get map orientation.
	///
	/// Returns the orientation of the map. CSC::Datalog::NoMapOrientation
	/// is returned if this value has not been set. 
	MapOrientation getOrientation() const { return m_orientation; }

	/// \brief Set center X coordinate.
	///
	/// Set the X coordinate of the center die on the map. Set the value to
	/// CSC::Datalog::MissingLong for no X coordinate.
	void setCenterX(signed int center) { m_centerX = center; }

	/// \brief Get center X coordinate.
	///
	/// Returns the X coordinate of the center die on the map.
	/// CSC::Datalog::MissingLong is returned if this value has not been set.
	signed int getCenterX() const { return m_centerX; }

	/// \brief Set center Y coordinate
	///
	/// Set the Y coordinate of the center die on the map.  Set the value to
	/// CSC::Datalog::MissingLong for no Y coordinate.
	void setCenterY(signed int center) { m_centerY = center; }

	/// \brief Get center Y coordinate
	///
	/// Returns the Y coordinate of the center die on the map.
	/// CSC::Datalog::MissingLong is returned if this value has not been set.
	signed int getCenterY() const { return m_centerY; }

	/// \brief Set positive X direction.
	///
	/// Set the positive X direction of the map. Set the value to
	/// CSC::Datalog::MoMapOrientation for no positive X direction.
	void setPositiveX(MapOrientation positive) {
		if (positive == NoMapOrientation || positive == Left ||
		  positive == Right) {
			m_positiveX = positive;
		}
	}

	/// \brief Get positive X direction.
	///
	/// Returns the positive X direction of the map.
	/// CSC::Datalog::NoMapOrientation is returned if this value has not
	/// been set.
	MapOrientation getPositiveX() const { return m_positiveX; }

	/// \brief Set positive Y direction.
	///
	/// Set the positive Y direction of the map. Set the value to
	/// CSC::Datalog::MoMapOrientation for no positive Y direction. 
	void setPositiveY(MapOrientation positive) {
		if (positive == NoMapOrientation || positive == Up ||
		  positive == Down) {
			m_positiveY = positive;
		}
	}

	/// \brief Get positive Y direction.
	///
	/// Returns the positive Y direction of the map.
	/// CSC::Datalog::NoMapOrientation is returned if this value has not been
	/// set.
	MapOrientation getPositiveY() const { return m_positiveY; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual void *toXML(void *DOMdoc) const;
	virtual void fromXML(void *rootNode);
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	void copyData(const MapConfigurationRecord& source);
	virtual void marshal(void *DOMdoc, void *rootNode) const;
	virtual void unmarshal(void *rootNode);

	double m_size;
	double m_dieHeight;
	double m_dieWidth;
	MapUnits m_units;
	MapOrientation m_orientation;
	signed int m_centerX;
	signed int m_centerY;
	MapOrientation m_positiveX;
	MapOrientation m_positiveY;

	static std::map<std::string,unsigned int>m_tagMap;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

} // namespace Datalog
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_DATALOG_MAP_CONFIGURATION_RECORD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_DATALOG_MAP_CONFIGURATION_RECORD_H_

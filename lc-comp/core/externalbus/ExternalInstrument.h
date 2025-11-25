#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief ExternalInstrument
    @ingroup ExternalBus */
#include <string>
namespace LTXC {
    namespace ExtItf {
        class BusInstanceController;
        class BusAccess;
        class DataAccess;
        class BusInfo;
        class InstrumentIdQuery;
        /** ExternalInstrument is used to access and change configuration
            options for one device connected to an interface (through the BusAccess).
            Also used for input/output operations for the same device (through DataAccess).*/
        class ExternalInstrument {
        public:
            /** Constructs an ExternalInstrument tied to the BusAccess and DataAccess passed in */
            ExternalInstrument( const InstrumentIdQuery &instrId
                              , const std::string &instrumentName
                              , const std::string &instanceName
                              , int instanceNum
                              , const BusInstanceController &busInstance
                              , DataAccess &dataAccess
                              , BusAccess &busAccess
                              , const std::string &response = "");
            virtual ~ExternalInstrument();
            /** Access to this instrument's data access for reads, writes, etc. */
            DataAccess &getDataAccess() const { return _dataAccess; }
            /** Access to this instrument's bus access for configuration changes. */
            BusAccess &getBusAccess() const { return _busAccess; }
            /** Returns a reference to the InstrumentIdQuery to which this instrument responded. */
            virtual const InstrumentIdQuery &getInstrumentIdQuery() const { return _id; }
            /** Instrument specific name to identify this instrument. */
            const std::string& name() const { return _name; }
            /** Unique name of BusInstanceController that created this instrument. */
            const std::string& getInstanceName() const { return _instanceName; }
            /** Unique ID number for the BusInstanceController that created this instrument. */
            const int getInstanceNum() { return _instanceNum; }
            /** Returns true if this is a valid instrument (otherwise it is the null instrument). */
            virtual bool isValid() const { return _instanceNum != -1; }
            /** Returns a reference to the single null instrument. */
            static ExternalInstrument &getNullExtInstr();
            /** Returns the response to the ID query received at probe time when this instrument was found. */
            const std::string &getResponse() const { return _response; }
            /** Returns true if a response was received when this instrument was probed for. */
            bool gotResponse() const { return !_response.empty(); }

        protected:
            /** Returns the InstrumentIdQuery passed in when this instrument was constructed. */
            const InstrumentIdQuery &getId() { return _id; }
            /** Instrument-unique name for ID purposes. */
            const std::string _name;
            /** Name of the BusInstanceController that created this instrument. */
            const std::string _instanceName;
            /** Instance number of the the BusInstanceController that created this instrument. */
            const int _instanceNum;
            /** Reference to the BusInstanceController that created this instrument. */
            const BusInstanceController &_busInstance;
            /** Reference to the DataAccess created for use with this instrument. */
            DataAccess &_dataAccess;
            /** Reference to the BusAccess created for use with this instrument. */
            BusAccess &_busAccess;

        private:
            /** The InstrumentIdQuery passed in when this instrument was constructed. */
            const InstrumentIdQuery &_id;
            /** The BusInstanceController that created this instrument. */
            const BusInstanceController &getBusInstanceController() { return _busInstance; }
            /** Response to ID query received when this instrument was created. */
            const std::string _response;
            /** ExternalInstrument has no assignment operator. */
            ExternalInstrument& operator=(const ExternalInstrument &) = delete;
            /** ExternalInstrument has no copy constructor. */
            ExternalInstrument (const ExternalInstrument &) = delete;            
        };
    }
}

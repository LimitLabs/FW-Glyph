#ifndef _COMMS_SNESBACKEND_HPP
#define _COMMS_SNESBACKEND_HPP

#include "core/CommunicationBackend.hpp"

#include <SnesConsole.hpp>

class SnesBackend : public CommunicationBackend {
  public:
    SnesBackend(
        InputState &inputs,
        InputSource **input_sources,
        size_t input_source_count,
        uint data_pin,
        uint clock_pin,
        uint latch_pin
    );
    CommunicationBackendId BackendId();
    void SendReport();
    void waitForClock();
  private:
    uint _data_pin;
    uint _clock_pin;
    uint _latch_pin;
};

// PIO implementation, sometimes off by a clock pulse leading to incorrect inputs.
// Until this is resolved, falling back to brute forced comms protocol.

// class SnesBackend : public CommunicationBackend {
//   public:
//     SnesBackend(
//         InputState &inputs,
//         InputSource **input_sources,
//         size_t input_source_count,
//         uint data_pin,
//         uint clock_pin,
//         uint latch_pin,
//         PIO pio = pio0,
//         int sm = -1,
//         int offset = -1
//     );
//     CommunicationBackendId BackendId();
//     void SendReport();
//     int GetOffset();

//   private:
//     SnesConsole _snes;
//     snes_report_t _report;
// };

#endif
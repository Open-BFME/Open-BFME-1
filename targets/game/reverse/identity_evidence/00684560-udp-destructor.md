# UDP destructor at 0x00684560

The 75-byte body previously called `??1UDPDrain@@QAE@XZ` belongs to
`??1UDP@@QAE@XZ`. Its boundary and instructions are unchanged.

## BFME 1

* `Transport::init` at 0x00684200 constructs the socket via ILT 0x0001FFFA
  to `UDP::UDP` at 0x00684530 and uses `UDP::Bind` via 0x00047FA0.
  It destroys the socket on replacement and on bind failure via ILT
  0x00006591 to 0x00684560 before operator delete at 0x00881EB0.
  `Transport::reset` at 0x00683450 uses the same destruction and delete pair.
* The UDP constructor stores the invalid socket at offset zero. The destructor
  compares that field to -1, shuts down both directions, drains pending packets
  into a 1024-byte buffer until recvfrom returns a nonpositive count and closes
  the socket. The previous 14-byte close-only definition in `udp.cpp` omitted
  the drain and tested zero instead.
* Defining the existing body in `UDPDrainDestructor.cpp` with the same
  `GameNetwork/udp.h` declaration as `udp.cpp` reproduces all 75 bytes
  and the same three WSOCK32 relocations. No other
  BFME 1 source refers to the synthetic UDPDrain class.

## Donor check

Open-BFME-2 e2e99959 `Code/GameEngine/Source/GameNetwork/udp.cpp` and
BFME2-Rebuild 79181872 `src/Code/GameEngine/Source/GameNetwork/udp.cpp`
both put this drain in UDP::~UDP. The Open-BFME-2 ledger records 69 bytes
at 0x00594918. Its placement and compiler settings do not transfer.
Both donors also use ComputeCRC in Transport. BFME 1's receive and send
calls reach its own BFMEComputeCRC via ILT 0x0000A984 to 0x00065250.
The WWLib CRC_Memory routine at 0x009E19C0 uses a different algorithm.

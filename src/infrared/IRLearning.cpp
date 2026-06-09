#include "IRManager.h"
#include "IRRemoteTypes.h"

void IRManager::captureReceivedSignal(IRCommand &cmd)
{
    IRData &d = IrReceiver.decodedIRData;

    cmd.protocol = (uint8_t)d.protocol;
    cmd.address  = d.address;
    cmd.command  = d.command;
    cmd.value    = d.decodedRawData;
    cmd.bits     = d.numberOfBits;

    if (d.rawlen <= 1)
    {
        cmd.rawLen = 0;
        return;
    }

    uint16_t available = d.rawlen - 1;
    cmd.rawLen = (available > 256) ? 256 : available;
    for (uint16_t i = 0; i < cmd.rawLen; i++)
    {
        uint32_t us = (uint32_t)IrReceiver.irparams.rawbuf[i + 1] * MICROS_PER_TICK;
        cmd.rawData[i] = (us > 65535) ? 65535 : (uint16_t)us;
    }
}

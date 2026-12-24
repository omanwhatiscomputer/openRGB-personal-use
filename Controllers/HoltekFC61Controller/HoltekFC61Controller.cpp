/*---------------------------------------------------------*\
| HoltekFC61Controller.cpp                              |
|                                                           |
|  Driver for Redragon Predator M612 mouse                   |
|                                                           |
|  SPDX-License-Identifier: GPL-2.0-or-later                 |
\*---------------------------------------------------------*/

#include <cstring>
#include <thread>
#include <chrono>
#include "HoltekFC61Controller.h"
#include "StringUtils.h"
#include "LogManager.h"

/*---------------------------------------------------------*\
| Frame timing                                               |
|                                                            |
|  The reference driver (Berny23/openmouse-mouse-protocol)  |
|  uses 30 ms between feature reports.  RDCfg gaps are       |
|  8-18 ms.  35 ms is safely above both.                     |
\*---------------------------------------------------------*/
static constexpr int FRAME_DELAY_MS = 35;

HoltekFC61Controller::HoltekFC61Controller(hid_device* dev_handle, const char* path)
{
    dev      = dev_handle;
    location = path;
    name     = "Redragon Predator M612";
}

HoltekFC61Controller::~HoltekFC61Controller()
{
    hid_close(dev);
}

std::string HoltekFC61Controller::GetNameString()
{
    return(name);
}

std::string HoltekFC61Controller::GetLocationString()
{
    return("HID: " + location);
}

std::string HoltekFC61Controller::GetSerialString()
{
    wchar_t serial_string[128];
    int     ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

/*---------------------------------------------------------*\
| EncodeSpeed                                              |
|                                                            |
|  Wire byte = 9 - UI speed (same as the reference driver:  |
|  block[5] = SPEEDS.length + 1 - speed).  UI 8 (fastest)  |
|  maps to wire 1; UI 1 (slowest) maps to wire 8.           |
\*---------------------------------------------------------*/
unsigned char HoltekFC61Controller::EncodeSpeed(unsigned int speed)
{
    if(speed < 1) speed = 1;
    if(speed > 8) speed = 8;
    return(9 - (unsigned char)speed);
}

/*---------------------------------------------------------*\
| DecodeSpeed                                              |
|                                                            |
|  Inverse of EncodeSpeed: wire byte back to UI speed.       |
|  Values outside 1-8 (e.g. an unused block) fall back to    |
|  the nearest end.                                          |
\*---------------------------------------------------------*/
unsigned int HoltekFC61Controller::DecodeSpeed(unsigned char wire)
{
    if(wire < 1) return(8);
    if(wire > 8) return(1);
    return(9 - (unsigned int)wire);
}

/*---------------------------------------------------------*\
| SendFrame                                                  |
|                                                            |
|  Sends a 16-byte feature report.  The first byte is the    |
|  report ID (0x02), the remaining 15 bytes are the payload. |
\*---------------------------------------------------------*/
bool HoltekFC61Controller::SendFrame(const unsigned char* frame)
{
    unsigned char buf[REPORT_LEN];
    int           ret;

    memcpy(buf, frame, REPORT_LEN);
    ret = hid_send_feature_report(dev, buf, REPORT_LEN);
    std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_DELAY_MS));

    return(ret == REPORT_LEN);
}

/*---------------------------------------------------------*\
| OpenSession / CloseSession                                 |
|                                                            |
|  The vendor bracket: F5 00 opens, F5 01 closes.            |
|  A session left open hangs the interface until replug.     |
\*---------------------------------------------------------*/
void HoltekFC61Controller::OpenSession()
{
    unsigned char frame[REPORT_LEN] = {};
    frame[0] = 0x02;
    frame[1] = 0xF5;
    frame[2] = 0x00;
    SendFrame(frame);
}

void HoltekFC61Controller::CloseSession()
{
    unsigned char frame[REPORT_LEN] = {};
    frame[0] = 0x02;
    frame[1] = 0xF5;
    frame[2] = 0x01;
    SendFrame(frame);
}

/*---------------------------------------------------------*\
| CommitAll                                                  |
|                                                            |
|  Sends all 5 commit codes in order: 04 01 02 08 10.        |
|  Each reloads one area (profile, DPI, lighting, polling).  |
\*---------------------------------------------------------*/
void HoltekFC61Controller::CommitAll()
{
    for(unsigned char code : COMMIT_CODES)
    {
        unsigned char frame[REPORT_LEN] = {};
        frame[0] = 0x02;
        frame[1] = 0xF1;
        frame[2] = 0x02;
        frame[3] = code;
        SendFrame(frame);
    }
}

/*---------------------------------------------------------*\
| WriteMemory                                                |
|                                                            |
|  Writes up to 8 bytes to a memory address using the        |
|  F3 command.  Must be called inside a session bracket.     |
|                                                            |
|  Frame: [02 F3 addrLo addrHi len 00 00 00 data...]        |
\*---------------------------------------------------------*/
bool HoltekFC61Controller::WriteMemory(unsigned int address, const unsigned char* data, unsigned int length)
{
    if(length > 8)
    {
        return(false);
    }

    unsigned char frame[REPORT_LEN] = {};
    frame[0] = 0x02;
    frame[1] = 0xF3;
    frame[2] = address & 0xFF;
    frame[3] = (address >> 8) & 0xFF;
    frame[4] = length;
    /* bytes 5-7 are zero */
    memcpy(frame + 8, data, length);

    return(SendFrame(frame));
}

/*---------------------------------------------------------*\
| ReadMemory                                                 |
|                                                            |
|  Reads up to 8 bytes from a memory address.                |
|  Sends the F2 read command, then GET_FEATURE to retrieve   |
|  the answer.                                               |
|                                                            |
|  Read frame:  [02 F2 addrLo addrHi len 00 00 00 ...]       |
|  Answer:      [02 08 addrLo 32+addrHi len 00 FA FA data]   |
|                                                            |
|  Reads work with or without the F5 bracket, so this can    |
|  be used both for status polling and inside a session.     |
\*---------------------------------------------------------*/
bool HoltekFC61Controller::ReadMemory(unsigned int address, unsigned char* data, unsigned int length)
{
    if(length > 8 || length < 1)
    {
        return(false);
    }

    /* Send the read command */
    unsigned char frame[REPORT_LEN] = {};
    frame[0] = 0x02;
    frame[1] = 0xF2;
    frame[2] = address & 0xFF;
    frame[3] = (address >> 8) & 0xFF;
    frame[4] = length;
    SendFrame(frame);

    /* Retrieve the answer via GET_FEATURE */
    unsigned char answer[REPORT_LEN] = {};
    answer[0] = REPORT_ID;
    int ret = hid_get_feature_report(dev, answer, REPORT_LEN);

    if(ret < 0)
    {
        return(false);
    }

    /* Validate: 02 08 addrLo (0x32+addrHi) len 00 FA FA data... */
    if(answer[0] != 0x02 || answer[1] != 0x08)
    {
        return(false);
    }

    if(answer[2] != (address & 0xFF))
    {
        return(false);
    }

    /* answer[3] should be 0x32 + (address >> 8) */
    unsigned char expected_base = 0x32 + ((address >> 8) & 0xFF);
    if(answer[3] != expected_base)
    {
        return(false);
    }

    if(answer[4] != length)
    {
        return(false);
    }

    if(answer[5] != 0x00 || answer[6] != 0xFA || answer[7] != 0xFA)
    {
        return(false);
    }

    /* Copy the data bytes (starting at offset 8) */
    memcpy(data, answer + 8, length);

    return(true);
}

/*---------------------------------------------------------*\
| ApplyEffect                                                |
|                                                            |
|  Read-modify-write approach, matching the reference        |
|  driver's setLighting() for the M612:                      |
|                                                            |
|    1. Open session (F5 00)                                 |
|    2. Read the existing effect block (if has_block)        |
|    3. Patch only the bytes that change                     |
|    4. Write the BLOCK first, then the effect selector      |
|    5. Send all 5 commit codes                              |
|    6. Close session (F5 01)                                |
|                                                            |
|  Reading first preserves the firmware's flag/kind bytes    |
|  in the block, which were never captured from RDCfg and    |
|  were previously being guessed at.                         |
\*---------------------------------------------------------*/
void HoltekFC61Controller::ApplyEffect(Effect effect, unsigned int block_addr,
                                       bool has_block,
                                       bool set_color, unsigned char r, unsigned char g, unsigned char b,
                                       bool set_speed, unsigned int speed,
                                       bool set_brightness, unsigned int brightness)
{
    unsigned char block[8] = {};

    OpenSession();

    /* Read the existing selector to preserve its second byte */
    unsigned char selector[2] = { (unsigned char)effect, 0x00 };
    ReadMemory(EFFECT_ADDR, selector, 2);
    selector[0] = (unsigned char)effect;

    if(has_block)
    {
        /* Read the existing block and patch only what changes */
        ReadMemory(block_addr, block, 8);

        if(set_color)
        {
            block[1] = r;
            block[2] = g;
            block[3] = b;
        }

        if(set_speed)
        {
            block[5] = EncodeSpeed(speed);
        }

        if(set_brightness)
        {
            if(brightness < 1) brightness = 1;
            if(brightness > 3) brightness = 3;
            block[7] = (unsigned char)brightness;
        }

        /* Write the block FIRST (reference order) */
        WriteMemory(block_addr, block, 8);
    }

    /* Then write the effect selector */
    WriteMemory(EFFECT_ADDR, selector, 2);

    /* Commit all sections */
    CommitAll();

    CloseSession();

    /*-------------------------------------------------*\
    | Read-back confirmation (A1), after the session    |
    | closes -- the reference driver's confirm() step.  |
    | Logs an error instead of throwing: the GUI/CLI    |
    | caller has no error channel, and the mismatch is  |
    | visible in the log.                               |
    \*-------------------------------------------------*/
    bool confirmed = true;

    if(has_block)
    {
        unsigned char verify[8] = {};

        if(!ReadMemory(block_addr, verify, 8) || memcmp(verify, block, 8) != 0)
        {
            confirmed = false;
        }
    }

    unsigned char verify_selector[2] = {};

    if(!ReadMemory(EFFECT_ADDR, verify_selector, 2) ||
       verify_selector[0] != (unsigned char)effect)
    {
        confirmed = false;
    }

    if(!confirmed)
    {
        LOG_ERROR("[HoltekFC61] Read-back confirmation failed (effect 0x%02X)", (unsigned char)effect);
    }
}

/*---------------------------------------------------------*\
| ReadEffectState                                            |
|                                                            |
|  Reads the current effect selector and that effect's        |
|  parameter block (no block for Off).  Reads work without    |
|  the F5 bracket, so this is safe for startup sync.          |
\*---------------------------------------------------------*/
bool HoltekFC61Controller::ReadEffectState(unsigned char& effect_bit, unsigned char* block)
{
    if(!ReadMemory(EFFECT_ADDR, &effect_bit, 1))
    {
        return(false);
    }

    unsigned int block_addr = 0;

    switch(effect_bit)
    {
        case EFFECT_WAVE:    block_addr = BLOCK_WAVE;    break;
        case EFFECT_BREATH7: block_addr = BLOCK_BREATH7; break;
        case EFFECT_BREATH:  block_addr = BLOCK_BREATH;  break;
        case EFFECT_FLASH:   block_addr = BLOCK_FLASH;   break;
        case EFFECT_STATIC:  block_addr = BLOCK_STATIC;  break;
        default:
            /* Off (0x20) or unknown: no block to read */
            return(true);
    }

    return(ReadMemory(block_addr, block, 8));
}

/*---------------------------------------------------------*\
| SetStaticColor                                             |
|                                                            |
|  Effect: FULL LIGHTED (0x10), block at 0x468.              |
|  Patches color + brightness on the existing block.         |
\*---------------------------------------------------------*/
void HoltekFC61Controller::SetStaticColor(unsigned char r, unsigned char g, unsigned char b,
                                          unsigned int brightness)
{
    ApplyEffect(EFFECT_STATIC, BLOCK_STATIC,
                true,                           /* has block */
                true, r, g, b,                  /* set color */
                false, 0,                       /* no speed change */
                true, brightness);              /* set brightness */
}

/*---------------------------------------------------------*\
| SetBreathingColor                                          |
|                                                            |
|  Effect: BREATHING (0x04), block at 0x458.                 |
|  Patches color + speed + brightness.                       |
\*---------------------------------------------------------*/
void HoltekFC61Controller::SetBreathingColor(unsigned char r, unsigned char g, unsigned char b,
                                             unsigned int speed, unsigned int brightness)
{
    ApplyEffect(EFFECT_BREATH, BLOCK_BREATH,
                true,                           /* has block */
                true, r, g, b,                  /* set color */
                true, speed,                    /* set speed */
                true, brightness);              /* set brightness */
}

/*---------------------------------------------------------*\
| SetWaveColor                                               |
|                                                            |
|  Effect: WAVE (0x01), block at 0x448.                      |
|  Patches color + speed.                                   |
\*---------------------------------------------------------*/
void HoltekFC61Controller::SetWaveColor(unsigned char r, unsigned char g, unsigned char b,
                                        unsigned int speed)
{
    ApplyEffect(EFFECT_WAVE, BLOCK_WAVE,
                true,                           /* has block */
                true, r, g, b,                  /* set color */
                true, speed,                    /* set speed */
                false, 0);                      /* no brightness */
}

/*---------------------------------------------------------*\
| SetBreath7                                                 |
|                                                            |
|  Effect: 7-COLOR BREATHING (0x02), block at 0x450.         |
|  Patches speed + brightness (color cycles in hardware).    |
\*---------------------------------------------------------*/
void HoltekFC61Controller::SetBreath7(unsigned int speed)
{
    ApplyEffect(EFFECT_BREATH7, BLOCK_BREATH7,
                true,                           /* has block */
                false, 0, 0, 0,                 /* no color change */
                true, speed,                    /* set speed */
                true, 3);                       /* max brightness */
}

/*---------------------------------------------------------*\
| SetFlashColor                                              |
|                                                            |
|  Effect: FLASH (0x08), block at 0x460.                     |
|  Patches color + speed + brightness.                       |
\*---------------------------------------------------------*/
void HoltekFC61Controller::SetFlashColor(unsigned char r, unsigned char g, unsigned char b,
                                         unsigned int speed)
{
    ApplyEffect(EFFECT_FLASH, BLOCK_FLASH,
                true,                           /* has block */
                true, r, g, b,                  /* set color */
                true, speed,                    /* set speed */
                true, 3);                       /* max brightness */
}

/*---------------------------------------------------------*\
| SetOff                                                     |
|                                                            |
|  Effect: OFF (0x20), no block needed.                      |
|  Only writes the selector.                                 |
\*---------------------------------------------------------*/
void HoltekFC61Controller::SetOff()
{
    ApplyEffect(EFFECT_OFF, 0,
                false,                          /* no block */
                false, 0, 0, 0,                 /* no color */
                false, 0,                       /* no speed */
                false, 0);                      /* no brightness */
}

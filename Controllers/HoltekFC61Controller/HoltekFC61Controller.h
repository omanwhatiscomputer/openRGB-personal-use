/*---------------------------------------------------------*\
| HoltekFC61Controller.h                                   |
|                                                           |
|  Driver for Redragon Predator M612 mouse (Holtek,         |
|  0x04D9:0xFC61, vendor config via feature report 2        |
|  on interface 2, usage page 0xFFA0 usage 0x01)            |
|                                                           |
|  Protocol (reverse-engineered from RDCfg 1.0.58 startup   |
|  capture + Berny23/openmouse-mouse-protocol reference):   |
|                                                           |
|    write  [02 F3 addrLo addrHi len 00 00 00 data...]      |
|    read   [02 F2 addrLo addrHi len ...] then GET_FEATURE  |
|    answer [02 08 addrLo 32+addrHi len 00 FA FA data...]   |
|    commit [02 F1 02 code]                                 |
|    bracket [02 F5 00] ... [02 F5 01]                      |
|                                                           |
|  Lighting is global (not per-profile):                    |
|    0x446 = effect select [bit, 00]                        |
|    0x448 Wave | 0x450 7-Color | 0x458 Breathing |        |
|    0x460 Flash | 0x468 Static                             |
|    Block: [flag, R, G, B, kind, speed, ?, brightness]    |
|                                                           |
|  Write approach (matching the reference driver):          |
|    1. Read the existing block                             |
|    2. Patch only the bytes that change                    |
|       (color/speed/brightness)                            |
|    3. Write BLOCK first, then the effect selector         |
|    4. Send the commit codes, all inside one F5 session    |
|                                                           |
|  Speed encoding: wire_byte = 9 - UI_speed                 |
|    (UI 8 = fastest -> wire 1; UI 1 = slowest -> wire 8)   |
|                                                           |
|  SPDX-License-Identifier: GPL-2.0-or-later                |
\*---------------------------------------------------------*/

#pragma once

#include <hidapi/hidapi.h>
#include <string>
#include <vector>
#include "RGBController.h"

class HoltekFC61Controller
{
public:
    static constexpr unsigned short VENDOR_ID   = 0x04D9;
    static constexpr unsigned short PRODUCT_ID  = 0xFC61;
    static constexpr unsigned char  REPORT_ID   = 0x02;
    static constexpr unsigned int   REPORT_LEN  = 16; /* report id + 15 payload bytes */

    /* Effect selector address */
    static constexpr unsigned int   EFFECT_ADDR = 0x0446;

    enum Effect : unsigned char
    {
        EFFECT_WAVE      = 0x01,
        EFFECT_BREATH7   = 0x02,
        EFFECT_BREATH    = 0x04,
        EFFECT_FLASH     = 0x08,
        EFFECT_STATIC    = 0x10,
        EFFECT_OFF       = 0x20,
    };

    enum BlockAddr : unsigned int
    {
        BLOCK_WAVE      = 0x0448,
        BLOCK_BREATH7   = 0x0450,
        BLOCK_BREATH    = 0x0458,
        BLOCK_FLASH     = 0x0460,
        BLOCK_STATIC    = 0x0468,
    };

    /* Commit codes sent after every write (from the reference driver) */
    static constexpr unsigned char COMMIT_CODES[] = { 0x04, 0x01, 0x02, 0x08, 0x10 };

    HoltekFC61Controller(hid_device* dev_handle, const char* path);
    ~HoltekFC61Controller();

    std::string GetNameString();
    std::string GetLocationString();
    std::string GetSerialString();

    /* High-level lighting API (speed 1-8 with 8 = fastest,
     * brightness 1-3) */
    void SetStaticColor(unsigned char r, unsigned char g, unsigned char b,
                        unsigned int brightness);
    void SetBreathingColor(unsigned char r, unsigned char g, unsigned char b,
                           unsigned int speed, unsigned int brightness);
    void SetWaveColor(unsigned char r, unsigned char g, unsigned char b,
                      unsigned int speed);
    void SetBreath7(unsigned int speed);
    void SetFlashColor(unsigned char r, unsigned char g, unsigned char b,
                       unsigned int speed);
    void SetOff();

    /* Read the current lighting state for startup sync (A2) */
    bool ReadEffectState(unsigned char& effect_bit, unsigned char* block);

    /* Inverse of EncodeSpeed: wire byte back to UI speed (1-8) */
    static unsigned int DecodeSpeed(unsigned char wire);

    /* Low-level memory access (public for potential DPI/polling extensions) */
    bool WriteMemory(unsigned int address, const unsigned char* data, unsigned int length);
    bool ReadMemory(unsigned int address, unsigned char* data, unsigned int length);

private:
    /* Frame-level send */
    bool SendFrame(const unsigned char* frame);

    /* Session bracket */
    void OpenSession();
    void CloseSession();

    /* Commit block: all 5 codes */
    void CommitAll();

    /* Internal: read-modify-write an effect block, then set selector */
    void ApplyEffect(Effect effect, unsigned int block_addr,
                     bool has_block,
                     bool set_color, unsigned char r, unsigned char g, unsigned char b,
                     bool set_speed, unsigned int speed,
                     bool set_brightness, unsigned int brightness);

    /* Speed encoding: wire byte = 9 - UI speed (8 fastest -> 1, 1 slowest -> 8) */
    static unsigned char EncodeSpeed(unsigned int speed);

    hid_device*   dev;
    std::string   location;
    std::string   name;
};

/*---------------------------------------------------------*\
| FantechMK884Controller.cpp                                |
|                                                           |
|  Driver for Fantech Optiluxs MK884 keyboard                |
|                                                           |
|  SPDX-License-Identifier: GPL-2.0-or-later                 |
\*---------------------------------------------------------*/

#include <cstring>
#include <thread>
#include <chrono>
#include "FantechMK884Controller.h"
#include "StringUtils.h"
#include "mk884_frames.h"

FantechMK884Controller::FantechMK884Controller(hid_device* dev_handle, const char* path)
{
    dev         = dev_handle;
    location    = path;
    name        = "Fantech Optiluxs MK884";
    usb_pid     = 0x8006;
}

FantechMK884Controller::~FantechMK884Controller()
{
    hid_close(dev);
}

std::string FantechMK884Controller::GetNameString()
{
    return(name);
}

std::string FantechMK884Controller::GetLocationString()
{
    return("HID: " + location);
}

std::string FantechMK884Controller::GetSerialString()
{
    wchar_t serial_string[128];
    int     ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

bool FantechMK884Controller::SendFrame(const unsigned char* frame)
{
    unsigned char buf[65];
    int           ret;

    buf[0] = REPORT_ID;
    memcpy(buf + 1, frame, 64);

    ret = hid_send_feature_report(dev, buf, 65);
    std::this_thread::sleep_for(std::chrono::milliseconds(2));

    return(ret == 65);
}

/*---------------------------------------------------------*\
| PatchZoneConfigFrames                                       |
|                                                             |
|  Patch the 16-byte zone records in frames 4-8 with the     |
|  current static color.  Each record: [idx, 00, R, G, B,   |
|  ...] where the color bytes are at offsets 2,3,4 (0-based  |
|  within the 16-byte record).  Only the first 4 zone frames |
|  (4-7) carry zone records; frame 8 is the 0x80 terminator  |
|  + padding.                                                  |
\*---------------------------------------------------------*/
void FantechMK884Controller::PatchZoneConfigFrames(unsigned char r, unsigned char g, unsigned char b)
{
    unsigned char   frame[64];
    unsigned char*  zone_frames[] = {
        (unsigned char*)MK884_ZONE_CONFIG_FRAME_4,
        (unsigned char*)MK884_ZONE_CONFIG_FRAME_5,
        (unsigned char*)MK884_ZONE_CONFIG_FRAME_6,
        (unsigned char*)MK884_ZONE_CONFIG_FRAME_7
    };

    for(int fi = 0; fi < 4; fi++)
    {
        memcpy(frame, zone_frames[fi], 64);

        for(int entry = 0; entry < 4; entry++)
        {
            int base = entry * 16;

            /* Skip the terminator entry (0x80) */
            if(frame[base] == 0x80)
            {
                continue;
            }

            /* Byte offsets within each 16-byte zone record:
               [0]=zone_idx  [1]=00  [2]=R  [3]=G  [4]=B ...
               Patch the R, G, B bytes at offsets 2,3,4 */
            frame[base + 2] = r;
            frame[base + 3] = g;
            frame[base + 4] = b;
        }

        SendFrame(frame);
    }
}

/*---------------------------------------------------------*\
| PatchPerKeyFrames                                           |
|                                                             |
|  Frames 12-20 carry 16 per-key entries per frame (4 bytes  |
|  each: 0x80, R, G, B).  Total = 9*16 = 144 keys.            |
|  color_data is 0x00RRGGBB (OpenRGB native order).           |
\*---------------------------------------------------------*/
void FantechMK884Controller::PatchPerKeyFrames(unsigned char* color_data, unsigned int color_count)
{
    unsigned char   frame[64];
    unsigned int    key_idx = 0;

    for(int fi = 0; fi < 9; fi++)
    {
        memcpy(frame, (unsigned char*)MK884_BLOB_USERDEFINED, 64);

        for(int entry = 0; entry < 16; entry++)
        {
            int off = entry * 4;

            if(key_idx < color_count)
            {
                frame[off + 0] = 0x80;
                frame[off + 1] = color_data[(key_idx * 3) + 2]; /* R */
                frame[off + 2] = color_data[(key_idx * 3) + 1]; /* G */
                frame[off + 3] = color_data[(key_idx * 3) + 0]; /* B */
            }
            else
            {
                frame[off + 0] = 0x80;
                frame[off + 1] = 0x00;
                frame[off + 2] = 0x00;
                frame[off + 3] = 0x00;
            }

            key_idx++;
        }

        SendFrame(frame);
    }
}

/*---------------------------------------------------------*\
| SendColors                                                   |
|                                                             |
|  Full user-defined sequence:                                 |
|    INIT_COMM (04 AB)                                         |
|    placeholder frame                                         |
|    END_DATA_TRANSFER (04 02)                                 |
|    BEGIN_DATA_TRANSFER (04 13)                               |
|    zone config frames 4-8                                    |
|    per-key frames 12-20                                      |
|    userdefined blob frame 21 (0x80 terminator)               |
|    padding frames 9-11                                       |
|    END_DATA_TRANSFER (04 02)                                 |
|    END_COMM (04 F0)                                          |
\*---------------------------------------------------------*/
void FantechMK884Controller::SendColors(unsigned char* color_data, unsigned int color_data_size)
{
    unsigned char frame[64];
    unsigned int  color_count = color_data_size / 3;

    /* Frame 0: INIT_COMM */
    memcpy(frame, MK884_ZONE_CONFIG_FRAME_4, 64);
    frame[0] = 0x04;
    frame[1] = 0xAB;
    memset(frame + 2, 0x00, 62);
    SendFrame(frame);

    /* Frame 1: placeholder (first 8 bytes from blob) */
    memcpy(frame, MK884_BLOB_USERDEFINED, 64);
    SendFrame(frame);

    /* Frame 2: END_DATA_TRANSFER */
    memcpy(frame, MK884_ZONE_CONFIG_FRAME_4, 64);
    frame[0] = 0x04;
    frame[1] = 0x02;
    memset(frame + 2, 0x00, 62);
    SendFrame(frame);

    /* Frame 3: BEGIN_DATA_TRANSFER */
    memcpy(frame, MK884_ZONE_CONFIG_FRAME_4, 64);
    frame[0] = 0x04;
    frame[1] = 0x13;
    memset(frame + 2, 0x00, 62);
    SendFrame(frame);

    /* Frames 4-7: zone config (patched with first color) */
    {
        unsigned char r = (color_count > 0) ? color_data[2] : 0x00;
        unsigned char g = (color_count > 0) ? color_data[1] : 0x00;
        unsigned char b = (color_count > 0) ? color_data[0] : 0x00;

        PatchZoneConfigFrames(r, g, b);
    }

    /* Frame 8: zone config frame 8 (terminator frame, send as-is) */
    memcpy(frame, MK884_ZONE_CONFIG_FRAME_8, 64);
    SendFrame(frame);

    /* Frames 12-20: per-key data */
    PatchPerKeyFrames(color_data, color_count);

    /* Frame 21: userdefined blob (0x80 terminator zone) */
    memcpy(frame, MK884_BLOB_USERDEFINED, 64);
    SendFrame(frame);

    /* Padding frames (send zeros) */
    for(int i = 0; i < 3; i++)
    {
        memset(frame, 0x00, 64);
        SendFrame(frame);
    }

    /* Frame 22: END_DATA_TRANSFER */
    memcpy(frame, MK884_ZONE_CONFIG_FRAME_4, 64);
    frame[0] = 0x04;
    frame[1] = 0x02;
    memset(frame + 2, 0x00, 62);
    SendFrame(frame);

    /* Frame 23: END_COMM */
    memcpy(frame, MK884_ZONE_CONFIG_FRAME_4, 64);
    frame[0] = 0x04;
    frame[1] = 0xF0;
    memset(frame + 2, 0x00, 62);
    SendFrame(frame);
}

void FantechMK884Controller::SetStaticColor(unsigned char r, unsigned char g, unsigned char b)
{
    unsigned char color_data[3] = { r, g, b };
    SendColors(color_data, 3);
}

void FantechMK884Controller::SetEffect(int /*effect_index*/)
{
    /* Future: switch between static/breathing/spectrum effect frames */
}

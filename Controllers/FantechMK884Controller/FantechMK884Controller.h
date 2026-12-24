/*---------------------------------------------------------*\
| FantechMK884Controller.h                                  |
|                                                           |
|  Driver for Fantech Optiluxs MK884 keyboard (SONiX,      |
|  0x0C45:0x8006, report-ID-3 feature transfers)            |
|                                                           |
|  SPDX-License-Identifier: GPL-2.0-or-later                |
\*---------------------------------------------------------*/

#pragma once

#include <hidapi/hidapi.h>
#include <string>

class FantechMK884Controller
{
public:
    static constexpr unsigned short VENDOR_ID  = 0x0C45;
    static constexpr unsigned short PRODUCT_ID = 0x8006;
    static constexpr unsigned char  REPORT_ID  = 0x03;

    FantechMK884Controller(hid_device* dev_handle, const char* path);
    ~FantechMK884Controller();

    std::string GetNameString();
    std::string GetLocationString();
    std::string GetSerialString();

    void    SendColors(unsigned char* color_data, unsigned int color_data_size);
    void    SetStaticColor(unsigned char r, unsigned char g, unsigned char b);
    void    SetEffect(int effect_index);

private:
    bool    SendFrame(const unsigned char* frame);
    void    BuildUserDefinedSequence(unsigned char* color_data, unsigned int color_count);
    void    PatchZoneConfigFrames(unsigned char r, unsigned char g, unsigned char b);
    void    PatchPerKeyFrames(unsigned char* color_data, unsigned int color_count);

    hid_device*   dev;
    std::string   location;
    std::string   name;
    int           usb_pid;
};

/*---------------------------------------------------------*\
| RGBController_FantechMK884.h                               |
|                                                           |
|   RGBController for Fantech Optiluxs MK884 keyboard        |
|                                                           |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController.h"
#include "FantechMK884Controller.h"

class RGBController_FantechMK884 : public RGBController
{
public:
    RGBController_FantechMK884(FantechMK884Controller* controller_ptr);
    ~RGBController_FantechMK884();

    void        SetupZones();

    void        DeviceUpdateLEDs();
    void        DeviceUpdateZoneLEDs(int zone);
    void        DeviceUpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    FantechMK884Controller* controller;
};

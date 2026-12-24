/*---------------------------------------------------------*\
| RGBController_HoltekFC61.h                                |
|                                                           |
|   RGBController for Redragon Predator M612 mouse           |
|                                                           |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController.h"
#include "HoltekFC61Controller.h"

class RGBController_HoltekFC61 : public RGBController
{
public:
    RGBController_HoltekFC61(HoltekFC61Controller* controller_ptr);
    ~RGBController_HoltekFC61();

    void        SetupZones();

    void        DeviceUpdateLEDs();
    void        DeviceUpdateZoneLEDs(int zone);
    void        DeviceUpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    HoltekFC61Controller* controller;
};

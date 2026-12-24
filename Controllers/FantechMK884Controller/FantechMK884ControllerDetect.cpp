/*---------------------------------------------------------*\
| FantechMK884ControllerDetect.cpp                           |
|                                                           |
|   Detector for Fantech Optiluxs MK884 keyboard             |
|   SONiX USB controller, VID:PID 0x0C45:0x8006              |
|   HID feature report ID 3, 64-byte frames, interface 0    |
|                                                           |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "FantechMK884Controller.h"
#include "RGBController_FantechMK884.h"

DetectedControllers DetectFantechMK884Controllers(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;

    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        FantechMK884Controller*     controller     = new FantechMK884Controller(dev, info->path);
        RGBController_FantechMK884* rgb_controller = new RGBController_FantechMK884(controller);

        detected_controllers.push_back(rgb_controller);
    }

    return(detected_controllers);
}

REGISTER_HID_DETECTOR_I("Fantech Optiluxs MK884", DetectFantechMK884Controllers, 0x0C45, 0x8006, 0);

/*---------------------------------------------------------*\
| HoltekFC61ControllerDetect.cpp                            |
|                                                           |
|   Detector for Redragon Predator M612 mouse                |
|   Holtek USB controller, VID:PID 0x04D9:0xFC61             |
|   Vendor config collection: 0xFFA0:0x01, interface 2       |
|                                                           |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "HoltekFC61Controller.h"
#include "RGBController_HoltekFC61.h"

/*---------------------------------------------------------*\
| M612 IDs                                                   |
\*---------------------------------------------------------*/
#define HOLTEK_FC61_VID     0x04D9
#define HOLTEK_FC61_PID     0xFC61
#define HOLTEK_FC61_IFACE   2
#define HOLTEK_FC61_PAGE    0xFFA0
#define HOLTEK_FC61_USAGE   0x01

DetectedControllers DetectHoltekFC61Controllers(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;

    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        HoltekFC61Controller*  controller     = new HoltekFC61Controller(dev, info->path);
        RGBController_HoltekFC61* rgb_controller = new RGBController_HoltekFC61(controller);

        detected_controllers.push_back(rgb_controller);
    }

    return(detected_controllers);
}

REGISTER_HID_DETECTOR_IPU("Redragon Predator M612", DetectHoltekFC61Controllers,
                          HOLTEK_FC61_VID, HOLTEK_FC61_PID,
                          HOLTEK_FC61_IFACE, HOLTEK_FC61_PAGE, HOLTEK_FC61_USAGE);

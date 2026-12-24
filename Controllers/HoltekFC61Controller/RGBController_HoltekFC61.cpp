/*---------------------------------------------------------*\
| RGBController_HoltekFC61.cpp                              |
|                                                           |
|   RGBController for Redragon Predator M612 mouse           |
|                                                           |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <string>
#include "RGBController_HoltekFC61.h"

/*---------------------------------------------------------*\
| Mode values (device-specific)                              |
|                                                            |
|  These map to the M612 effect bits.  The controller        |
|  method is selected by the mode value in                   |
|  DeviceUpdateMode().                                       |
\*---------------------------------------------------------*/
#define MODE_STATIC     0x0001
#define MODE_BREATHING  0x0002
#define MODE_WAVE       0x0003
#define MODE_BREATH7    0x0004
#define MODE_FLASH      0x0005
#define MODE_OFF        0x0006

/**------------------------------------------------------------------*\
    @name Redragon Predator M612
    @category Mouse
    @type USB
    @save :x:
    @direct :white_check_mark:
    @effects :white_check_mark:
    @detectors DetectHoltekFC61Controllers
    @comment Global lighting (not per-profile). Effect select at 0x446,
             per-effect 8-byte blocks at 0x448-0x468.
\*-------------------------------------------------------------------*/

RGBController_HoltekFC61::RGBController_HoltekFC61(HoltekFC61Controller* controller_ptr)
{
    controller  = controller_ptr;

    name        = controller->GetNameString();
    vendor      = "Redragon";
    type        = DEVICE_TYPE_MOUSE;
    description = "Redragon Predator M612 Mouse";
    location    = controller->GetLocationString();
    serial      = controller->GetSerialString();

    /*-----------------*\
    | Direct (Static)   |
    \*-----------------*/
    mode Direct;
    Direct.name         = "Direct";
    Direct.value        = MODE_STATIC;
    Direct.flags        = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_REQUIRES_ENTIRE_DEVICE;
    Direct.color_mode   = MODE_COLORS_PER_LED;
    Direct.brightness_min   = 1;
    Direct.brightness_max   = 3;
    Direct.brightness       = 3;

    /*-----------------*\
    | Breathing         |
    \*-----------------*/
    mode Breathing;
    Breathing.name      = "Breathing";
    Breathing.value     = MODE_BREATHING;
    Breathing.flags     = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_REQUIRES_ENTIRE_DEVICE;
    Breathing.color_mode = MODE_COLORS_PER_LED;
    Breathing.speed_min  = 1;
    Breathing.speed_max  = 8;
    Breathing.speed      = 4;
    Breathing.brightness_min = 1;
    Breathing.brightness_max = 3;
    Breathing.brightness  = 3;

    /*-----------------*\
    | Wave              |
    \*-----------------*/
    mode Wave;
    Wave.name           = "Wave";
    Wave.value          = MODE_WAVE;
    Wave.flags          = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_SPEED | MODE_FLAG_REQUIRES_ENTIRE_DEVICE;
    Wave.color_mode     = MODE_COLORS_PER_LED;
    Wave.speed_min      = 1;
    Wave.speed_max      = 8;
    Wave.speed          = 4;

    /*-----------------*\
    | Flash             |
    \*-----------------*/
    mode Flash;
    Flash.name          = "Flash";
    Flash.value         = MODE_FLASH;
    Flash.flags         = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_REQUIRES_ENTIRE_DEVICE;
    Flash.color_mode    = MODE_COLORS_PER_LED;
    Flash.speed_min     = 1;
    Flash.speed_max     = 8;
    Flash.speed         = 4;
    Flash.brightness_min = 1;
    Flash.brightness_max = 3;
    Flash.brightness    = 3;

    /*-----------------*\
    | 7-Color Breathing |
    \*-----------------*/
    mode Breath7;
    Breath7.name        = "7-Color Breathing";
    Breath7.value       = MODE_BREATH7;
    Breath7.flags       = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_REQUIRES_ENTIRE_DEVICE;
    Breath7.color_mode  = MODE_COLORS_NONE;
    Breath7.speed_min   = 1;
    Breath7.speed_max   = 8;
    Breath7.speed       = 4;
    Breath7.brightness_min = 1;
    Breath7.brightness_max = 3;
    Breath7.brightness  = 3;

    /*--------------*\
    | Off            |
    \*--------------*/
    mode Off;
    Off.name          = "Off";
    Off.value         = MODE_OFF;
    Off.flags         = MODE_FLAG_REQUIRES_ENTIRE_DEVICE;
    Off.color_mode    = MODE_COLORS_NONE;

    modes.push_back(Direct);
    modes.push_back(Breathing);
    modes.push_back(Wave);
    modes.push_back(Flash);
    modes.push_back(Breath7);
    modes.push_back(Off);

    SetupZones();

    /*-----------------------------------------------------*\
    | Startup state sync (A2): read the effect currently    |
    | stored in the mouse and reflect it in the modes, so   |
    | the GUI shows the real mode/color/speed/brightness    |
    | instead of defaults.  Mode order: 0 Direct,            |
    | 1 Breathing, 2 Wave, 3 Flash, 4 7-Color, 5 Off.       |
    \*-----------------------------------------------------*/
    unsigned char bit = 0;
    unsigned char block[8] = {};

    if(controller->ReadEffectState(bit, block))
    {
        if(bit == 0x10)      active_mode = 0;   /* Direct    */
        else if(bit == 0x04) active_mode = 1;   /* Breathing */
        else if(bit == 0x01) active_mode = 2;   /* Wave      */
        else if(bit == 0x08) active_mode = 3;   /* Flash     */
        else if(bit == 0x02) active_mode = 4;   /* 7-Color   */
        else if(bit == 0x20) active_mode = 5;   /* Off       */

        if(modes[active_mode].color_mode != MODE_COLORS_NONE)
        {
            colors[0] = ToRGBColor(block[1], block[2], block[3]);
        }

        if(modes[active_mode].flags & MODE_FLAG_HAS_SPEED)
        {
            modes[active_mode].speed = controller->DecodeSpeed(block[5]);
        }

        if(modes[active_mode].flags & MODE_FLAG_HAS_BRIGHTNESS)
        {
            if(block[7] >= 1 && block[7] <= 3)
            {
                modes[active_mode].brightness = block[7];
            }
        }
    }
}

RGBController_HoltekFC61::~RGBController_HoltekFC61()
{
    Shutdown();

    delete controller;
}

void RGBController_HoltekFC61::SetupZones()
{
    /*-----------------------------------------------------*\
    | The M612 has a single global lighting zone.  All      |
    | effects apply to the entire mouse.  We model it as     |
    | one LED so that Direct mode sends a single color.      |
    \*-----------------------------------------------------*/
    zone new_zone;
    new_zone.name       = "Mouse";
    new_zone.type       = ZONE_TYPE_SINGLE;
    new_zone.leds_min   = 1;
    new_zone.leds_max   = 1;
    new_zone.leds_count = 1;
    zones.push_back(new_zone);

    led new_led;
    new_led.name        = "LED";
    new_led.value       = 0;
    leds.push_back(new_led);

    SetupColors();
}

void RGBController_HoltekFC61::DeviceUpdateLEDs()
{
    DeviceUpdateZoneLEDs(0);
}

void RGBController_HoltekFC61::DeviceUpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateSingleLED(0);
}

void RGBController_HoltekFC61::DeviceUpdateSingleLED(int /*led*/)
{
    /* Just delegate to mode update -- the mode knows what to do */
    DeviceUpdateMode();
}

void RGBController_HoltekFC61::DeviceUpdateMode()
{
    unsigned char red = RGBGetRValue(colors[0]);
    unsigned char grn = RGBGetGValue(colors[0]);
    unsigned char blu = RGBGetBValue(colors[0]);

    int mode_value = modes[active_mode].value;

    switch(mode_value)
    {
        case MODE_STATIC:
            controller->SetStaticColor(red, grn, blu,
                                       modes[active_mode].brightness);
            break;

        case MODE_BREATHING:
            controller->SetBreathingColor(red, grn, blu,
                                          modes[active_mode].speed,
                                          modes[active_mode].brightness);
            break;

        case MODE_WAVE:
            controller->SetWaveColor(red, grn, blu,
                                     modes[active_mode].speed);
            break;

        case MODE_FLASH:
            controller->SetFlashColor(red, grn, blu,
                                      modes[active_mode].speed);
            break;

        case MODE_BREATH7:
            controller->SetBreath7(modes[active_mode].speed);
            break;

        case MODE_OFF:
            controller->SetOff();
            break;

        default:
            controller->SetStaticColor(red, grn, blu,
                                       modes[active_mode].brightness);
            break;
    }
}

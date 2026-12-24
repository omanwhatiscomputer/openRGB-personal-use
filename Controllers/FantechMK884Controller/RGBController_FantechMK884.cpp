/*---------------------------------------------------------*\
| RGBController_FantechMK884.cpp                             |
|                                                           |
|   RGBController for Fantech Optiluxs MK884 keyboard        |
|                                                           |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <string>
#include "RGBController_FantechMK884.h"

/*---------------------------------------------------------*\
| MK884 has 144 LED entries across 9 frames (16 per frame)  |
| Matrix layout: 9 rows x 16 columns (placeholder mapping)  |
| Physical layout to be refined after live testing.          |
\*---------------------------------------------------------*/

#define MK884_LED_COUNT  144
#define MK884_ZONE_COUNT 1

static const char* zone_names[] =
{
    "Keyboard"
};

static zone_type zone_types[] =
{
    ZONE_TYPE_MATRIX
};

static const unsigned int zone_sizes[] =
{
    MK884_LED_COUNT
};

/**------------------------------------------------------------------*\
    @name Fantech Optiluxs MK884
    @category Keyboard
    @type USB
    @save :x:
    @direct :white_check_mark:
    @effects :x:
    @detectors DetectFantechMK884Controllers
    @comment
\*-------------------------------------------------------------------*/

RGBController_FantechMK884::RGBController_FantechMK884(FantechMK884Controller* controller_ptr)
{
    controller  = controller_ptr;

    name        = controller->GetNameString();
    vendor      = "Fantech";
    type        = DEVICE_TYPE_KEYBOARD;
    description = "Fantech Optiluxs MK884 Keyboard";
    location    = controller->GetLocationString();
    serial      = controller->GetSerialString();

    mode Direct;
    Direct.name       = "Direct";
    Direct.value      = 0xFFFF;
    Direct.flags      = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();
}

RGBController_FantechMK884::~RGBController_FantechMK884()
{
    Shutdown();

    delete controller;
}

void RGBController_FantechMK884::SetupZones()
{
    unsigned int total_led_count = 0;

    for(unsigned int zone_idx = 0; zone_idx < MK884_ZONE_COUNT; zone_idx++)
    {
        zone new_zone;
        new_zone.name       = zone_names[zone_idx];
        new_zone.type       = zone_types[zone_idx];
        new_zone.leds_min   = zone_sizes[zone_idx];
        new_zone.leds_max   = zone_sizes[zone_idx];
        new_zone.leds_count = zone_sizes[zone_idx];

        /* Build a 9x16 identity matrix map (row-major, linear) */
        unsigned int map[9 * 16];
        for(unsigned int i = 0; i < 9 * 16; i++)
        {
            map[i] = i;
        }
        new_zone.matrix_map.Set(9, 16, map);

        zones.push_back(new_zone);
        total_led_count += zone_sizes[zone_idx];
    }

    /* Create LED names: "Key 0" through "Key 143" */
    for(unsigned int led_idx = 0; led_idx < total_led_count; led_idx++)
    {
        led new_led;
        new_led.name = "Key " + std::to_string(led_idx);
        leds.push_back(new_led);
    }

    SetupColors();
}

void RGBController_FantechMK884::DeviceUpdateLEDs()
{
    unsigned char colordata[MK884_LED_COUNT * 3];

    for(std::size_t color_idx = 0; color_idx < colors.size(); color_idx++)
    {
        colordata[(color_idx * 3) + 0] = RGBGetRValue(colors[color_idx]);
        colordata[(color_idx * 3) + 1] = RGBGetGValue(colors[color_idx]);
        colordata[(color_idx * 3) + 2] = RGBGetBValue(colors[color_idx]);
    }

    controller->SendColors(colordata, sizeof(colordata));
}

void RGBController_FantechMK884::DeviceUpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_FantechMK884::DeviceUpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_FantechMK884::DeviceUpdateMode()
{

}

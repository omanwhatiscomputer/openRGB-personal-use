# Open-RGB-personal-use

> **Personal-use fork of [OpenRGB](https://github.com/CalcProgrammer1/OpenRGB)** by
> **Adam Honse (CalcProgrammer1)** — a fork built and maintained for personal use on a
> single Pop!_OS machine, with two custom device controllers added (see
> [Changes in This Fork](#changes-in-this-fork) below).  All credit for OpenRGB itself
> goes to the original project and its contributors; this fork is simply a working copy
> with local modifications.

---

## ![OpenRGB](Documentation/Images/OpenRGB.png "OpenRGB Logo")

![Pipeline Status](https://gitlab.com/CalcProgrammer1/OpenRGB/badges/master/pipeline.svg)

One of the biggest complaints about RGB is the software ecosystem surrounding it.  Every manufacturer has their own app, their own brand, their own style.  If you want to mix and match devices, you end up with a ton of conflicting, functionally identical apps competing for your background resources.  On top of that, these apps are proprietary and Windows-only.  Some even require online accounts.  What if there was a way to control all of your RGB devices from a single app, on Windows, Linux, and MacOS, without any nonsense?  That is what OpenRGB sets out to achieve.  One app to rule them all.

## Features

* Set colors and select effect modes for a wide variety of RGB hardware
* Save and load profiles
* Control lighting from third party software using the OpenRGB SDK
* Command line interface
* Connect multiple instances of OpenRGB to synchronize lighting across multiple PCs
* Can operate standalone or in a client/headless server configuration
* View device information
* No official/manufacturer software required
* Graphical view of device LEDs makes creating custom patterns easy

![OpenRGB_Device_View](Documentation/Images/OpenRGB_Screenshot.png "OpenRGB Device View Screenshot")

## Website

* Check out our website at [openrgb.org](https://openrgb.org)

## Supported Devices

* See the [Supported Devices](https://openrgb.org/devices.html) page for the current list of supported devices.

## WARNING!

This project interacts directly with hardware using reverse engineered protocols.  While we do our best to make sure we're sending the right data, there is always some risk in sending data to hardware when we don't understand exactly how that hardware works.  There have been issues in the past with certain hardware getting damaged/bricked and we have either disabled or fixed the offending code.  That said, with OpenRGB always changing and the landscape of RGB devices being of widely varying quality, we can't guarantee it won't happen again.  By installing and using OpenRGB you accept this risk.

## Download OpenRGB

  * Pre-built binaries are available for the following platforms:
    * Windows
    * Linux (AppImage, .deb, and .rpm)
    * MacOS
  * Released versions are available to download on [OpenRGB.org](https://openrgb.org/releases.html) or under [Releases](https://gitlab.com/CalcProgrammer1/OpenRGB/-/releases/permalink/latest).
  * Experimental (aka Pipeline) versions are available to download on [OpenRGB.org](https://openrgb.org/index.html#pl).
  * On Windows, you will need the **Microsoft Visual 2019 C++ runtime** installed.  You can get it [here](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist?view=msvc-170#latest-supported-redistributable-version).
  * An official Flatpak release is [available on Flathub](https://flathub.org/apps/details/org.openrgb.OpenRGB)
    * Note: If using the AppImage or Flatpak versions, ensure you [install the latest udev rules](Documentation/UdevRules.md).
  * Released versions are officially packaged for various distributions including Alpine, Fedora, and Arch.
  * Arch users can also install from the [Extra repository](https://archlinux.org/packages/extra/x86_64/openrgb/) or from the AUR for the [pipeline](https://aur.archlinux.org/packages/openrgb-git/) version.

## Compile OpenRGB

  * Instructions for compiling from source are [available here](Documentation/Compiling.md).

## Setup Device Access

  * After installing OpenRGB, please see the [SMBus Access](Documentation/SMBusAccess.md) and [USB Access](Documentation/USBAccess.md) pages for instructions on setting up access to your RGB devices.

## Join Our Discord

* https://discord.gg/AQwjJPY

## Follow Us On Mastodon

* https://floss.social/@OpenRGB

## Visit Our Lemmy Community

* https://lemmy.ml/c/OpenRGB

## How-Tos and FAQs

* [Windows Setup and Usage](https://gitlab.com/OpenRGBDevelopers/OpenRGB-Wiki/-/blob/stable/User-Documentation/OpenRGB-Windows-Setup-and-Usage.md)
* [Frequently Asked Questions](https://gitlab.com/OpenRGBDevelopers/OpenRGB-Wiki/-/blob/stable/User-Documentation/Frequently-Asked-Questions.md)

## Support OpenRGB

* OpenRGB is a project I created to solve a problem I had with the RGB ecosystem.  My goal isn't to make money off of this project.  That said, people have requested to donate, and donations allow me to buy more RGB stuff to reverse engineer.
* [Donate via PayPal](https://www.paypal.com/cgi-bin/webscr?cmd=_donations&business=4VPTFMD3G4QVG&item_name=OpenRGB+Development&currency_code=USD&source=url)
* [Become a Patron](https://www.patreon.com/CalcProgrammer1) (I'm not doing any Patreon-exclusive content, it's purely for donation)
* Donate via Bitcoin: 1N83YPu7btXYadPS1neB9zX7X1QTdpyZQ

## History of OpenRGB

* OpenRGB is a continuation of OpenAuraSDK, which itself was created out of reverse engineering work done on the Keyboard Visualizer project.  For a complete history of the RGB projects that led to OpenRGB's creation, see the [History page](https://gitlab.com/OpenRGBDevelopers/OpenRGB-Wiki/-/blob/stable/History-of-OpenRGB.md).

## Changes in This Fork

* This fork is based on **OpenRGB 1.1** (upstream commit `8e16de2`) and adds two
  custom device controllers that were not in upstream at the time of the fork:

  * **`Controllers/FantechMK884Controller/`** — Fantech Optiluxs MK884 RGB keyboard
    (SONiX, VID:PID `0C45:8006`).  64-byte HID feature reports (report ID 3),
    static/direct/matrix modes, per-key control.  The 64-byte frame templates were
    regenerated from the reverse-engineered data in
    [fantech-rgb-cli](https://github.com/czampath/fantech-rgb-cli) by **czampath**
    (`mk884_frames.py`).

  * **`Controllers/HoltekFC61Controller/`** — Redragon Predator M612 mouse
    (Holtek FC61, VID:PID `04D9:FC61`, RDCfg model "2850").  Vendor config channel
    on interface 2, usage page `0xFFA0`; Direct / Breathing / Wave / Flash /
    7-Color Breathing / Off modes.  Protocol reconstructed from the RDCfg 1.0.58
    startup capture and reference driver in
    [Berny23/openmouse-mouse-protocol](https://github.com/Berny23/openmouse-mouse-protocol)
    (**Berny23**), with the read-command byte originating from
    [dokutan/mouse_m908](https://github.com/dokutan/mouse_m908) (**dokutan**).
    Tracked upstream as OpenRGB issue
    [#2926](https://gitlab.com/CalcProgrammer1/OpenRGB/-/issues/2926).

* Local system changes (not upstream code):
  * `/etc/udev/rules.d/70-fantech-mk884.rules` — uaccess tags for `0C45:8006`
    and `04D9:FC61`.
  * `/etc/modules-load.d/i2c.conf` — `i2c-dev` + `i2c-piix4` loaded at boot.
  * `/etc/udev/rules.d/60-openrgb.rules` — generated by `openrgb --generate-udev-rules`.

* Device support status in this fork:

  | Device | VID:PID | Source |
  |---|---|---|
  | Fantech Optiluxs MK884 keyboard | `0C45:8006` | **custom** (this fork) |
  | Redragon Predator M612 mouse | `04D9:FC61` | **custom** (this fork) |
  | Robobloq Monitor Light Strips ×2 | `1A86:FE07` | upstream (Richard Harris, [!3134](https://gitlab.com/CalcProgrammer1/OpenRGB/-/merge_requests/3134)) |
  | X870 AORUS ELITE WIFI7 motherboard | SMBus | upstream (Gigabyte RGB Fusion 2) |

## Contributing

* Want to contribute support for a new device?  Check out the [RGBController API](Documentation/RGBControllerAPI.md) page for documentation of how OpenRGB implements device control.
* Want to create a new OpenRGB SDK client implementation?  Check out the [OpenRGB SDK Documentation](Documentation/OpenRGBSDK.md) page for documentation of how the OpenRGB SDK network protocol functions.
* Please read the [Contributing Guidelines](CONTRIBUTING.md) before starting work on your new changes.

## OpenRGB SDK

* OpenRGB provides a network interface for controlling supported RGB devices from other software.  These projects implement the OpenRGB SDK and provide additional ways for you to control your lighting setup.

  * [OpenRGB Python Client](https://github.com/jath03/openrgb-python) (by jath03)
  * [OpenRGB Python Client (deprecated)](https://github.com/bahorn/OpenRGB-PyClient) (by bahorn)  
  * [OpenRGB Node.js Client](https://github.com/vlakreeh/openrgb) (by vlakreeh)
  * [D-Bus Connector for OpenRGB](https://github.com/Vinno97/OpenRGB-DBus-Connector) (by Vinno97)
  * [OpenRGB.NET - C# OpenRGB Client](https://github.com/diogotr7/OpenRGB.NET) (by diogotr7)
  * [OpenRGB-Client - Java Client](https://gitlab.com/mguimard/openrgb-client) (by morg)
  * [OpenRGB-SDK - NodeJS client](https://www.npmjs.com/package/openrgb-sdk) (by Mola19)
  * [OpenRGB-cppSDK - C++ client](https://github.com/Youda008/OpenRGB-cppSDK) (by Youda008)
  * [openrgb-rs2 - Rust client](https://github.com/Achtuur/openrgb-rs2) (by nicoulaj & Achtuur)

## Applications Supporting OpenRGB SDK

* While OpenRGB itself only provides control over the lighting effects built into hardware, several open source applications can use the OpenRGB SDK to provide synchronized lighting effects for your devices.

  * [Keyboard Visualizer](https://gitlab.com/CalcProgrammer1/KeyboardVisualizer) (by CalcProgrammer1)
  * [OpenRGB E1.31 Receiver](https://gitlab.com/CalcProgrammer1/OpenRGBE131Receiver) (by me)
  * [Aurora](https://github.com/Aurora-RGB/Aurora) (OpenRGB support added by diogotr7)
  * [Artemis](https://github.com/Artemis-RGB/Artemis) (OpenRGB support added by diogotr7)
  * [RemoteLight](https://github.com/Drumber/RemoteLight) (by Drumber, requires OpenRGB plugin)
  * [OpenRGB-python-FX](https://github.com/herosilas12/OpenRGB-python-FX) (by herosilas12)
  * [AllMyLights](https://github.com/sparten11740/allmylights) (by sparten11740)
  * [OpenRGBRemote](https://gitlab.com/mguimard/openrgbremote) (by morg)
  * [PiLED](https://github.com/PolisanTheEasyNick/PiLED) (by PolisanTheEasyNick)

## OpenRGB Plugins

* OpenRGB provides a plugin interface for adding features to the OpenRGB application.  The following projects provide additional functionality in the form of plugins.

  * [OpenRGB Effects Plugin](https://gitlab.com/OpenRGBDevelopers/OpenRGBEffectsPlugin) (by herosilas12, morg)
  * [OpenRGB Visual Map Plugin](https://gitlab.com/OpenRGBDevelopers/OpenRGBVisualMapPlugin) (by morg)
  * [OpenRGB E1.31 Receiver Plugin](https://gitlab.com/OpenRGBDevelopers/OpenRGBE131ReceiverPlugin) (by CalcProgrammer1)
  * [OpenRGB Scheduler Plugin](https://gitlab.com/OpenRGBDevelopers/OpenRGBSchedulerPlugin) (by morg)
  * [OpenRGB Skin Plugin](https://gitlab.com/OpenRGBDevelopers/openrgbskinplugin) (by morg)
  * [OpenRGB Hardware Sync Plugin](https://gitlab.com/OpenRGBDevelopers/OpenRGBHardwareSyncPlugin) (by morg)
  * [OpenRGB Http Hook Plugin](https://gitlab.com/OpenRGBDevelopers/OpenRGBHttpHookPlugin) (by morg)
  * [OpenRGB Razer Extras Plugin](https://gitlab.com/OpenRGBDevelopers/OpenRGBRazerExtrasPlugin) (by morg)
  * [OpenRGB Fan Hardware Sync Plugin](https://gitlab.com/OpenRGBDevelopers/OpenRGBFanSyncPlugin) (by Shady)
  * [OpenRGB Ambient Plugin](https://github.com/krojew/OpenRGB-Ambient) (by krojew)

## Projects Used

* OpenRGB directly relies upon these projects.
  * PawnIO: https://pawnio.eu/
  * libusb: https://github.com/libusb/libusb
  * hidapi: https://github.com/libusb/hidapi
  * libe131: https://github.com/hhromic/libe131
  * NVFC: https://github.com/graphitemaster/NVFC
  * Qt-Plus (ColorWheel): https://github.com/liuyanghejerry/Qt-Plus
  * AMD ADL Libraries: https://github.com/GPUOpen-LibrariesAndSDKs/display-library
  * hueplusplus: https://github.com/enwi/hueplusplus
  * httplib: https://github.com/yhirose/cpp-httplib
  * mdns: https://github.com/mjansson/mdns
  * macUSPCIO: https://github.com/ShadyNawara/macUSPCIO

## Projects Researched

* While no code from these projects directly made its way into OpenRGB, these projects have been invaluable resources for protocol information.

  * OpenRazer: https://github.com/openrazer/openrazer
  * OpenRazer-Win32: https://github.com/CalcProgrammer1/openrazer-win32
  * ckb-next: https://github.com/ckb-next/ckb-next
  * linux_thermaltake_riing: https://github.com/chestm007/linux_thermaltake_riing
  * Aura Addressable Header Controller: https://gitlab.com/cneil02/aura-addressable-header-controller
  * OpenPyAURA: https://gitlab.com/thelastguardian/openpyaura
  * AsrLed: https://github.com/EUA/AsrLed
  * asrock-leds: https://github.com/RattyDAVE/asrock-leds
  * hue-plus: https://github.com/kusti8/hue-plus
  * rogauracore: https://github.com/wroberts/rogauracore
  * msi-rgb: https://github.com/nagisa/msi-rgb
  * OpenCorsairLink: https://github.com/audiohacked/OpenCorsairLink
  * msi-keyboard: https://github.com/bparker06/msi-keyboard
  * rivalcfg: https://github.com/flozz/rivalcfg
  * VRMTool: https://github.com/rbrune/VRMtool
  * g810-led: https://github.com/MatMoul/g810-led
  * liquidctl: https://github.com/jonasmalacofilho/liquidctl
  * kraken-unleashed: https://github.com/Cesarsk/kraken-unleashed
  * Annemone: https://github.com/manualmanul/Annemone
  * libcmmk: https://github.com/chmod222/libcmmk
  * Signal RGB Plugins: https://gitlab.com/signalrgb/signal-plugins/-/tree/master/Plugins
  * k550-macos: https://github.com/vookimedlo/ck550-macos/tree/master
  * luxafor-python: https://github.com/vmitchell85/luxafor-python
  * dreamcheekyusb: https://github.com/gbrayut/dreamcheekyusb
  * omen-light: https://github.com/chiahsing/omen-light

## Sources & Credits

* Credit where it is due — this fork builds on a long chain of reverse engineering
  work.  The projects below were consulted or used directly while building and
  debugging the custom controllers in this fork:

  * **OpenRGB** — https://github.com/CalcProgrammer1/OpenRGB (and its GitLab
    mirror https://gitlab.com/CalcProgrammer1/OpenRGB) by **Adam Honse
    (CalcProgrammer1)** and the OpenRGB community.  The base of everything here.
  * **OpenMouse / openmouse-mouse-protocol** —
    https://github.com/Berny23/openmouse-mouse-protocol by **Berny23**.  The
    Redragon Predator M612 (`04d9:fc61`) protocol reference: the RDCfg 1.0.58
    startup capture (`rdcfg-startup-push.hex`, 114 SET_FEATURE frames), the
    TypeScript reference driver (`src/redragon/holtek.ts`, `src/redragon/m612.ts`,
    `src/drivers/redragon/hid.ts`), and the hardware testing notes
    (`docs/redragon-m612-testing.md`).  Used to reverse the F3/F2/F5/F1 frame
    protocol, the block-first write order, read-modify-write patching, and the
    `9 - speed` wire encoding in `Controllers/HoltekFC61Controller/`.
  * **mouse_m908** — https://github.com/dokutan/mouse_m908 by **dokutan**.  The
    M908 reader that supplied the read-command byte (`F2`) used by the hidraw
    probes in the M612 protocol work.
  * **RDCfg 1.0.58** — Redragon's proprietary Windows configuration tool for the
    M612 (model "2850"), run under Wine and captured with usbmon/`dumpcap` to
    produce the vendor frame capture above.
  * **fantech-rgb-cli** — https://github.com/czampath/fantech-rgb-cli by
    **czampath**.  Reverse-engineered CLI for the Fantech Optiluxs MK884
    (`0C45:8006`); its `data.json` effect frames were regenerated into
    `Controllers/FantechMK884Controller/mk884_frames.h` via `mk884_frames.py`.
  * **Robobloq Monitor Light Strip** — upstream OpenRGB controller by **Richard
    Harris** ([merge request !3134](https://gitlab.com/CalcProgrammer1/OpenRGB/-/merge_requests/3134));
    both light strips in this setup are supported by it out of the box.
  * **Rivalcfg** — https://github.com/flozz/rivalcfg by **flozz**.  Listed in
    upstream's Projects Researched; consulted during the Redragon/Holtek device
    research.
  * **OpenRGB issue #2926** —
    https://gitlab.com/CalcProgrammer1/OpenRGB/-/issues/2926 ("OpenRGB does not
    support redragon m612 mouse").  The upstream tracking issue for the device
    this fork's `HoltekFC61Controller` implements.

* License: OpenRGB and everything derived from it in this tree is
  **GPL-2.0-or-later**; the custom controllers carry the same SPDX header as the
  rest of the tree.  See [LICENSE](LICENSE).
  

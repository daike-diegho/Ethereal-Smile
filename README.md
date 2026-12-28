<p align="center">
  <img src="assets/ethereal-smile/dhdxs.png" width="185" alt="DHD-XS">
</p>

<h1 align="center">Ethereal Smile</h1>

<p align="center"><em>Sorriso Etéreo</em> · An interactive light and sound sculpture by Diegho P.C. · 2026</p>

<p align="center">
  <a href="assets/ethereal-smile/demo.mp4"><img src="assets/ethereal-smile/demo.gif" width="39%" alt="A hand moves above the sensor and a smile of nine amber LEDs lights up"></a>
  <img src="assets/ethereal-smile/workbench.jpg" width="52%" alt="The open 3D-printed enclosure, speaker and soldered circuit board on the workbench">
</p>

<p align="center"><a href="assets/ethereal-smile/demo.mp4"><strong>Watch the prototype with sound</strong></a> · 5 seconds · MP4</p>

Hold your hand just above the sensor, then slowly lift it. The smile grows brighter and the pitch rises. Lift your hand out of range and the face goes dark, leaving the speaker silent.

## Inside the enclosure

A **Raspberry Pi Pico (RP2040)** reads the distance to your hand from a **VL53L0X** time-of-flight sensor over I²C. The same measurement drives two PWM outputs. One controls the brightness of nine amber LEDs together. The other generates a tone that a **PAM8403** amplifier sends to the speaker.

I modeled the enclosure in OpenSCAD and printed it in PLA. The photo shows the speaker and hand-soldered board before assembly.

## Firmware

The firmware is written in C using the Raspberry Pi Pico SDK and CMake. In the archived configuration, brightness and pitch rise together from 5 to 50 cm. The tone climbs from 50 to 256 Hz. Both outputs hold at their maximum until the 60 cm cutoff.

| Source | Role |
| --- | --- |
| [main.c](src/main.c) | Reads the sensor and updates both outputs |
| [config.h](src/config.h) | Defines GPIO pins, distance thresholds and pitch limits |
| [utils.c](src/utils.c) | Maps distance to LED brightness and tone frequency |

> **Firmware disclaimer**  
> I believe this is the firmware revision used in the video. The original prototype is no longer assembled, so I haven't been able to verify this exact revision on the hardware.

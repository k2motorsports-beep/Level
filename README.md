# Trailer Level

Install and usage manual for `trailer_level.html` (and the optional `level_page.h`) · December 17, 2026

## Contents

- [1. What it does](#1-what-it-does)
- [2. What you need](#2-what-you-need)
- [3. Installing on the tablet](#3-installing-on-the-tablet)
- [4. Mounting the tablet](#4-mounting-the-tablet)
- [5. Setup: measurements and settings](#5-setup-measurements-and-settings)
- [6. Calibrating (Set zero)](#6-calibrating-set-zero)
- [7. Reading the screen](#7-reading-the-screen)
- [8. Leveling at a campsite](#8-leveling-at-a-campsite)
- [9. Voice cues and beeps](#9-voice-cues-and-beeps)
- [10. How the readings respond](#10-how-the-readings-respond)
- [11. Keep screen on, full screen, demo mode](#11-keep-screen-on-full-screen-demo-mode)
- [12. Troubleshooting](#12-troubleshooting)
- [Appendix A (optional): serving the page from an Arduino or ESP32](#appendix-a-optional-serving-the-page-from-an-arduino-or-esp32)
- [Appendix B (optional): Chrome flag for a board address](#appendix-b-optional-chrome-flag-for-a-board-address)

## 1. What it does

Trailer Level turns an Android tablet into a two-way level for your trailer. It reads the tilt sensor already built into the tablet and tells you how much to raise the driver or curb side and how far to raise or lower the tongue jack. **No extra hardware is needed.** It can also talk you through it in Bluetooth earbuds, so you can level alone.

All settings and the calibration are saved in the tablet's browser, so they survive a reload or a restart.

![The Trailer Level screen](images/screenshot.png)

*The Trailer Level screen (shown here in demo mode, which is why the box border is orange and dashed).*

## 2. What you need

- **Android tablet** with a current Chrome. Almost every tablet has the needed accelerometer.
- **The file** `trailer_level.html`.
- **A rigid mount** that holds the tablet in exactly the same spot every time. Movement after calibration shows up as false tilt.
- **A tape measure** for the wheel track and the jack distance.
- **Leveling blocks or ramps** and wheel chocks.
- **Either** level ground for a one-time calibration, **or** a bubble level or phone level app to measure the angles where you are parked.
- **Optional:** Bluetooth earbuds for voice cues.
- **Optional:** an Arduino UNO R4 WiFi or ESP32 board, only if you want the page served from the trailer (Appendix A).

## 3. Installing on the tablet

Installing means getting `trailer_level.html` open in Chrome at a **secure address**: an `https://` website or `localhost` on the tablet itself. Chrome only shares the tilt sensor with secure pages. On any other address the page shows an orange box saying *"Tilt sensor is blocked on this address"*.

### Option 1: an HTTPS website (easiest)

1.  Upload `trailer_level.html` to any static HTTPS host. With a free GitHub account: create a repository, upload the file, then under **Settings > Pages** choose **Deploy from a branch** and the `main` branch. The address becomes `https://<your-name>.github.io/<repository>/trailer_level.html`.
2.  Open that address in Chrome on the tablet.
3.  In Chrome's menu (⋮) tap **Add to Home screen** (or **Install app**) for a one-tap icon.

This needs internet the first time. Chrome usually keeps the page cached, but the page has no offline mode of its own, so it may not open at a campsite with no signal. If that matters, use Option 2.

### Option 2: a local server app on the tablet (works offline)

1.  Copy `trailer_level.html` onto the tablet, for example into `Download/TrailerLevel`.
2.  Install a local web server app from the Play Store (search "simple HTTP server"; any free app that serves a folder will do). Point it at that folder and start it.
3.  In Chrome open `http://localhost:<port>/trailer_level.html`, using the port the app shows (often 8080). Use `localhost` or `127.0.0.1`, not the tablet's Wi-Fi address; only those two count as secure.
4.  Tap **Add to Home screen** in Chrome's menu.

The server app has to be running when you open the page. Many of these apps have a start-on-boot setting.

### Option 3: open the file directly (may not work)

Tapping the file in the Files app can open it in Chrome. Whether Chrome then allows the tilt sensor varies by tablet and Chrome version. If you see the orange box or the demo message, use Option 1 or 2.

### Check that it works

Tilt the tablet by hand. The status line should change from *"Waiting for tilt sensor…"* to a reading, the bubble should move, there should be no orange warning box, and the border around the trailer picture should be solid gray (not orange dashed).

> **Tip:** Settings and calibration are saved per address. If you later open the page from a different address, set it up and calibrate again there. Turning off Android's **Auto-rotate** keeps the screen from jumping around; it does not change the readings.

## 4. Mounting the tablet

Mount the tablet so it cannot shift, then tell the page how it sits in **Setup > Tablet mounting** and the direction box beside it. If the direction is wrong, the sides or the tongue read backwards.

> **Note:** Changing **Tablet mounting** erases your zero, any entered angles and any learned front. Pick the mounting first, then calibrate.

### Lying flat, screen up

Choose **Lying flat, screen up**. The direction box is labeled **Top of screen points toward**:

| Top edge of the tablet points toward | Choose        |
|--------------------------------------|---------------|
| The hitch                            | Front (hitch) |
| The back door                        | Rear          |
| The driver's side wall               | Driver side   |
| The curb (door) side wall            | Curb side     |

### Upright on a wall, square to the trailer

Choose **Upright on a wall**. The direction box is labeled **Screen faces toward** (the way the glass faces, away from the wall):

| Tablet is on the | Screen faces           | Choose        |
|------------------|------------------------|---------------|
| Front wall       | toward the back        | Rear          |
| Rear wall        | toward the hitch       | Front (hitch) |
| Driver-side wall | toward the curb side   | Curb side     |
| Curb-side wall   | toward the driver side | Driver side   |

Portrait or landscape doesn't matter on a wall; the page works out which edge is up.

### On an angled wall (V-nose): Learn front

Choose **Upright on a wall** and **At an angle (V-nose wall): learn it** (the starting setting). The page learns the front direction from a real tilt:

1.  Set zero first, either on level ground (section 6) or with **Set zero from these angles**.
2.  Raise the tongue jack until the nose is a few inches high, at least about 1.5°. With 180 in from axle to jack, that is about 5 in at the jack.
3.  Open **Setup**, tap **Learn front (nose raised)** and hold still for the 3-second countdown.
4.  Lower the jack again. The line under the buttons ends with *"Front direction learned."*

If you see *"Not enough tilt"*, raise the nose further and try again. Picking any of the four fixed directions afterward forgets the learned front.

## 5. Setup: measurements and settings

Open **Setup** and replace the starting values with your trailer's. Every field saves as soon as you change it.

| Setting                                                                                  | Starting value | What it does / what to enter                                                                                                                                                  |
|------------------------------------------------------------------------------------------|----------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Axles                                                                                    | Single axle    | **Single** or **Dual (tandem)**. Dual shows four tires in the picture and changes where you measure the jack distance (below).                                                |
| Units                                                                                    | Inches         | Inches show amounts to the nearest 1/8 in; centimeters to 0.1 cm. Switching converts the tolerance, track and jack numbers for you.                                           |
| Smoothing                                                                                | Medium         | How much the reading is steadied once you are close to level: **Light** (about 0.6 s, quick), **Medium** (about 1.5 s), **Heavy** (about 3 s, steadiest). See section 10.     |
| Level when within                                                                        | 0.25 in        | How close counts as level, as a lift amount at the wheels or jack, not in degrees. Use 0.125 in if your fridge needs it tighter.                                              |
| Wheel track, tire center to tire center                                                  | 80 in          | Across the trailer, from the center of the left tire tread to the center of the right one.                                                                                    |
| Axle center to tongue jack *(single)* / Tongue jack to midway between the axles *(dual)* | 180 in         | Along the trailer, from the tongue jack foot to the axle center, or on a tandem to the point halfway between the two axles (the trailer pivots there when you work the jack). |

### Where to measure

- **Track (single or dual):** center of the left tire to center of the right tire, on the same axle.
- **Jack distance, single axle:** tongue jack to the center of the axle (the hub center).
- **Jack distance, dual axle:** tongue jack to the midpoint between the two hub centers.
- **Dual axle leveling:** when you raise a low side, put blocks or a ramp under **both** tires on that side.

The page turns angles into lift amounts: side lift = track × tan(side angle); tongue lift = jack distance × tan(front-to-back angle). For an 80 in track, 1° of side tilt is about 1 3/8 in; for 180 in to the jack, 1° of nose tilt is about 3 1/8 in. Wrong measurements give wrong lift amounts, but the angles and bubble stay correct.

The **Voice cues** settings are covered in section 9.

## 6. Calibrating (Set zero)

Calibration tells the page what "level" looks like for your mount. Do it once after mounting, and again whenever the tablet or mount moves. It is saved and survives restarts.

### Method 1: on level ground

1.  Park on ground you know is level. Check with a carpenter's level on the floor inside, both ways, and adjust until level.
2.  Close doors and get out, so nobody's weight rocks the trailer.
3.  Tap **Set zero (on level ground)**. The line under the buttons counts down *"Hold still… 3, 2, 1"*.
4.  It then reads *"Zero is set from your level-ground calibration."* Both angles now read 0.0°.
5.  On a V-nose wall, go on to Learn front (section 4).

### Method 2: No level spot? Set zero from known angles

If you can't find level ground, measure how the trailer sits right now and tell the page.

1.  Put a bubble level or a phone level app on the trailer floor. Read the **front-to-back** angle and whether the nose is high or low, and the **side-to-side** angle and which side is high.
2.  In **Setup**, under **No level spot?**, enter the front-to-back degrees and pick **Nose high** or **Nose low**; enter the side-to-side degrees and pick **Curb side high** or **Driver side high**.
3.  Tap **Set zero from these angles** and hold still for the countdown.
4.  The line reads *"Zero is set from the angles you entered."* The display should now show the angles you measured.
5.  On a V-nose wall, do Learn front after this. Until then it says *"Angles saved. Now raise the nose a few inches and tap Learn front."*

Angles over 15° are refused as probably wrong. The result is only as good as your measurement, so use the most accurate level you have; a 0.1° error is about 1/8 in across an 80 in track.

### Clear zero

**Clear zero** removes either kind of calibration. The page then assumes the tablet sits exactly square to the trailer (*"No zero set"*). It keeps a learned front; changing **Tablet mounting** erases everything.

## 7. Reading the screen

The picture is always a top view with the hitch at the top, driver side on the left and curb side on the right, however the tablet is mounted. Orange means adjust; green means level.

| Part of the screen                              | What it shows                                                                                                                                                                                                                                                                                      |
|-------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Bordered picture box                            | The trailer drawing sits in a box with a solid gray border. It sizes itself to fit the longest amount text. You can scroll the page normally by swiping, even on the box. Only in demo mode does the box grab touch, and then its border turns **orange and dashed**; scroll from outside the box. |
| Bubble                                          | Moves toward the **high** side, like a real level. Reaches the edge of the vial at 4°. Ring is green when level, orange otherwise.                                                                                                                                                                 |
| Dashed circle (bullseye)                        | The target. Centered between the axles on a tandem.                                                                                                                                                                                                                                                |
| Amount beside a side                            | Bold amount with *"raise here"* under it, on the low side. Shows **Level** on both sides when side to side is level.                                                                                                                                                                               |
| Amount by the tongue jack                       | *"Raise …"* or *"Lower …"* with *"tongue jack"* under it, or **Level**.                                                                                                                                                                                                                            |
| **Level both ways / Front to back only** switch | See below.                                                                                                                                                                                                                                                                                         |
| Status line                                     | The one next step: side first, then tongue, then **Level** (or **Level front to back**). Ends in "(demo)" in demo mode.                                                                                                                                                                            |
| Side to side / Front to back boxes              | Angles in degrees, which side is high, and whether the nose is high or low.                                                                                                                                                                                                                        |
| Line under the buttons                          | Calibration state and the countdown during Set zero and Learn front.                                                                                                                                                                                                                               |

### Display limits: 6 in and 30 in

The largest amounts shown are **6 in** for a side and **30 in** for the tongue jack. Beyond that the screen shows *"over 6 in"* or *"over 30 in"* and the voice says *"more than…"*. More than 6 in of blocks means you should move the trailer to a better spot rather than stack higher.

### Level both ways / Front to back only

- **Level both ways** (default): side to side first, then the tongue jack.
- **Front to back only**: only the tongue jack matters, for example on a quick stop where you won't block the wheels. The side amounts are hidden, the side box is grayed out and reads *"Side to side (not leveling)"*, the bubble moves only front to back, the status line ends at *"Level front to back"*, and voice cues talk only about the tongue jack.

## 8. Leveling at a campsite

1.  **Open the page.** Tap **Keep screen on**. Working alone? Pair earbuds and tap **Start voice cues** (section 9).
2.  **Choose the mode.** **Level both ways** for a full setup; **Front to back only** if you're just using the tongue jack.
3.  **Read the side.** The status line says, for example, *"Raise the curb side 1 3/8 in"*; the same amount appears beside that side with *"raise here"*.
4.  **Raise the low side** while still hitched. Pull forward, set blocks or a ramp about that high under the low-side tire (both tires on a tandem), and back on.
5.  **Check again** until both sides show **Level** and the status line moves to the tongue.
6.  **Chock and unhitch.**
7.  **Run the tongue jack** until the jack amount shows **Level**. The status line reads **Level** in green.
8.  **Stabilizers last.** Lower them only to firm contact. They steady the trailer and are not for lifting.

If the side changes a little while you work the jack, that's normal on uneven ground. Adjust whichever the status line asks for.

## 9. Voice cues and beeps

Voice cues speak the directions so you can level without looking at the tablet. Sound goes to whatever the tablet uses for audio, so **pair your Bluetooth earbuds with the tablet first**.

1.  Pair the earbuds in Android's Bluetooth settings.
2.  Tap **Test earbuds**. You should hear a chime and *"Testing. If you hear this in your earbuds, you are set."*
3.  Tap **Start voice cues**. You hear *"Voice cues on."* and then the first direction. This also turns on Keep screen on.
4.  Tap **Stop voice cues** when done.

### What you hear

- What to do and how far, e.g. *"Raise the curb side, 1 and 3 eighths inches."*
- Updated amounts as you work, rounded to whole inches when far off, quarters within 4 in, eighths within 1.5 in.
- **Closing-in beeps** inside 1.5 in, getting faster as you near level.
- At level, a **chime and "Stop."**, then the next step, e.g. *"Stop. Side to side is level. Next, lower the tongue jack, 3 inches."*
- If you go past level: *"Too far."* and which way to go back.
- When everything is done: *"Trailer is level."*

### Voice cue settings (the Voice cues panel)

| Setting         | Choices                                                                                                                                                        |
|-----------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Talk me through | **Side to side, then tongue** (default), **Side to side only**, or **Tongue jack only**. In **Front to back only** mode it always talks about the tongue jack. |
| Sounds          | **Voice and closing-in beeps** or **Voice only** (the level chime still plays).                                                                                |
| Speaking speed  | Slower, Normal, Faster.                                                                                                                                        |
| Remind me every | 10 seconds, 20 seconds (default), or Only when it changes.                                                                                                     |

> **Note:** Keep the screen on. Android stops the page's sound when the screen turns off. The page plays a near-silent tone to keep Bluetooth awake so the first word isn't clipped.

## 10. How the readings respond

The page balances a steady display against quick response, automatically:

- **Fast when far off.** While the bubble is outside the dashed bullseye, the reading settles in about a quarter second, so big moves show right away.
- **Steady when close.** Once the bubble is inside the bullseye, your **Smoothing** setting takes over (Light 0.6 s, Medium 1.5 s, Heavy 3 s). The two blend smoothly as you cross the edge.
- **Near-instant past the limits.** As a side passes 4 in toward 6 in, or the tongue passes 25 in toward 30 in, response speeds up to almost instant. Below 4 in and 25 in the normal speeds return.
- **Shake rejection.** Sudden jolts (a jack bump, someone stepping in) are ignored instead of counted as tilt.
- **No flicker.** Changes under 0.04° are held back, but a small offset that stays put for about a second is let through.
- **Level holds (hysteresis).** Once a direction reads **Level**, it stays Level until it drifts to 1.5 times your tolerance (with 1/4 in, until about 3/8 in). Voice cues use the same idea, waiting a moment before announcing level or not level, so it doesn't flip back and forth while you work the jack.

Still too jumpy? Set Smoothing to Heavy and keep people still inside. Too slow near level? Set it to Light.

## 11. Keep screen on, full screen, demo mode

**Keep screen on** stops the tablet from dimming and locking while the page is open; the button changes to *"Screen stays on"* and it turns back on by itself when you return to the page. If it says *"Screen lock not available"*, the page isn't on a secure address (section 3).

**Full screen** hides Chrome's and Android's bars. Tap it again, or swipe in from an edge and use Back, to leave.

**Demo mode** starts when the page gets no tilt data for 2.5 seconds, for example on a laptop or when the sensor is blocked. The page says *"No tilt sensor found here, so this is a demo"*, the picture border turns orange and dashed, and you drag inside the box to tilt the trailer up to 4° each way. **Set zero** in demo mode just recenters the bubble. Demo mode ends as soon as real data arrives. On a tablet, demo mode almost always means the page isn't on a secure address.

## 12. Troubleshooting

| What you see                                         | Likely cause                                                        | Fix                                                                                             |
|------------------------------------------------------|---------------------------------------------------------------------|-------------------------------------------------------------------------------------------------|
| Orange box: "Tilt sensor is blocked on this address" | Plain `http://` or file address                                     | Open the page from https or localhost (section 3). If a board serves it, see Appendix B.        |
| "No tilt sensor found here, so this is a demo"       | No tilt data for 2.5 s                                              | Check for the orange box. If none, close and reopen Chrome.                                     |
| Page scrolls when I drag on the picture              | Normal                                                              | The box only grabs touch in demo mode. With a working sensor, tilt the tablet, not the picture. |
| "Setup needed: on level ground, tap Set zero"        | V-nose mode, no zero yet                                            | Set zero on level ground, or use No level spot. Then Learn front.                               |
| "Setup needed: raise the nose and tap Learn front"   | V-nose mode, front not learned                                      | Do Learn front (section 4).                                                                     |
| "Check setup: mounting and direction don't match"    | E.g. Lying flat chosen for a wall-mounted tablet                    | Pick the matching mounting and direction, then calibrate again.                                 |
| Driver/curb swapped, or nose high shows as low       | Wrong direction picked                                              | Recheck section 4. In V-nose mode, redo Learn front with the nose **raised**.                   |
| Steady tilt on ground you know is level              | Mount moved, or zero set on uneven ground or from inaccurate angles | Set zero again.                                                                                 |
| Readings jumpy                                       | Light smoothing, or people moving inside                            | Smoothing: Medium or Heavy. Keep still.                                                         |
| Readings slow to settle near level                   | Heavy smoothing                                                     | Smoothing: Light or Medium.                                                                     |
| Shows "over 6 in" or "over 30 in"                    | Beyond the display limit                                            | Move to flatter ground or reposition the trailer.                                               |
| Lift amounts consistently too big or small           | Track or jack distance wrong, or wrong axle setting                 | Measure again (section 5). On a tandem, measure the jack distance to midway between the axles.  |
| "Angles over 15° look wrong"                         | Entered angle too large                                             | Recheck your bubble level reading.                                                              |
| "Not enough tilt. Raise the nose more"               | Under about 1.5° during Learn front                                 | Raise the jack further and try again.                                                           |
| "Not enough sensor data, try again."                 | Sensor stopped during the hold                                      | Keep the page in front and screen on, then retry.                                               |
| No voice in earbuds                                  | Earbuds not paired to the tablet, volume low, or screen went off    | Pair, raise media volume, tap Test earbuds, keep the screen on.                                 |
| "This browser has no speech voice"                   | No text-to-speech engine                                            | Install or enable Speech Services by Google in Android settings. Beeps still work.              |
| Voice says level, then not level, repeatedly         | Right at the edge of the tolerance                                  | Raise the tolerance slightly, or use heavier smoothing.                                         |
| Settings and zero are gone                           | Opened from a different address, or site data cleared               | Use the same address every time; set up again.                                                  |
| "Screen lock not available"                          | Page not on a secure address                                        | Fix the address; meanwhile raise Android's screen timeout.                                      |

## Appendix A (optional): serving the page from an Arduino or ESP32

You don't need this to use Trailer Level. It is for anyone who wants a small Wi-Fi board in the trailer to serve the page. The board has no sensor of its own; the tablet still does the sensing. `level_page.h` holds the same page as `trailer_level.html` plus a `sendLevelPage(client)` function that sends it with a `200 OK` header in 1 KB chunks. It works with the `WiFiClient` of the UNO R4 WiFi (WiFiS3) and the ESP32.

1.  Install Arduino IDE 2.x. In **Tools > Board > Boards Manager** install **Arduino UNO R4 Boards** or **esp32 by Espressif Systems**. Select the board and port.
2.  **File > New Sketch**, save as `TrailerLevel`, and copy `level_page.h` into that sketch folder.
3.  Replace `TrailerLevel.ino` with the example below, change the network name and password (8+ characters), and upload.
4.  Open **Serial Monitor** at 115200 baud for the address, then do Appendix B on the tablet.

The example makes the board its own Wi-Fi network, so its address is always `http://192.168.4.1` and it works with no router.

### UNO R4 WiFi

``` cpp
#include <WiFiS3.h>
#include "level_page.h"

const char SSID[] = "TrailerLevel";
const char PASS[] = "change-me-123";   // 8 characters or more
WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  if (WiFi.beginAP(SSID, PASS) != WL_AP_LISTENING) {
    Serial.println("Could not start the access point");
    while (true) {}
  }
  delay(2000);
  server.begin();
  Serial.print("Open http://");
  Serial.print(WiFi.localIP());
  Serial.println("/level");
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;
  client.setTimeout(2000);
  String requestLine = client.readStringUntil('\n');
  while (client.connected()) {            // skip the rest of the headers
    String h = client.readStringUntil('\n');
    if (h.length() <= 1) break;
  }
  if (requestLine.startsWith("GET /level") || requestLine.startsWith("GET / ")) {
    sendLevelPage(client);
  } else {
    client.print(F("HTTP/1.1 404 Not Found\r\nConnection: close\r\n\r\n"));
  }
  delay(5);
  client.stop();
}
```

### ESP32

Same `loop()` as above; only the includes and `setup()` change.

``` cpp
#include <WiFi.h>
#include "level_page.h"

const char SSID[] = "TrailerLevel";
const char PASS[] = "change-me-123";
WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  WiFi.softAP(SSID, PASS);
  server.begin();
  Serial.print("Open http://");
  Serial.print(WiFi.softAPIP());
  Serial.println("/level");
}
// loop() is the same as the UNO R4 example
```

Already have a sketch? Add `#include "level_page.h"` and, in your request handler, `if (requestLine.startsWith("GET /level")) { sendLevelPage(client); }`. With the ESP32 `WebServer` library use `server.on("/level", []{ server.send(200, "text/html", LEVEL_HTML); });` instead.

To join a trailer router instead, use `WiFi.begin("Network", "Password")` and reserve the board's address in the router, so the Chrome flag keeps matching. These example sketches have not been compile-tested; an error is most likely in the Wi-Fi setup lines, not in `level_page.h`.

## Appendix B (optional): Chrome flag for a board address

Only needed when the page comes from a board over plain `http://`.

1.  Join the tablet to the board's Wi-Fi (`TrailerLevel`) and open `http://192.168.4.1/level`. If Android asks whether to stay on a network with no internet, choose to stay.
2.  In Chrome's address bar open `chrome://flags/#unsafely-treat-insecure-origin-as-secure`.
3.  Under **Insecure origins treated as secure**, type `http://192.168.4.1` (no `/level`, no trailing slash).
4.  Set it to **Enabled** and tap **Relaunch**.
5.  Reopen the page. The orange box should be gone and the bubble should move.

Chrome updates occasionally reset flags; if the orange box returns, repeat these steps.

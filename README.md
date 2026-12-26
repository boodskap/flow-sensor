# Flow Sensor

A small solar water flow sensor for homes that you can print and build yourself. It counts the pulses of an ordinary water meter, shows how much water you used in the last 24 hours, and warns when water never stops running, which often means a leak. It sends by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway.

![The flow sensor strapped to a pipe beside a water meter](docs/images/hero.jpg)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Daily use.** Litres in the last 24 hours, the flow now, and a total that you can match to the meter's dial.
- **Finds leaks.** In a home without a leak the water stops for a while each day, mostly at night. If it did not stop for an hour in a whole day, the sensor reports a leak.
- **Notices a tap left open.** When a single use passes 500 litres it warns within seconds, without waiting for the next report.
- **Fits any pipe.** The meter comes in ½, ¾ or 1 inch. The sensor stays the same, and its mount holds pipes from 15 to 34 mm across.
- **Runs on sunlight.** The meter's contact needs no power, so a 500 mAh battery and a small solar panel are enough.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass readings on to [Boodskap](https://boodskap.io), an IoT platform, or a LoRaWAN gateway. You can switch later without opening the sensor.

```mermaid
flowchart LR
  M[Water meter] -- pulses, 2 wires --> A[Flow sensor]
  A -- LoRa --> R[Home receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[How it fits together](#how-it-fits-together) · [Choosing the meter](#choosing-the-meter) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly-and-mounting) · [Setting it up](#setting-it-up) · [How it finds a leak](#how-it-finds-a-leak) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging)

## How it fits together

![Cutaway of the flow sensor on a pipe, with its cable running to the water meter](docs/images/cutaway.png)

![Exploded view of the flow sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the cable's path is only an example.

## Choosing the meter

Buy a multi-jet water meter **with pulse output**. Ask the seller for:

- a **reed contact or open collector** with two wires. Do not use one that puts out a voltage, and do not use a low-cost turbine sensor such as the YF-S201: it needs power all the time.
- **1 litre per pulse** if you can get it. 10 litres per pulse works too, with coarser readings.
- the size of your pipe.

**Where it goes matters.** To see what the home uses, fit the meter in the pipe that leaves the overhead tank. In the supply that fills the tank it only sees the filling.

**Water from an overhead tank has little pressure**, and a small meter takes some of it. These are the largest losses that the usual meter rating allows (0.63 bar at the meter's rated flow), worked out for 20 litres a minute:

| Meter | Rated flow | Loss, as height of water |
|---|---|---|
| ½ inch, 15 mm | 2.5 m³/h | up to about 1.5 m |
| ¾ inch, 20 mm | 4 m³/h | up to about 0.6 m |
| 1 inch, 25 mm | 6.3 m³/h | up to about 0.25 m |

So choose 1 inch for a pipe from an overhead tank. The pictures and the settings here assume 1 inch. For a pump or mains line, ¾ inch is usually enough.

## Parts and cost

The sensor costs about **₹2,000** in parts, plus about ₹400 for printing and assembly materials. **The meter comes on top, about ₹1,250 to ₹4,750 for 1 inch.** Prices are before delivery, seen in December 2026, so check them before you order. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Sensor** | | **1,985** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| Resistors 470 kΩ and 1 kΩ, capacitor 10 nF | 1 each | 10 (est.) |
| **Printing and assembly** | | **400 (est.)** |
| ASA filament, about 100 g; M2.5 screws: 14 mm (3 for the tray, and 4 more with the shelf), 10 mm (8, or 4 with the shelf), 12 mm countersunk with nuts (4); two outdoor cable ties up to 7.5 mm wide and a small one for the boards; neutral-cure silicone, foam tape, thin wire, heat-shrink | | 400 |
| **Meter, 1 inch, with pulse output** | 1 | **1,250 to 4,750** |

Sellers' listings for the meter, as examples: [Flowtech 25 mm, pulse of 1 or 10 litres as an option, ₹1,250](https://www.indiamart.com/proddetail/heavy-duty-multijet-water-meter-with-brass-registration-box-21131553548.html) and [Kranti 25 mm, pulse as an option, ₹4,750](https://www.indiamart.com/proddetail/25mm-kranti-water-meter-21840594055.html). The option may cost more than the listed price, and we have not bought either.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. [`all_printed_parts.3mf`](hardware/all_printed_parts.3mf) holds everything on one plate, **including both mounts**, so remove the one that you do not need. [The STEP file](hardware/flow_sensor.step) is there for changes in CAD.

| File | Copies | |
|---|---|---|
| `pipe_saddle` | 1 | For a **level pipe** |
| `shelf_mount` | 1 | For an **upright pipe or a wall**. Print this one or the saddle |
| `base`, `tray`, `hood`, `sunshade`, `wire_sleeve` | 1 each | The housing, shared with other sensors |
| `spacer_print_4` | 4 | Print solid |

Use ASA for the sun, a 0.4 mm nozzle, 0.2 mm layers, 4 walls and 30% infill. **Print the mount, saddle or shelf, with 6 walls and 50% infill:** it carries the load. Both mounts keep the solar panel facing up.

> **Printed a shelf before 25 December 2026, 16:30 UTC?** Do not use it. That one was 6 mm thick, had no cheeks under it, and was too weak in a simulation. Print the new one. A saddle printed with 4 walls and 30% infill also fell short of our goal, so print it again with the settings above.
>
> The hood is 3 mm taller since then. An old one still fits a hand-wired sensor if it closes without pressing, but not the circuit board.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/flow_sensor_wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| 470 kΩ | Between 3V3 and D6 |
| 10 nF | Between D6 and GND |
| 1 kΩ | Between D6 and the meter's first wire |
| Meter's second wire | GND |

If the meter's wires are marked, − goes to GND. The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#flow-sensor).

This board can replace the wiring above. The radio boards are the same bought ones, simplified in the pictures, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/flow_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, [the schematic](hardware/pcb/fabrication/flow_sensor_schematic.pdf), [the files for the board maker](hardware/pcb/fabrication/flow_sensor_gerbers.zip), [the parts list](hardware/pcb/fabrication/flow_sensor_parts_list.csv) and the placement file. Order 2 layers, 1.6 mm, with a lead-free finish. Fill in the shop's part numbers yourself, and check each part's direction in the maker's preview.

**What differs from the wiring above**

- A transistor (Q1) protects the XIAO from a reversed battery. Check the plug with a meter all the same.
- Two capacitors (C1 and C2) steady the radio board's supply.
- A surge protection chip (U3, USBLC6-2SC6) sits right at the meter cable's plug. It is meant to take static and the spikes that distant lightning puts on the cable. It does not help against a direct or near strike. The hand wiring does not have it.
- The two radio boards sit side by side. Never plug them onto each other here.

| Socket | Plug | For |
|---|---|---|
| BATTERY | JST PH, 2 pins | The battery. The plug pair in the parts list above is another type |
| SOLAR | JST XH, 2 pins | The panel |
| HEAT SW | JST XH, 3 pins, the outer two used | The heat switch, either way round |
| METER | JST XH, 4 pins, the outer two used | The meter's cable. If its wires are marked, − goes to − |

**Building it**

1. Solder the small parts, or have the board maker do it, then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, and solder the 14 pins and the two wires.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. **Cut everything below the board to 2 mm or less, and stick insulating (Kapton) tape over the tray's steel screw heads.** Two of them lie under the board, about 0.3 mm from the nearest pins, and a long pin there could cause a short.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB first, without the battery, and load the program. Then unplug USB, check the battery's polarity, and plug it in.

In the assembly below, screw the tray down first (step 6). Then:

- Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. Use no screws and no cable ties for it: the battery is right below, and the tray's slots do not suit the board.
- Stick a pad of soft foam, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. The closed hood then keeps the board down. The gap to the roof is 5.7 mm in the 3D model. Measure yours, and take foam that is 1 to 1.5 mm thicker, so that it only touches lightly.

The board needs the hood from this repository in its present height (38.4 mm as printed), which is 3 mm taller than the first one. Measure your kit before you order: the height of the LoRa board's sockets and the length of its pins are our estimates.

To make this a product, the next step is one board with its own certified radio module.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/flow_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

**Test it on the table:** touch the meter's two wires together ten times, about once a second. The next report should show 10 litres used. A meter that is not in a pipe can be tried by blowing through it gently.

## Assembly and mounting

1. Have a plumber fit the meter: level, dial up, arrow with the flow, and with a stop valve before it.
2. **On a level pipe**, push two cable ties through the saddle's tunnels and lay the meter's cable in its groove, end through the base's hole. Screw the saddle to the base from below with four M2.5 × 10 mm screws.
   **On an upright pipe or a wall**, screw the shelf to the base from below with four M2.5 × 14 mm screws (their heads go into the shelf's hollows) and lead the cable through its middle hole.
3. Screw the sunshade to the hood through the spacers with four M2.5 × 12 mm countersunk screws and nuts, and bond in the panel with its wires through the sleeve. Stick the LoRa antenna flat inside the hood's long wall.
4. Strap both boards to the tray with a cable tie through the two slots beside them (or build the [circuit board](#circuit-board)) and **finish all soldering now, before the battery goes into the case**: the panel, the heat switch, the meter's cable and the battery's socket. Tie a knot or a cable tie on the meter's cable inside, so that a pull does not reach the solder.
5. If the cell needs another plug, change it **one wire at a time**, so that its two bare ends can never touch.
6. Tape the battery to the base with the heat switch touching it. Screw the tray over them with three **M2.5 × 14 mm** screws. Shorter ones barely grip, and the boards could shift onto the battery.
7. **Check the battery's plus and minus with a multimeter before you plug it in.** JST plugs are sold with either wire order, and a reversed battery can destroy the board or start a fire. The plug's + must meet the wire to BAT+. Then plug it in and close the hood with four M2.5 × 10 mm screws. Seal the panel's edge, the wire sleeve, the screws and the cable's hole with neutral-cure silicone.
8. Strap the unit to the pipe, or put four 4 mm screws, about 40 mm long, into the wall with plugs that suit it. Choose a sunny place with the panel facing up, and let the cable hang in a loop below the unit so that rain drips off it.

Keep the cable under about 3 m and away from motor and mains wires.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Open the card's settings, give it a name, and check these:

| Setting | At first | What it does |
|---|---|---|
| **Reading multiplied by** (`scale_per_mille`) | 1000 | Thousandths of a litre for each pulse. **1000 for 1 litre, 10000 for 10 litres** |
| **Added to the reading** (`offset`) | 0 | Type the meter's dial in litres when you fit the sensor, and the total follows the dial |
| **Warn when one use passes** (`run_litres`) | 500 | Litres in one go before it warns. Set it above your largest normal use, such as watering the garden |
| **Quiet time expected each day** (`quiet_minutes`) | 60 | Minutes without water that every normal day has. Use 120 for a meter with 10 litres a pulse |
| **Time between readings** (`period_s`) | 600 s | How often it reports |

It reports:

| Name | Meaning |
|---|---|
| `used_24h_litres` | Water used in the last 24 hours |
| `leak` | The water did not stop for the quiet time in the last 24 hours |
| `left_on` | A single use passed the limit |
| `flow_lpm` | Flow now, in litres a minute |
| `total_litres` | All water since the start, plus the offset |
| `temperature_c` | Inside the sensor's housing |
| `battery_mv`, `charging`, `battery_low` | Its battery |

The receiver warns by itself when `leak` or `left_on` is yes, and can pass everything on to Boodskap, where each becomes a Signal. For use by calendar day, take the difference of `total_litres` from one midnight to the next.

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set scale_per_mille 10000`. Close the Serial Monitor and the sensor starts again with them. The 24 hours then begin anew.

## How it finds a leak

The sensor has no clock, so it does not look for "night". It remembers the last 24 hours in steps of 10 minutes and looks for the longest pause. That works in homes that sleep late, too.

- **After the start** it needs 24 hours before it can say anything about leaks.
- **A new leak** shows once the last quiet hour is more than a day old, so usually by the next morning. After the repair, the warning goes away when the water has rested for about an hour.
- **A single use** ends when no pulse comes for 5 minutes.
- **Dripping taps are too small.** A 1 inch mechanical meter may stand still below roughly 15 to 20 litres an hour. A running toilet cistern, an overflowing sump or a cracked pipe is what it can see.
- **False alarms** come from anything that draws water all day, such as a slow float valve or drip watering.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 15}` | `00 01 88 0E` | Minutes between readings, 1 to 720 |
| `{"scale_per_mille": 10000}` | `00 06 A0 9C 01` | 10 litres for each pulse |
| `{"quiet_minutes": 120}` | `00 0E F0 01` | Quiet time expected each day |
| `{"run_litres": 1000}` | `00 0F D0 0F` | Warn when one use passes 1,000 litres |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. Only a few early warnings may pass it. On a slow link it therefore reports less often than you asked.

## Limits and cautions

- **Not for billing, and not an alarm to rely on.** Reports can get lost, and nothing here shuts the water off.
- **The meter is a bought part.** Ask for one that is approved for drinking water. The sensor itself never touches the water.
- **Cold water only**, unless your meter is made for hot water.
- **Water hammer** or a pump that surges can move the meter to and fro on the contact and add a litre now and then.
- **A cut cable looks like no water.** If the use stays at 0 while taps run, check the cable.
- **The total** is saved every 6 hours and before a restart by USB. If the battery runs flat, up to 6 hours of the count can be lost.
- **Battery.** Do not use a swollen, dented or unprotected cell. The heat switch acts only on solar charging, not on USB charging.
- **Weather.** The housing sheds rain but is not sealed against standing water. Keep it off places that flood.
- **Strength is only simulated.** In a simulation at 60 °C, a typical ASA print of either mount held a brief 100 N push or pull on the case (about 10 kg) with a margin of at least 2: 3.2 for the shelf on a wall, 4.3 for the shelf on a pipe and 2.0 for the saddle. No print was tested, and a poorly bonded one can be much weaker. The simulation leaves out the screws, wall plugs, cable ties and the pipe. Don't mount the unit where it could fall on someone, and don't use it as a handle.
- **Range and battery life** have not been measured. The estimate is about 4 mAh a day with the home receiver, or roughly three months without sun. LoRaWAN over a long distance uses more.
- **Privacy.** Water use shows when a home is empty. Readings to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules. Selling these units would need equipment type approval.

## Packaging

![The open box from above, with the water flow sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 195 x 195 x 125 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/flow_sensor`](firmware/flow_sensor) | The program. `flow_sensor.ino` and `flow_math.h` are about water. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files. `source` holds the 3D design and the settings of the pictures above. `pcb` holds the circuit board |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.

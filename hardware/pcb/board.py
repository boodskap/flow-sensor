"""Flow sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The corner at the top left stays open for the wires that come up through the tray's opening at (-22, 14).
# The board lies on foam tape and is held down by a foam pad between the LoRa board and the hood
b = Board("flow_sensor", "Flow sensor board", version="0.2",
          outline=[(-17.9, -20), (34, -20, 4.5), (34, 20, 4.5), (-10.7, 20), (-10.7, 10.2, 0), (-17.9, 10.2)],
          notes=["Pins as in flow_sensor.ino: D6 meter contact (closed = LOW). D0 and D7 are free.",
                 "METER: contact between + and -. The two pins in the middle stay empty."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0=None, d6="PULSE", d7=None)
b.battery(plug=(-3.0, -10.5), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-6.7, 13.9), switch=(1.75, 13.9), zener=(16.7, -6.4), schottky=(20.3, -6.4), zener_rot=90, schottky_rot=90)
B = "Water meter's pulse contact"
b.jst("J4", "XH", 4, "METER", {1: "PULSE_IN", 2: None, 3: None, 4: "GND"}, (-1.6, 3.0), 0, {1: "+", 4: "-"}, B)
# Right at the plug, before any resistor: takes static and the spikes that lightning nearby puts on the cable
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "PULSE_IN", 2: "GND", 3: "PULSE_IN", 4: "PULSE_IN", 5: None, 6: "PULSE_IN"}, (-7.6, 1.6), 0, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", B)
b.res("R2", "470k", {1: "+3V3", 2: "PULSE"}, (6.0, -4.6), 90, block=B)
b.res("R3", "1k", {1: "PULSE", 2: "PULSE_IN"}, (-1.6, -4.0), 0, block=B)
b.cap("C3", "10nF", {1: "PULSE", 2: "GND"}, (3.0, -4.6), 90, block=B)
b.radio_caps(c10u=(28.5, -5.0), c100n=(24.6, -9.2), rot10=90)
run(b)

// Solar water flow sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a water meter with a pulse contact.
// Counts the meter's pulses while the chip sleeps, and works out the use of the last 24 hours, the
// flow and signs of a leak. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which
// every sensor product shares.
#include "flow_math.h"
#include "sensor_node.h"

// The meter's two wires go to this pin and to GND. A resistor on the board pulls the pin up: the
// chip's own pull-up would use 20 times as much while the contact is closed.
constexpr uint8_t PIN_METER = D6;

flow::PulseInput meter;
flow::FlowLog flowLog;

void onMeterChange() {
  const uint32_t now = millis();
  if (meter.change(digitalRead(PIN_METER) == LOW, now)) flowLog.pulse(now);
}

// ---------- The count, kept when the power goes ----------

struct SavedCount {
  uint32_t pulses;
  uint32_t inverse;  // ~pulses, to find damage
};
constexpr const char* COUNT_FILE = "/count";
constexpr uint32_t SAVE_EVERY_MS = 6UL * 3600 * 1000;  // not more often, to spare the flash

uint32_t pulsesBefore = 0;  // from before the last power-up
uint32_t savedPulses = 0, savedAt = 0;

void loadCount() {
  SavedCount saved;
  if (readFile(COUNT_FILE, &saved, sizeof(saved)) && saved.inverse == ~saved.pulses) pulsesBefore = saved.pulses;
  savedPulses = pulsesBefore;
}

void saveCount() {
  const uint32_t pulses = pulsesBefore + flowLog.pulses();
  if (pulses == savedPulses) return;
  const SavedCount saved = {pulses, ~pulses};
  if (!writeFile(COUNT_FILE, &saved, sizeof(saved))) return;
  savedAt = millis();
  savedPulses = pulses;
}

// ---------- What every sensor product has to give ----------

void prepareSensor() {
  pinMode(PIN_METER, INPUT);
  meter.begin(digitalRead(PIN_METER) == LOW, millis());
  flowLog.begin(millis());
  attachInterrupt(PIN_METER, onMeterChange, CHANGE);
}

bool countLoaded = false;
bool leftOn = false;      // as last measured
bool leftOnTold = false;  // the same, as the receiver knows it

bool tooMuchAtOnce() { return flow::litres(flowLog.largestUse(), setting(sensorlink::kScale)) >= setting(sensorlink::kRunLitres); }

void measure(sensorlink::Report& report, float chipC) {
  if (!countLoaded) loadCount();
  countLoaded = true;

  // No pulse may come in between while these are read.
  noInterrupts();
  const uint32_t now = millis();
  flowLog.update(now);
  const uint32_t pulses = pulsesBefore + flowLog.pulses();
  const uint32_t inDay = flowLog.pulsesInDay();
  const uint32_t perMinute = flowLog.milliPulsesPerMinute(now);
  const bool leak = flowLog.neverQuiet(setting(sensorlink::kQuietMinutes));
  leftOn = tooMuchAtOnce();
  interrupts();

  const int32_t perPulse = setting(sensorlink::kScale);  // thousandths of a litre
  // perMinute and perPulse are both in thousandths, and the flow is sent in hundredths.
  const int64_t flowNow = static_cast<int64_t>(perMinute) * perPulse / 10000;

  report.values.add(sensorlink::kUsed24h, flow::asReading(flow::litres(inDay, perPulse)));
  report.values.add(sensorlink::kLeak, leak);
  report.values.add(sensorlink::kLeftOn, leftOn);
  report.values.add(sensorlink::kFlow, flow::asReading(flowNow));
  report.values.add(sensorlink::kTotalLitres, flow::asReading(flow::litres(pulses, perPulse) + setting(sensorlink::kOffset)));
  report.values.add(sensorlink::kTemperature, lroundf(chipC * 10));

  if (report.batteryMv < BATTERY_SAVE_MV || millis() - savedAt >= SAVE_EVERY_MS) saveCount();
}

// A burst pipe or a tap left open is told at once, not at the next report.
bool reportNow() { return !leftOnTold && tooMuchAtOnce(); }

void reported(bool delivered) {
  if (!delivered) return;
  leftOnTold = leftOn;
  noInterrupts();
  flowLog.forgetLargestUse();
  interrupts();
}

void beforeRestart() {
  if (countLoaded) saveCount();
}

void setup() { beginNode(); }
void loop() { runNode(); }

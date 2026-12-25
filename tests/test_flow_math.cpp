// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include "../firmware/flow_sensor/flow_math.h"

using namespace flow;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
constexpr uint32_t kMinute = 60000, kHour = 60 * kMinute;

// Runs water from one time to another, with one pulse every so many milliseconds.
static void run(FlowLog& log, uint32_t from, uint32_t length, uint32_t everyMs) {
  for (uint32_t t = 0; t < length; t += everyMs) log.pulse(from + t);
}

// A day of a normal home: water from 6 to 23 o'clock, now and then, and once at 2 at night.
static void normalDay(FlowLog& log, uint32_t midnight) {
  log.pulse(midnight + 2 * kHour);
  for (int hour = 6; hour < 23; hour++) {
    for (int m : {3, 14, 26, 37, 48, 57}) run(log, midnight + hour * kHour + m * kMinute, 2 * kMinute, 10000);
  }
}

static void testInput() {
  PulseInput in;
  in.begin(false, 0);
  CHECK(in.change(true, 1000));  // closes and chatters
  CHECK(!in.change(false, 1002) && !in.change(true, 1004) && !in.change(false, 1005) && !in.change(true, 1006));
  CHECK(!in.change(false, 3000));  // opens and chatters
  CHECK(!in.change(true, 3003) && !in.change(false, 3004));
  CHECK(in.change(true, 5000));
  // A change so short that it is over before the pin is read
  CHECK(!in.change(false, 7000));
  CHECK(!in.change(false, 9000) && in.change(true, 9001));
  // Switched on while the contact is closed: that is no new pulse.
  in.begin(true, 0);
  CHECK(!in.change(true, 500) && !in.change(false, 900) && in.change(true, 1200));
  // Across the wrap of millis()
  in.begin(false, 0xFFFFFFF0u);
  CHECK(in.change(true, 40));
}

static void testDay() {
  for (const uint32_t start : {0u, 0xFFFFFFFFu - 20 * kHour}) {  // the second one wraps within the day
    FlowLog log;
    log.begin(start);
    run(log, start + 100, 10 * kMinute, 6000);  // 100 pulses
    CHECK(log.pulsesInDay() == 100 && log.pulses() == 100);
    log.update(start + 23 * kHour);
    CHECK(log.pulsesInDay() == 100);
    log.update(start + 25 * kHour);
    CHECK(log.pulsesInDay() == 0 && log.pulses() == 100);
    // A long empty time, longer than the log
    log.update(start + 24 * 20 * kHour);
    CHECK(log.pulsesInDay() == 0 && !log.neverQuiet(60) && log.quietMinutes() == 1430);
  }
}

static void testLeak() {
  FlowLog home;
  home.begin(0);
  for (int day = 0; day < 3; day++) {
    normalDay(home, day * 24 * kHour);
    home.update((day + 1) * 24 * kHour);
    CHECK(!home.neverQuiet(60));
  }
  // A running cistern: 30 litres an hour, at 1 litre and at 10 litres a pulse
  for (const uint32_t every : {2 * kMinute, 20 * kMinute}) {
    FlowLog leak;
    leak.begin(0);
    uint32_t t = 1000, warnedAt = 0;
    for (; t < 30 * kHour; t += every) {
      leak.pulse(t);
      if (!warnedAt && leak.neverQuiet(60)) warnedAt = t;
    }
    CHECK(warnedAt >= 23 * kHour && warnedAt <= 25 * kHour);
    leak.update(t + 30 * kMinute);
    CHECK(leak.neverQuiet(60));
    leak.update(t + 100 * kMinute);  // mended
    CHECK(!leak.neverQuiet(60));
  }
  // No verdict before a day has passed
  FlowLog fresh;
  fresh.begin(0);
  run(fresh, 0, 20 * kHour, kMinute);
  CHECK(!fresh.neverQuiet(60));
}

static void testUse() {
  FlowLog log;
  log.begin(0);
  run(log, 0, 30 * kMinute, 6000);  // 300 pulses in one go
  CHECK(log.largestUse() == 300);
  log.forgetLargestUse();
  run(log, 30 * kMinute, 10 * kMinute, 6000);
  CHECK(log.largestUse() == 400);  // still the same use
  log.update(50 * kMinute);
  CHECK(log.largestUse() == 400);  // over, but not told yet
  log.forgetLargestUse();
  CHECK(log.largestUse() == 0);
  // A large and then a small one, before anybody asked
  run(log, 60 * kMinute, 2 * kMinute, 6000);
  log.pulse(70 * kMinute);
  CHECK(log.largestUse() == 20);
  log.forgetLargestUse();
  CHECK(log.largestUse() == 1);
}

static void testRate() {
  FlowLog log;
  log.begin(0);
  log.pulse(1000);
  CHECK(log.milliPulsesPerMinute(1000) == 0);  // one pulse says nothing about speed
  log.pulse(7000);
  CHECK(log.milliPulsesPerMinute(8000) == 10000);
  CHECK(log.milliPulsesPerMinute(67000) == 1000);  // slowing down
  log.update(7000 + 6 * kMinute);
  CHECK(log.milliPulsesPerMinute(7000 + 6 * kMinute) == 0);
}

int main() {
  testInput();
  testDay();
  testLeak();
  testUse();
  testRate();
  CHECK(litres(250, 1000) == 250 && litres(3, 500) == 2 && litres(7, 10000) == 70 && litres(4000000, 100000) == 400000000);
  CHECK(asReading(5000000000LL) == INT32_MAX && asReading(-5) == -5);
  std::printf(failures ? "%d checks failed\n" : "Flow arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}

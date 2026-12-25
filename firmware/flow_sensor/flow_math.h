// Counting and leak rules of the flow sensor. It uses no Arduino code, so it can also be tested
// on a computer. The sensor has no clock: "a day" is always the last 24 hours.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace flow {

// Turns the closing and opening of the meter's contact into pulses. A contact chatters when it
// moves, so a closing counts only after the contact has been open for a while.
class PulseInput {
 public:
  static constexpr uint32_t kSteadyMs = 30;

  void begin(bool closed, uint32_t now) {
    closed_ = closed;
    ready_ = !closed;
    changedAt_ = now;
  }
  // Call at every change. Returns true for one new pulse.
  bool change(bool closed, uint32_t now) {
    if (!closed_ && now - changedAt_ >= kSteadyMs) ready_ = true;
    closed_ = closed;
    changedAt_ = now;
    if (!closed || !ready_) return false;
    ready_ = false;
    return true;
  }

 private:
  bool closed_ = false, ready_ = true;
  uint32_t changedAt_ = 0;
};

// Remembers the pulses of the last 24 hours, in steps of 10 minutes.
class FlowLog {
 public:
  static constexpr size_t kSteps = 144;
  static constexpr uint32_t kStepMinutes = 10;
  static constexpr uint32_t kStepMs = kStepMinutes * 60000;
  // Pulses closer together than this belong to one use of water.
  static constexpr uint32_t kSameUseMs = 5 * 60000;

  void begin(uint32_t now) {
    *this = FlowLog();
    stepStart_ = now;
  }

  void pulse(uint32_t now) {
    update(now);
    if (steps_[current_] < UINT16_MAX) steps_[current_]++;
    pulses_++;
    intervalMs_ = usePulses_ ? now - lastPulse_ : 0;
    lastPulse_ = now;
    usePulses_++;
    if (usePulses_ > largestUse_) largestUse_ = usePulses_;
  }

  // Moves on to the present. Has to be called at least once in some weeks.
  void update(uint32_t now) {
    while (now - stepStart_ >= kStepMs) {
      stepStart_ += kStepMs;
      current_ = (current_ + 1) % kSteps;
      steps_[current_] = 0;
      if (finished_ < kSteps - 1) finished_++;
    }
    if (usePulses_ && now - lastPulse_ > kSameUseMs) usePulses_ = intervalMs_ = 0;
  }

  // Pulses since power-up
  uint32_t pulses() const { return pulses_; }

  uint32_t pulsesInDay() const {
    uint32_t sum = 0;
    for (const uint16_t n : steps_) sum += n;
    return sum;
  }

  // Now, in thousandths of a pulse per minute. When the water slows down or stops, the wait for
  // the next pulse shows it.
  uint32_t milliPulsesPerMinute(uint32_t now) const {
    if (!intervalMs_) return 0;
    const uint32_t waited = now - lastPulse_;
    return 60000000UL / (waited > intervalMs_ ? waited : intervalMs_);
  }

  // Longest time without a pulse in the last day, in whole steps
  uint32_t quietMinutes() const {
    uint32_t longest = 0, now = 0;
    for (size_t back = finished_; back > 0; back--) {
      now = steps_[(current_ + kSteps - back) % kSteps] ? 0 : now + 1;
      if (now > longest) longest = now;
    }
    return longest * kStepMinutes;
  }

  // In a home without a leak nobody uses water for a while, mostly at night. If the last day had
  // no such quiet time, something is running all the time. Needs a whole day to tell.
  bool neverQuiet(uint32_t expectedMinutes) const {
    return finished_ == kSteps - 1 && quietMinutes() < expectedMinutes;
  }

  // Pulses of the largest single use since forgetLargestUse(), also when it is still going on
  uint32_t largestUse() const { return largestUse_; }
  void forgetLargestUse() { largestUse_ = usePulses_; }

 private:
  uint16_t steps_[kSteps] = {};
  size_t current_ = 0, finished_ = 0;
  uint32_t stepStart_ = 0, pulses_ = 0, lastPulse_ = 0, intervalMs_ = 0;
  uint32_t usePulses_ = 0, largestUse_ = 0;
};

// Pulses to litres. millilitres is what one pulse stands for.
inline int64_t litres(uint32_t pulses, int32_t millilitres) {
  return (static_cast<int64_t>(pulses) * millilitres + 500) / 1000;
}

// Fits a number into a reading.
inline int32_t asReading(int64_t v) { return v > INT32_MAX ? INT32_MAX : v < INT32_MIN ? INT32_MIN : static_cast<int32_t>(v); }

}  // namespace flow

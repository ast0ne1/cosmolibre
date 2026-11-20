#pragma once

#include <Arduino.h>

enum class TouchPad : uint8_t { None = 0, Left, Middle, Right };

enum class TouchEvent : uint8_t { None = 0, Press, Release, Hold };

struct TouchSample {
  TouchPad pad;
  TouchEvent event;
  uint16_t minA0;
  uint32_t durationMs;
  bool gpio2Low;
};

/** Capacitive top pads: A0 ladder + GPIO2 (see README › Hardware). */
class Touch {
 public:
  void begin();
  /** Poll ADC/GPIO; call frequently from loop(). */
  void update();
  /** True if an edge event is available; fills out and clears it. */
  bool poll(TouchSample &out);

  static const char *padName(TouchPad p);

  /**
   * A0 while no pad is touched, smoothed; -1 until the first reading. It sits
   * at 1024 on a charged cell. If it is the cell voltage (a guess, see README
   * › Not there yet), it falls as the battery runs down.
   */
  int idleA0() const { return idleA0x64_ < 0 ? -1 : (idleA0x64_ + 32) / 64; }
  /** Lowest idleA0() seen since boot; -1 until the first reading. */
  int idleA0Min() const { return idleA0Min_; }
  /**
   * Blocking: read the idle level now (~0.2 s), for start-up before the
   * first screen. Also seeds idleA0(). -1 if a pad seemed to be held.
   */
  int readIdleNow();

 private:
  static constexpr uint8_t kGpio2 = 2;
  static constexpr int kIdleA0 = 980;
  static constexpr int kLeftA0Min = 80;
  static constexpr int kLeftA0Max = 400;
  static constexpr int kMiddleA0Max = 50;
  static constexpr uint32_t kDebounceMs = 30;
  static constexpr uint32_t kHoldMs = 800;
  // Read the pads 100 times a second. The ESP8266's ADC shares hardware with
  // the radio: reading it flat out (every loop pass, thousands of times a
  // second) makes Wi-Fi drop its connection and fail to re-join.
  static constexpr uint32_t kSampleMs = 10;

  TouchPad classify(int minA0, bool sawGpio2) const;
  /**
   * "Nothing touched" level the thresholds hang off: kIdleA0, or the measured
   * idle level once it's lower (a falling battery must not look like a press).
   */
  int idleRef() const {
    const int i = idleA0();
    return (i >= 0 && i < kIdleA0) ? i : kIdleA0;
  }
  void addIdleSample(int a0);

  bool active_ = false;
  bool holdSent_ = false;
  int minA0_ = 1024;
  bool sawGpio2_ = false;
  uint32_t activeSince_ = 0;
  uint32_t quietSince_ = 0;
  uint32_t gpio2EdgeMs_ = 0;
  uint32_t lastSampleMs_ = 0;
  uint8_t gpio2Stable_ = 1;
  uint8_t gpio2Raw_ = 1;
  int32_t idleA0x64_ = -1;  // running average ×64
  int idleA0Min_ = -1;

  bool hasEvent_ = false;
  TouchSample event_{};
};

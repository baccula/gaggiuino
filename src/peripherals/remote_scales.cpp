#ifndef REMOTE_SCALE_H
#define REMOTE_SCALE_H

#include "remote_scales.h"
#include "esp_comms.h"

#include <cmath>

namespace {
constexpr uint16_t REMOTE_SCALES_STALE_TIMEOUT_MS = 750;
constexpr float REMOTE_SCALES_MAX_ABS_WEIGHT_G = 2000.f;

bool remoteScalesPresent = false;
float remoteScalesLatestWeight = 0.f;
uint32_t remoteScalesLastWeightTime = 0;

void clearRemoteScalesState() {
  remoteScalesPresent = false;
  remoteScalesLatestWeight = 0.f;
  remoteScalesLastWeightTime = 0;
}
}

const uint16_t REMOTE_SCALES_TARE_DEBOUNCE = 500;
uint32_t lastRemoteScalesTare = 0;
void remoteScalesTare(void) {
  uint32_t now = millis();
  if (now - lastRemoteScalesTare < REMOTE_SCALES_TARE_DEBOUNCE) {
    return;
  }

  espCommsSendTareScalesCommand();
  lastRemoteScalesTare = millis();
}

Measurement remoteScalesGetWeight(void) {
  return Measurement{ .value = remoteScalesLatestWeight, .millis = remoteScalesLastWeightTime };
}

bool remoteScalesIsPresent(void) {
  if (remoteScalesPresent && (millis() - remoteScalesLastWeightTime >= REMOTE_SCALES_STALE_TIMEOUT_MS)) {
    clearRemoteScalesState();
  }
  return remoteScalesPresent;
}

void onRemoteScalesWeightReceived(float weight) {
  if (!std::isfinite(weight) || std::fabs(weight) > REMOTE_SCALES_MAX_ABS_WEIGHT_G) {
    clearRemoteScalesState();
    return;
  }

  remoteScalesPresent = true;
  remoteScalesLatestWeight = weight;
  remoteScalesLastWeightTime = millis();
}

void onRemoteScalesDisconnected() {
  clearRemoteScalesState();
}

void remoteScalesInvalidate() {
  clearRemoteScalesState();
}

#endif

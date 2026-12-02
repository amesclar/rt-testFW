#include "cycle.h"

namespace rt {
namespace {

CycleEvent makeEvent(CycleEventKind kind, const CycleState &state,
                     uint16_t remainingSeconds, uint32_t elapsedSeconds,
                     uint8_t pulsePin) {
  CycleEvent event;
  event.kind = kind;
  event.step = state.step;
  event.iteration = state.iteration;
  event.pulsePin = pulsePin;
  event.durationSeconds = state.durationSeconds;
  event.remainingSeconds = remainingSeconds;
  event.elapsedSeconds = elapsedSeconds;
  return event;
}

CycleEvent startStep(CycleState &state, uint8_t step, uint32_t nowMs) {
  state.step = step;
  state.testRunning = true;
  state.waiting = false;
  state.testStartMs = nowMs;
  state.lastTickMs = nowMs;
  state.elapsedSeconds = 0;
  state.durationSeconds = kStepDurationsSeconds[step];
  return makeEvent(kCycleEventTestBegin, state, state.durationSeconds, 0,
                   kStepPins[step]);
}

CycleEvent tickTest(CycleState &state, uint32_t nowMs) {
  state.lastTickMs += kSecondMs;
  state.elapsedSeconds = (nowMs - state.testStartMs) / kSecondMs;

  if (state.elapsedSeconds >= state.durationSeconds) {
    state.testRunning = false;
    state.waiting = true;
    state.waitStartMs = nowMs;
    return makeEvent(kCycleEventTestEnd, state, 0, state.elapsedSeconds, 0);
  }
  const uint16_t remaining =
      state.durationSeconds - static_cast<uint16_t>(state.elapsedSeconds);
  return makeEvent(kCycleEventTestTick, state, remaining, state.elapsedSeconds,
                   0);
}

} // namespace

CycleEvent beginCycle(CycleState &state, uint32_t nowMs) {
  state = CycleState();
  state.running = true;
  state.iteration = 1;
  return startStep(state, 0, nowMs);
}

CycleEvent pollCycle(CycleState &state, uint32_t nowMs) {
  if (!state.running) {
    return CycleEvent();
  }
  // A sequence can complete and start the next one in one due moment; the
  // transition waits one poll so each event carries one record.
  if (state.pendingStep) {
    state.pendingStep = false;
    return startStep(state, state.step, nowMs);
  }
  if (state.pendingEnd) {
    state.pendingEnd = false;
    state.running = false;
    return makeEvent(kCycleEventEnd, state, 0, 0, 0);
  }
  if (state.testRunning) {
    if (nowMs - state.lastTickMs >= kSecondMs) {
      return tickTest(state, nowMs);
    }
    return CycleEvent();
  }
  if (state.waiting && nowMs - state.waitStartMs >= kWaitBetweenTestsMs) {
    state.waiting = false;
    if (state.step + 1 < kStepCount) {
      return startStep(state, static_cast<uint8_t>(state.step + 1), nowMs);
    }
    // The record names the iteration that just finished, so it is built
    // before the state moves on to the next one.
    const uint8_t completed = state.iteration;
    const CycleEvent event =
        makeEvent(kCycleEventSequenceComplete, state, 0, 0, 0);
    if (completed < kCycleRepeat) {
      state.iteration = static_cast<uint8_t>(completed + 1);
      state.step = 0;
      state.pendingStep = true;
    } else {
      state.pendingEnd = true;
    }
    return event;
  }
  return CycleEvent();
}

} // namespace rt

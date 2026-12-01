#include <cstdint>

#include "cycle.h"
#include "test_support.h"

namespace {

// The four steps, their durations, the output pins and the sequence ids the
// specification names, and the waits between them.
void stepTableIsTheSpecifiedOne() {
  CHECK(rt::kStepCount == 4);
  CHECK(rt::kStepDurationsSeconds[0] == 60);
  CHECK(rt::kStepDurationsSeconds[1] == 120);
  CHECK(rt::kStepDurationsSeconds[2] == 180);
  CHECK(rt::kStepDurationsSeconds[3] == 300);
  CHECK(rt::kStepSequences[0] == 1);
  CHECK(rt::kStepSequences[1] == 2);
  CHECK(rt::kStepSequences[2] == 3);
  CHECK(rt::kStepSequences[3] == 5);
  CHECK(rt::kStepPins[0] == 2);
  CHECK(rt::kStepPins[1] == 7);
  CHECK(rt::kStepPins[2] == 8);
  CHECK(rt::kStepPins[3] == 12);
  CHECK(rt::kWaitBetweenTestsMs == 5000);
  CHECK(rt::kButtonPulseMs == 400);
  CHECK(rt::kCycleRepeat == 100);
}

void pollBeforeBeginDoesNothing() {
  rt::CycleState state;
  CHECK(rt::pollCycle(state, 1000).kind == rt::kCycleEventNone);
  CHECK(!state.running);
}

void beginStartsTheFirstTest() {
  rt::CycleState state;
  const rt::CycleEvent event = rt::beginCycle(state, 1234);
  CHECK(event.kind == rt::kCycleEventTestBegin);
  CHECK(event.step == 0);
  CHECK(event.iteration == 1);
  CHECK(event.durationSeconds == 60);
  CHECK(event.remainingSeconds == 60);
  CHECK(event.pulsePin == 2);
  CHECK(event.elapsedSeconds == 0);
  CHECK(state.running);
  CHECK(state.testRunning);
}

// One event per second, carrying what the display needs.
void tickOnceASecond() {
  rt::CycleState state;
  rt::beginCycle(state, 0);
  CHECK(rt::pollCycle(state, 999).kind == rt::kCycleEventNone);
  const rt::CycleEvent tick = rt::pollCycle(state, 1000);
  CHECK(tick.kind == rt::kCycleEventTestTick);
  CHECK(tick.elapsedSeconds == 1);
  CHECK(tick.remainingSeconds == 59);
  CHECK(tick.durationSeconds == 60);
  CHECK(tick.step == 0);
  CHECK(rt::pollCycle(state, 1500).kind == rt::kCycleEventNone);
}

rt::CycleEvent advanceTo(rt::CycleState &state, unsigned long *now,
                         rt::CycleEventKind wanted, unsigned long limit) {
  while (*now < limit) {
    ++*now;
    const rt::CycleEvent event = rt::pollCycle(state, *now);
    if (event.kind == wanted) {
      return event;
    }
  }
  return rt::CycleEvent();
}

// The four steps in order, each ending at its own duration, each followed by a
// five-second wait that no test starts before.
void fourStepsRunInOrderWithFiveSecondWaits() {
  rt::CycleState state;
  unsigned long now = 0;
  rt::CycleEvent event = rt::beginCycle(state, now);
  CHECK(event.pulsePin == 2);

  for (uint8_t step = 0; step < rt::kStepCount; ++step) {
    const unsigned long expectedEnd =
        now +
        static_cast<unsigned long>(rt::kStepDurationsSeconds[step]) * 1000UL;
    event =
        advanceTo(state, &now, rt::kCycleEventTestEnd, expectedEnd + 2000UL);
    CHECK(event.kind == rt::kCycleEventTestEnd);
    CHECK(now == expectedEnd);
    CHECK(event.step == step);
    CHECK(event.elapsedSeconds == rt::kStepDurationsSeconds[step]);
    CHECK(state.waiting);

    bool beganEarly = false;
    const unsigned long waitEnd = now + rt::kWaitBetweenTestsMs;
    while (now + 1 < waitEnd) {
      ++now;
      if (rt::pollCycle(state, now).kind == rt::kCycleEventTestBegin) {
        beganEarly = true;
      }
    }
    CHECK(!beganEarly);

    ++now;
    event = rt::pollCycle(state, now);
    if (step + 1 < rt::kStepCount) {
      CHECK(event.kind == rt::kCycleEventTestBegin);
      CHECK(event.step == step + 1);
      CHECK(event.durationSeconds == rt::kStepDurationsSeconds[step + 1]);
      CHECK(event.pulsePin == rt::kStepPins[step + 1]);
    } else {
      CHECK(event.kind == rt::kCycleEventSequenceComplete);
      CHECK(event.iteration == 1);
    }
  }
}

// A sequence ending at iteration one starts iteration two at the first step.
void sequenceCompleteStartsTheNextIteration() {
  rt::CycleState state;
  unsigned long now = 0;
  rt::beginCycle(state, now);
  const rt::CycleEvent complete =
      advanceTo(state, &now, rt::kCycleEventSequenceComplete, 10000000UL);
  CHECK(complete.kind == rt::kCycleEventSequenceComplete);
  CHECK(complete.iteration == 1);
  CHECK(!state.waiting);

  ++now;
  const rt::CycleEvent next = rt::pollCycle(state, now);
  CHECK(next.kind == rt::kCycleEventTestBegin);
  CHECK(next.step == 0);
  CHECK(next.iteration == 2);
  CHECK(next.durationSeconds == 60);
  CHECK(next.pulsePin == 2);
}

// A hundred sequences of four tests, then one cycle end.
void hundredIterationsEndTheCycle() {
  rt::CycleState state;
  unsigned long now = 0;
  rt::beginCycle(state, now);

  int begins = 1;
  int ends = 0;
  int sequences = 0;
  int cycleEnds = 0;
  int pins[13] = {0};
  pins[2]++;
  const unsigned long limit =
      (60UL + 120UL + 180UL + 300UL + 4UL * 5UL) * 1000UL * rt::kCycleRepeat +
      200000UL;
  while (now < limit) {
    ++now;
    const rt::CycleEvent event = rt::pollCycle(state, now);
    if (event.kind == rt::kCycleEventTestBegin) {
      ++begins;
      ++pins[event.pulsePin];
    } else if (event.kind == rt::kCycleEventTestEnd) {
      ++ends;
    } else if (event.kind == rt::kCycleEventSequenceComplete) {
      ++sequences;
    } else if (event.kind == rt::kCycleEventEnd) {
      ++cycleEnds;
      break;
    }
  }
  CHECK(begins == 400);
  CHECK(ends == 400);
  CHECK(sequences == 100);
  CHECK(cycleEnds == 1);
  CHECK(pins[2] == 100);
  CHECK(pins[7] == 100);
  CHECK(pins[8] == 100);
  CHECK(pins[12] == 100);
  CHECK(!state.running);
  CHECK(rt::pollCycle(state, now + 1).kind == rt::kCycleEventNone);
}

} // namespace

void runCycleTests() {
  stepTableIsTheSpecifiedOne();
  pollBeforeBeginDoesNothing();
  beginStartsTheFirstTest();
  tickOnceASecond();
  fourStepsRunInOrderWithFiveSecondWaits();
  sequenceCompleteStartsTheNextIteration();
  hundredIterationsEndTheCycle();
}

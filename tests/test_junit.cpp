#include <cstring>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

#include "junit.h"
#include "test_support.h"

namespace {

struct Attribute {
  std::string name;
  std::string value;
};

// Reads "<element a="1" b="2"/>" into the element name and its attributes, so
// each case compares attribute names and values against the specification
// rather than against a string this same code produced.
bool parseElement(const char *line, std::string *element,
                  std::vector<Attribute> *attributes) {
  const std::string text(line);
  if (text.size() < 4 || text[0] != '<') {
    return false;
  }
  if (text.compare(text.size() - 2, 2, "/>") != 0) {
    return false;
  }
  const std::size_t nameEnd = text.find(' ');
  if (nameEnd == std::string::npos) {
    return false;
  }
  *element = text.substr(1, nameEnd - 1);
  std::size_t at = nameEnd;
  while (at < text.size() - 2) {
    if (text[at] != ' ') {
      return false;
    }
    ++at;
    const std::size_t equals = text.find('=', at);
    if (equals == std::string::npos || equals + 1 >= text.size()) {
      return false;
    }
    if (text[equals + 1] != '"') {
      return false;
    }
    const std::size_t close = text.find('"', equals + 2);
    if (close == std::string::npos) {
      return false;
    }
    Attribute attribute;
    attribute.name = text.substr(at, equals - at);
    attribute.value = text.substr(equals + 2, close - equals - 2);
    attributes->push_back(attribute);
    at = close + 1;
  }
  return at == text.size() - 2;
}

void expectRecord(const char *line, const std::string &element,
                  const std::vector<Attribute> &want) {
  std::string gotElement;
  std::vector<Attribute> got;
  CHECK(parseElement(line, &gotElement, &got));
  CHECK(gotElement == element);
  CHECK(got.size() == want.size());
  for (std::size_t index = 0; index < want.size() && index < got.size();
       ++index) {
    CHECK(got[index].name == want[index].name);
    CHECK(got[index].value == want[index].value);
  }
}

std::vector<Attribute> attributes(
    std::initializer_list<std::pair<const char *, const char *>> wanted) {
  std::vector<Attribute> list;
  for (const auto &entry : wanted) {
    Attribute attribute;
    attribute.name = entry.first;
    attribute.value = entry.second;
    list.push_back(attribute);
  }
  return list;
}

// The suite wrapper the specification gives the whole run.
void suiteRecords() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeSuiteOpen(line, sizeof line) > 0);
  CHECK(std::strcmp(line, "<testsuite name=\"RegattaTimerAutomatedTest\">") ==
        0);
  CHECK(rt::writeSuiteClose(line, sizeof line) > 0);
  CHECK(std::strcmp(line, "</testsuite>") == 0);
}

void cycleStartRecord() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeCycleStart(line, sizeof line, 100) > 0);
  expectRecord(line, "testcase",
               attributes({{"classname", "AutoCycleStart"},
                           {"iterations", "100"},
                           {"type", "CycleStart"}}));
}

void testStartRecord() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeTestStart(line, sizeof line, 1, 1, 60) > 0);
  expectRecord(line, "testcase",
               attributes({{"classname", "TestStart"},
                           {"testsequence", "1"},
                           {"iteration", "1"},
                           {"elapsed", "0"},
                           {"type", "Start"},
                           {"duration", "60"}}));
}

void testStartRecordForTheFiveMinuteStep() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeTestStart(line, sizeof line, 5, 100, 300) > 0);
  expectRecord(line, "testcase",
               attributes({{"classname", "TestStart"},
                           {"testsequence", "5"},
                           {"iteration", "100"},
                           {"elapsed", "0"},
                           {"type", "Start"},
                           {"duration", "300"}}));
}

void testEndRecord() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeTestEnd(line, sizeof line, 5, 7, 300) > 0);
  expectRecord(line, "testcase",
               attributes({{"classname", "TestEnd"},
                           {"testsequence", "5"},
                           {"iteration", "7"},
                           {"elapsed", "300"},
                           {"type", "End"}}));
}

void sequenceCompleteRecord() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeSequenceComplete(line, sizeof line, 42) > 0);
  expectRecord(
      line, "testcase",
      attributes({{"classname", "SequenceComplete"}, {"iteration", "42"}}));
}

void cycleEndRecord() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeCycleEnd(line, sizeof line) > 0);
  expectRecord(
      line, "testcase",
      attributes({{"classname", "AutoCycleEnd"}, {"type", "CycleEnd"}}));
}

void voltageStartRecord() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeVoltageStart(line, sizeof line, 12) > 0);
  expectRecord(line, "testcase",
               attributes({{"classname", "VoltageMonitor"},
                           {"elapsedSec", "12"},
                           {"type", "VoltageStart"}}));
}

void voltageEndRecord() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeVoltageEnd(line, sizeof line, 12, 340, 12.34f) > 0);
  expectRecord(line, "testcase",
               attributes({{"classname", "VoltageMonitor"},
                           {"elapsedSec", "12"},
                           {"durationMs", "340"},
                           {"peakVoltage", "12.34"},
                           {"type", "VoltageEnd"}}));
}

// The peak is the two-decimal number the sketch always printed, and a negative
// reading is clamped instead of printed with a sign.
void voltagePeakRoundsToHundredths() {
  char line[rt::kJunitLineMax];
  CHECK(rt::writeVoltageEnd(line, sizeof line, 0, 12, 0.0f) > 0);
  CHECK(std::strstr(line, "peakVoltage=\"0.00\"") != nullptr);
  CHECK(rt::writeVoltageEnd(line, sizeof line, 3, 51, 4.999f) > 0);
  CHECK(std::strstr(line, "peakVoltage=\"5.00\"") != nullptr);
  CHECK(rt::writeVoltageEnd(line, sizeof line, 3, 51, 4.881f) > 0);
  CHECK(std::strstr(line, "peakVoltage=\"4.88\"") != nullptr);
  CHECK(rt::writeVoltageEnd(line, sizeof line, 3, 51, -1.0f) > 0);
  CHECK(std::strstr(line, "peakVoltage=\"0.00\"") != nullptr);
}

// A buffer too small is refused rather than silently cut.
void shortBufferIsRefused() {
  char tiny[8];
  CHECK(rt::writeTestStart(tiny, sizeof tiny, 1, 1, 60) < 0);
  CHECK(rt::writeVoltageEnd(tiny, sizeof tiny, 0, 10, 1.0f) < 0);
  char oneShort[12];
  CHECK(rt::writeSuiteClose(oneShort, sizeof oneShort) < 0);
  char exact[13];
  CHECK(rt::writeSuiteClose(exact, sizeof exact) == 12);
  CHECK(std::strcmp(exact, "</testsuite>") == 0);
}

} // namespace

void runJunitTests() {
  suiteRecords();
  cycleStartRecord();
  testStartRecord();
  testStartRecordForTheFiveMinuteStep();
  testEndRecord();
  sequenceCompleteRecord();
  cycleEndRecord();
  voltageStartRecord();
  voltageEndRecord();
  voltagePeakRoundsToHundredths();
  shortBufferIsRefused();
}

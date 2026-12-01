#!/usr/bin/env python3
"""arduino-lint in specification mode, held to .arduino-lint-waivers.

arduino-lint exits 0 on warnings, so on its own its report is read by nobody.
This runs it, prints every rule it reports, and fails on any rule the waiver
file does not name with a reason. The waiver file is the whole set, so adding
one is a one-line diff and no rule is suppressed silently.

arduino-lint's SS001 requires the primary .ino to be named after its folder,
so run this from a checkout called rt-testFW; any other folder name fails that
rule and nothing else.
"""

import json
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WAIVER_FILE = os.path.join(ROOT, ".arduino-lint-waivers")
ARDUINO_LINT = os.environ.get("ARDUINO_LINT", "arduino-lint")


def read_waivers():
    """Rule id -> reason, from .arduino-lint-waivers."""
    waivers = {}
    with open(WAIVER_FILE) as handle:
        for number, line in enumerate(handle, 1):
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            rule, _, reason = line.partition(" ")
            reason = reason.strip()
            if not reason:
                sys.exit("%s:%d: %s is waived without a reason" % (WAIVER_FILE, number, rule))
            waivers[rule] = reason
    return waivers


def run_lint():
    """The JSON report arduino-lint prints for this repository."""
    if shutil.which(ARDUINO_LINT) is None:
        sys.exit("%s is not on PATH; set ARDUINO_LINT or install it" % ARDUINO_LINT)
    run = subprocess.run(
        [
            ARDUINO_LINT,
            "--compliance",
            "specification",
            "--project-type",
            "sketch",
            "--recursive",
            "--format",
            "json",
            ROOT,
        ],
        capture_output=True,
        text=True,
    )
    try:
        return json.loads(run.stdout)
    except json.JSONDecodeError:
        sys.stderr.write(run.stdout + run.stderr)
        sys.exit("arduino-lint did not print a JSON report")


def main():
    waivers = read_waivers()
    reported = [
        rule
        for project in run_lint()["projects"]
        for rule in project["rules"]
        if rule.get("result") == "fail"
    ]
    for rule in reported:
        if rule["ID"] in waivers:
            print("waived %s (%s)" % (rule["ID"], waivers[rule["ID"]]))
        else:
            print("%s %s: %s" % (rule["ID"], rule["level"], rule["message"].splitlines()[0]))

    unwaived = [rule for rule in reported if rule["ID"] not in waivers]
    for rule in sorted(set(waivers) - {rule["ID"] for rule in reported}):
        print("note: %s is waived but no longer reported; drop the waiver" % rule)
    if unwaived:
        print(
            "\narduino-lint reported rules this repository does not waive; fix them or add a"
            " waiver naming the reason to .arduino-lint-waivers",
            file=sys.stderr,
        )
        return 1
    print("arduino-lint: %d rule(s) reported, all waived" % len(reported))
    return 0


if __name__ == "__main__":
    sys.exit(main())

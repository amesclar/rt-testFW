#!/usr/bin/env python3
"""Line coverage for the modules under src/, at the floor rules.json sets.

`make coverage` builds the host tests with gcov instrumentation, runs them and
then calls this script with the build directory. It reads gcov's own per-file
summary, so the numbers are gcov's, and it exits 1 below the backend_coverage
parameter: a change that drops coverage fails the check.
"""

import json
import os
import re
import shutil
import subprocess
import sys
import tempfile

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SUMMARY = re.compile(r"File '([^']+)'\nLines executed:([0-9.]+)% of (\d+)")


def coverage_floor():
    with open(os.path.join(REPO_ROOT, "rules.json"), encoding="utf-8") as handle:
        return int(json.load(handle)["params"]["backend_coverage"])


def source_files():
    directory = os.path.join(REPO_ROOT, "src")
    return sorted(
        name for name in os.listdir(directory) if name.endswith(".cpp")
    )


def summarise(object_path, workdir):
    result = subprocess.run(
        ["gcov", object_path],
        cwd=workdir,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
    )
    output = result.stdout.decode("utf-8", "replace")
    wanted = "src/" + os.path.basename(object_path).replace(".o", ".cpp")
    for source, percent, lines in SUMMARY.findall(output):
        if source.endswith(wanted):
            total = int(lines)
            executed = int(round(float(percent) * total / 100.0))
            return executed, total
    print("coverage: gcov reported no summary for %s" % wanted)
    print(output)
    return None


def main():
    build_dir = os.path.abspath(
        sys.argv[1] if len(sys.argv) > 1 else os.path.join(REPO_ROOT, "build", "test")
    )
    names = source_files()
    objects = [
        os.path.join(build_dir, "src", name.replace(".cpp", ".o")) for name in names
    ]
    missing = [path for path in objects if not os.path.exists(path)]
    if missing:
        print("coverage: no instrumented object for %s" % ", ".join(missing))
        return 2

    workdir = tempfile.mkdtemp(prefix="rt-testfw-gcov-")
    try:
        # gcov resolves the source paths recorded in the object file, so the
        # temporary directory gets links back to the tree instead of copies.
        for directory in ("src", "tests"):
            os.symlink(os.path.join(REPO_ROOT, directory), os.path.join(workdir, directory))

        executed = 0
        executable = 0
        for name in names:
            summary = summarise(os.path.join(build_dir, "src", name.replace(".cpp", ".o")), workdir)
            if summary is None:
                return 2
            file_executed, file_executable = summary
            executed += file_executed
            executable += file_executable
            percent = 100.0 * file_executed / file_executable if file_executable else 100.0
            print(
                "  src/%-13s %4d of %4d lines  %5.1f%%"
                % (name, file_executed, file_executable, percent)
            )

        total = 100.0 * executed / executable if executable else 100.0
        floor = coverage_floor()
        verdict = "ok" if total >= floor else "BELOW FLOOR"
        print(
            "coverage: %.1f%% of %d lines, floor %d%% - %s"
            % (total, executable, floor, verdict)
        )
        return 0 if total >= floor else 1
    finally:
        shutil.rmtree(workdir)


if __name__ == "__main__":
    sys.exit(main())

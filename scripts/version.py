#!/usr/bin/env python3
"""Generate src/version.h from VERSION, and verify it has not drifted.

VERSION is the only place the version is written. The sketch includes the
generated header and its startup banner prints what the header carries. The
header is gitignored, so a release is an edit to VERSION and nothing else; CI
generates it rather than trusting a committed copy (SCRUM-451).

Usage:
    python3 scripts/version.py            write src/version.h from VERSION
    python3 scripts/version.py --verify   fail when VERSION is not semver, when
                                          a src/version.h in the tree disagrees
                                          with it, or when two renderings of the
                                          same VERSION differ
"""

import re
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VERSION_FILE = ROOT / "VERSION"
HEADER = ROOT / "src" / "version.h"

SEMVER = re.compile(r"^(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)$")


class VersionError(Exception):
    pass


def read_version():
    try:
        text = VERSION_FILE.read_text(encoding="utf-8")
    except FileNotFoundError:
        raise VersionError("VERSION is missing")
    lines = text.splitlines()
    if len(lines) != 1:
        raise VersionError("VERSION must hold exactly one line, MAJOR.MINOR.PATCH")
    version = lines[0]
    if not SEMVER.match(version):
        raise VersionError(
            "VERSION is %r, which is not plain semver MAJOR.MINOR.PATCH" % version
        )
    return version


def header_text(version):
    return (
        "// Generated from VERSION by scripts/version.py. Do not edit.\n"
        "#ifndef RT_TESTFW_VERSION_H\n"
        "#define RT_TESTFW_VERSION_H\n"
        "\n"
        '#define RT_TESTFW_VERSION "%s"\n'
        "\n"
        "#endif\n" % version
    )


def write(path, text):
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write(text)


def render_once(directory):
    path = Path(directory) / "version.h"
    write(path, header_text(read_version()))
    with open(path, "rb") as handle:
        return handle.read()


def generate():
    version = read_version()
    HEADER.parent.mkdir(parents=True, exist_ok=True)
    write(HEADER, header_text(version))
    print("src/version.h: %s" % version)


def verify():
    version = read_version()
    problems = []

    with tempfile.TemporaryDirectory() as first, tempfile.TemporaryDirectory() as second:
        if render_once(first) != render_once(second):
            problems.append("the generator is not reproducible")

    if HEADER.exists():
        with open(HEADER, encoding="utf-8") as handle:
            actual = handle.read()
        if actual != header_text(version):
            problems.append(
                "src/version.h disagrees with VERSION %s; run make version" % version
            )

    if problems:
        for problem in problems:
            print("version: %s" % problem, file=sys.stderr)
        return 1
    print("version: VERSION %s, header in sync, generator reproducible" % version)
    return 0


def main(argv):
    if argv == []:
        try:
            generate()
        except VersionError as error:
            print("version: %s" % error, file=sys.stderr)
            return 1
        return 0
    if argv == ["--verify"]:
        try:
            return verify()
        except VersionError as error:
            print("version: %s" % error, file=sys.stderr)
            return 1
    print("usage: python3 scripts/version.py [--verify]", file=sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

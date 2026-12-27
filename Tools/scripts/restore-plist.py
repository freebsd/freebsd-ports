#!/usr/bin/env python

# restore-plist.py - Restores %%SUBS%% in pkg-plist after
# running 'make makeplist > pkg-plist'

# ----------------------------------------------------------------------------
# "THE BEER-WARE LICENSE" (Revision 42, (c) Poul-Henning Kamp):
# Gleb Popov <arrowd@FreeBSD.org> wrote this file. As long as you retain
# this notice you can do whatever you want with this stuff. If we meet some
# day, and you think this stuff is worth it, you can buy me a beer in return.
# ----------------------------------------------------------------------------

# MAINTAINER=    arrowd@FreeBSD.org

# SYNOPSIS
#   update-plist.py cat/port/pkg-plist

# DESCRIPTION
#   Restores %%SUBS%% in pkg-plist after running 'make makeplist > pkg-plist'

#   The 'makeplist' target generates a correct pkg-plist in terms of
#   files list and sorting. However, it does not take OPTIONS_SUB into
#   account, so piping its output directly into the pkg-plist file
#   will destroy %%SUBS%%. Same will happen to keywords like @comment.

#   This script uses 'git diff' to compare the previous state of
#   pkg-plist with the current one and restores lost subs and keywords.
#   The algorithm is simple: if the previous version has line
#
#   %%FOO%%some/file
#
#   and the new version has just
#
#   some/file
#
#   then the script restores the missing prefix. After running the script
#   the remaining pkg-plist changes can be dispatched using 'git add -p' and
#   'git restore -p' commands.

import sys
import re
import os
import argparse
import shutil
import subprocess
import tempfile


def try_take_prefix(line):
    # @(...) type of keywords
    match = re.match(r'@\(.*\)\s+', line)
    if match:
        return (match[0], line[match.end():].strip())

    # @sample with ()
    match = re.match(r'@sample\(.*\)\s+', line)
    if match:
        remaining_line = line[match.end():]
        prefix = match[0]
        # handle 2-arg case
        splitted = remaining_line.split(" ")
        assert(len(splitted) == 1 or len(splitted) == 2)
        if len(splitted) == 2:
            prefix += splitted[0] + " "
            remaining_line = splitted[1]
        return (prefix, remaining_line.strip())

    # @sample without ()
    if line.startswith("@sample "):
        remaining_line = line[7:]
        prefix = "@sample "
        # handle 2-arg case
        splitted = remaining_line.split(" ")
        assert(len(splitted) == 1 or len(splitted) == 2)
        if len(splitted) == 2:
            prefix += splitted[0] + " "
            remaining_line = splitted[1]
        return (prefix, remaining_line.strip())

    # @comment
    if line.startswith("@comment "):
        remaining_line = line[8:]
        prefix = "@comment "
        return (prefix, remaining_line.strip())

    # ignore all other keywords
    if line[0] == "@":
        return ("", line)

    # %%SUB%%
    match = re.match(r'%%.*?%%', line)
    if match:
        return (match[0], line[match.end():].strip())

    return ("", line)


def take_prefixes(line):
    prefix, remaining_line = try_take_prefix(line)

    prefix2 = prefix
    while prefix2 != "":
        prefix2, remaining_line = try_take_prefix(remaining_line)
        prefix += prefix2

    return (prefix, remaining_line)


def parse_diff(diff):
    removals = {}
    additions = {}

    for line in diff.split("\n"):
        if len(line) == 0:
            continue
        if line.startswith("---") or line.startswith("+++"):
            continue
        if line[0] != "-" and line[0] != "+":
            continue

        remaining_line = line[1:]

        prefix, remaining_line = take_prefixes(remaining_line)

        if line[0] == "-":
            removals[remaining_line] = prefix
        else:
            additions[remaining_line] = prefix

    return (removals, additions)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Restore pkg-plist based on the previous version.")
    parser.add_argument(
        "plist_path",
        help="Path to pkg-plist to restore"
    )
    args = parser.parse_args()

    if not os.path.isfile(args.plist_path):
        print(f"{args.plist_path} does not exist or isn't a file", file=sys.stderr)
        sys.exit(1)

    git = shutil.which("git")
    if git == None:
        print("git is not found in your $PATH", file=sys.stderr)
        sys.exit(1)

    port_dir = os.path.dirname(args.plist_path)
    plist_name = os.path.basename(args.plist_path)

    git_diff = subprocess.run([git, "-C", port_dir, "diff", plist_name],
                              check=True, capture_output=True, text=True)

    removals, additions = parse_diff(git_diff.stdout)
    new_plist = tempfile.NamedTemporaryFile(delete=False, mode='w')

    print(removals)
    print(additions)

    with open(args.plist_path, 'r') as plist:
        for line in plist:
            prefix, remaining_line = take_prefixes(line)
            if not remaining_line in removals:
                new_plist.write(line.strip())
                new_plist.write("\n")
                continue

            assert(remaining_line in additions)

            old_prefixes = removals[remaining_line]
            new_plist.write(old_prefixes)
            new_plist.write(remaining_line.strip())
            new_plist.write("\n")

    new_plist.close()
    shutil.copy(new_plist.name, args.plist_path)
    os.unlink(new_plist.name)

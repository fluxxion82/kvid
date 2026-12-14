#!/usr/bin/env python3
"""The Swift error contract of a kvid framework, checked against its generated Objective-C header.

Usage:
  swift_api_inventory.py check HEADER INVENTORY [--allow-undecided]
  swift_api_inventory.py generate HEADER INVENTORY

HEADER is the header of a built framework (KvidCore.framework/Headers/KvidCore.h or KvidEmbed's). INVENTORY
is a tab-separated file, one line per member of the supported Swift surface:

  TYPE <tab> KIND <tab> SELECTOR <tab> DISPOSITION <tab> REASON

- TYPE is the Objective-C class or protocol without the framework's prefix; KIND is method, classmethod or
  property; SELECTOR is the full Objective-C selector, or the property's name.
- The supported surface is every class, protocol and extension the header declares for the library's own
  Kotlin declarations. Types of the Kotlin runtime (their names start with the prefix followed by Kotlin,
  or are the boxed numbers, collections and the base class) are outside it, and so are members the header
  marks unavailable.
- DISPOSITION says what happens when the member fails:
    throws        the failure reaches Swift as an error. A suspend member (its last selector part is a
                  completion handler taking an NSError) must carry the header note "converts instances of Exception to
                  errors"; a plain member must have an NSError out parameter.
    precondition  not annotated: an invalid argument ends the process, as a Swift precondition would. REASON
                  required.
    safe          cannot fail. REASON required.
    residual      can fail and cannot be given an error channel; documented. REASON required.
    undecided     a plain member whose disposition is not decided yet (stage 2 of the plan). Accepted only
                  with --allow-undecided, and counted in the output.

`check` fails (exit 1) when
- a member of the supported surface is not in the inventory (unknown), or an inventory line names a member
  the header does not have (stale), or a line is repeated or malformed;
- a suspend member is not `throws`, or is `throws` without the Exception note;
- a plain member is `throws` without an NSError out parameter, or has one without being `throws`;
- a reason is missing, or `undecided` appears without --allow-undecided.
`generate` writes an inventory from a header: suspend members as throws, members with an error parameter as
throws, everything else as undecided. It is for the first inventory and for adding members; review the result.

Planning: docs/plans/swift-errors.md. Needs only the Python standard library.
"""
import re
import sys

DISPOSITIONS = {"throws", "precondition", "safe", "residual", "undecided"}
NEEDS_REASON = {"precondition", "safe", "residual"}
RUNTIME = re.compile(
    r"^(Kotlin|Kotlinx|Base$|Number$|Byte$|UByte$|Short$|UShort$|Int$|UInt$|Long$|ULong$|Float$|Double$|Boolean$|"
    r"MutableSet$|MutableDictionary$|Okio|Ktor)")
EXCEPTION_NOTE = re.compile(r"converts instances of ([A-Za-z, ]+?) to errors")
ALL_NOTE = "converts all Kotlin exceptions to errors"


def strip_parens(text):
    """text without its parenthesised groups, nested ones included."""
    out, depth = [], 0
    for ch in text:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif depth == 0:
            out.append(ch)
    return "".join(out)


def selector_of(declaration):
    """The Objective-C selector of a method declaration line."""
    body = declaration.split("__attribute__")[0].rstrip("; \t")
    body = strip_parens(body[1:])  # drop the leading - or +, then every (type)
    parts = re.findall(r"([A-Za-z_][A-Za-z0-9_]*)\s*:", body)
    if parts:
        return "".join(part + ":" for part in parts)
    name = re.match(r"\s*([A-Za-z_][A-Za-z0-9_]*)", body)
    return name.group(1) if name else body.strip()


def property_name(declaration):
    body = declaration.split("__attribute__")[0].rstrip("; \t")
    return re.findall(r"([A-Za-z_][A-Za-z0-9_]*)\s*$", body)[0]


def parse_header(text, prefix):
    """{(type, kind, selector): {"suspend": bool, "error": bool, "note": str}} for the supported surface."""
    members, current, comment, in_comment = {}, None, [], False
    for raw in text.splitlines():
        line = raw.strip()
        if in_comment:
            comment.append(line)
            if "*/" in line:
                in_comment = False
            continue
        if line.startswith("/**") or line.startswith("/*"):
            comment = [line]
            in_comment = "*/" not in line
            continue
        opening = re.match(r"@(?:interface|protocol)\s+([A-Za-z0-9_]+)", line)
        if opening and not line.endswith(";"):
            name = opening.group(1)
            short = name[len(prefix):] if name.startswith(prefix) else None
            current = short if short and not RUNTIME.match(short) else None
            comment = []
            continue
        if line.startswith("@end"):
            current, comment = None, []
            continue
        is_method = line.startswith("- (") or line.startswith("+ (")
        is_property = line.startswith("@property")
        if not (is_method or is_property):
            if line:
                comment = []
            continue
        note = " ".join(comment)
        comment = []
        if current is None or "__attribute__((unavailable" in line:
            continue
        if is_property:
            key = (current, "property", property_name(line))
            info = {"suspend": False, "error": False, "note": note}
        else:
            selector = selector_of(line)
            kind = "classmethod" if line.startswith("+") else "method"
            # fooWithCompletionHandler: when the function has no parameter, ...completionHandler: otherwise
            suspend = selector.lower().endswith("completionhandler:") and "NSError * _Nullable" in line
            error = bool(re.search(r"error:\s*\(NSError \* _Nullable \* _Nullable\)", line))
            key = (current, kind, selector)
            info = {"suspend": suspend, "error": error, "note": note}
        if key in members:
            raise SystemExit(f"the header declares {key} twice; the inventory key is not unique")
        members[key] = info
    return members


def prefix_of(text):
    found = re.search(r"@interface ([A-Za-z0-9]+)Base : NSObject", text)
    if not found:
        raise SystemExit("no Kotlin base class in this header: is it a Kotlin framework header?")
    return found.group(1)


def read_inventory(path):
    entries, problems = {}, []
    with open(path, encoding="utf-8") as stream:
        for number, raw in enumerate(stream, 1):
            line = raw.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            fields = line.split("\t")
            if len(fields) != 5:
                problems.append(f"{path}:{number}: {len(fields)} fields, expected 5")
                continue
            key, disposition, reason = tuple(fields[:3]), fields[3], fields[4]
            if disposition not in DISPOSITIONS:
                problems.append(f"{path}:{number}: unknown disposition '{disposition}'")
            elif key in entries:
                problems.append(f"{path}:{number}: {' '.join(key)} is listed twice")
            else:
                entries[key] = (disposition, reason)
    return entries, problems


def throws_exception(note):
    if ALL_NOTE in note:
        return True
    found = EXCEPTION_NOTE.search(note)
    return bool(found) and "Exception" in [name.strip() for name in found.group(1).split(",")]


def check(header_path, inventory_path, allow_undecided):
    with open(header_path, encoding="utf-8") as stream:
        text = stream.read()
    prefix = prefix_of(text)
    members = parse_header(text, prefix)
    entries, problems = read_inventory(inventory_path)
    for key in sorted(set(members) - set(entries)):
        problems.append(f"unknown member, not in the inventory: {' '.join(key)}")
    for key in sorted(set(entries) - set(members)):
        problems.append(f"stale inventory line, not in the header: {' '.join(key)}")
    counts = {}
    for key in sorted(set(members) & set(entries)):
        info, (disposition, reason) = members[key], entries[key]
        counts[disposition] = counts.get(disposition, 0) + 1
        name = " ".join(key)
        if info["suspend"]:
            if disposition != "throws":
                problems.append(f"{name}: a suspend member must be throws, not {disposition}")
            elif not throws_exception(info["note"]):
                problems.append(f"{name}: throws, but the header does not convert Exception to errors")
        elif disposition == "throws" and not info["error"]:
            problems.append(f"{name}: throws, but the header gives it no NSError out parameter")
        elif disposition != "throws" and info["error"]:
            problems.append(f"{name}: has an NSError out parameter but is {disposition}")
        if disposition in NEEDS_REASON and not reason.strip():
            problems.append(f"{name}: {disposition} needs a reason")
        if disposition == "undecided" and not allow_undecided:
            problems.append(f"{name}: undecided")
    summary = ", ".join(f"{counts[d]} {d}" for d in sorted(counts))
    print(f"[kvid-swift-api] {prefix}: {len(members)} members in the supported surface ({summary})")
    for problem in problems:
        print(f"[kvid-swift-api] FAIL {problem}")
    print(f"[kvid-swift-api] {'FAILED: ' + str(len(problems)) + ' problem(s)' if problems else 'PASSED'} {header_path}")
    return 1 if problems else 0


def generate(header_path, inventory_path):
    with open(header_path, encoding="utf-8") as stream:
        text = stream.read()
    prefix = prefix_of(text)
    members = parse_header(text, prefix)
    with open(inventory_path, "w", encoding="utf-8") as out:
        out.write(f"# Swift error contract of {prefix}; see scripts/swift_api_inventory.py. TYPE, KIND, SELECTOR, DISPOSITION, REASON.\n")
        for key in sorted(members):
            info = members[key]
            disposition = "throws" if info["suspend"] or info["error"] else "undecided"
            out.write("\t".join(key + (disposition, "")) + "\n")
    print(f"[kvid-swift-api] wrote {len(members)} members of {prefix} to {inventory_path}")
    return 0


def main(argv):
    if len(argv) >= 3 and argv[0] == "check":
        extra = argv[3:]
        if extra not in ([], ["--allow-undecided"]):
            print(__doc__)
            return 64
        return check(argv[1], argv[2], bool(extra))
    if len(argv) == 3 and argv[0] == "generate":
        return generate(argv[1], argv[2])
    print(__doc__)
    return 64


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

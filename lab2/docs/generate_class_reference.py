from pathlib import Path
import re

HEADER_DIR = Path("include")
OUTPUT = Path("docs/CLASS_REFERENCE.md")


def matching_brace(text, opening):
    depth = 0
    for index in range(opening, len(text)):
        if text[index] == "{":
            depth += 1
        elif text[index] == "}":
            depth -= 1
            if depth == 0:
                return index
    return -1


def clean(text):
    text = re.sub(r"//.*", "", text)
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return " ".join(text.split())


def declarations(section, include_methods):
    result = []
    for part in section.split(";"):
        item = clean(part)
        if not item:
            continue
        if include_methods:
            if "(" in item and ")" in item:
                result.append(item + ";")
        else:
            if "(" not in item and not item.startswith(
                ("using ", "typedef ", "friend ")
            ):
                result.append(item + ";")
    return result


lines = [
    "# Class Reference",
    "",
    "This reference is generated from the C++ header declarations in `include/`.",
    "Fields are taken from private/protected sections. Public declarations are",
    "listed as declared in the headers; implementation details are in `src/`.",
    "",
]

class_count = 0
field_count = 0
public_method_count = 0
candidate_behavior_count = 0

accessor_prefixes = (
    "get", "is", "has", "should", "includes", "belongs",
    "matches", "occupies", "contains", "find"
)

for path in sorted(HEADER_DIR.glob("*.h")):
    source = path.read_text()
    matches = list(re.finditer(
        r"\bclass\s+([A-Za-z_]\w*)[^;{]*\{", source
    ))

    for match in matches:
        name = match.group(1)
        opening = source.find("{", match.start())
        closing = matching_brace(source, opening)

        if closing < 0:
            continue

        body = source[opening + 1:closing]
        sections = list(re.finditer(
            r"\b(public|private|protected)\s*:", body
        ))

        private_fields = []
        public_methods = []

        for index, section_match in enumerate(sections):
            start = section_match.end()
            end = (
                sections[index + 1].start()
                if index + 1 < len(sections)
                else len(body)
            )
            section_text = body[start:end]
            access = section_match.group(1)

            if access in ("private", "protected"):
                private_fields.extend(declarations(section_text, False))
            elif access == "public":
                public_methods.extend(declarations(section_text, True))

                # Include inline public methods, such as exception constructors.
                inline = re.findall(
                    r"([A-Za-z_~]\w*\s*\([^{};]*\))\s*"
                    r"(?:const\s*)?(?:noexcept\s*)?\{",
                    section_text,
                    flags=re.S
                )
                for signature in inline:
                    item = clean(signature)
                    if item and not any(
                        item in existing for existing in public_methods
                    ):
                        public_methods.append(item + " { ... }")

        class_count += 1
        field_count += len(private_fields)
        public_method_count += len(public_methods)

        lines.extend([
            f"## `{name}`",
            "",
            f"*Declared in `{path.as_posix()}`.*",
            "",
            "### Data members",
            "",
        ])

        if private_fields:
            lines.extend(f"- `{item}`" for item in private_fields)
        else:
            lines.append("- No private/protected data members detected.")

        lines.extend(["", "### Public declarations", ""])

        if public_methods:
            for item in public_methods:
                lines.append(f"- `{item}`")
                signature = item.split("(", 1)[0].strip()
                method_name = signature.split()[-1] if signature else ""
                if method_name and not method_name.startswith(accessor_prefixes):
                    candidate_behavior_count += 1
        else:
            lines.append("- No public method declarations detected.")

        lines.append("")


lines.extend([
    "---",
    "",
    "## Generated inventory",
    "",
    f"- Class declarations processed: **{class_count}**",
    f"- Private/protected data member declarations detected: **{field_count}**",
    f"- Public method declarations detected: **{public_method_count}**",
    f"- Preliminary non-accessor method candidates: **{candidate_behavior_count}**",
    "",
    "The non-accessor count is a preliminary source-based estimate, not a",
    "formal count of unique assignment behaviors. Review overloaded methods,",
    "constructors, and related operations before using it as a compliance claim.",
    "",
    "This generator parses declarations; it does not replace code review.",
])

OUTPUT.write_text("\n".join(lines) + "\n")
print(f"Generated {OUTPUT}")
print(f"Classes processed: {class_count}")
print(f"Data members detected: {field_count}")
print(f"Public declarations detected: {public_method_count}")
print(f"Preliminary behavior candidates: {candidate_behavior_count}")

#!/usr/bin/env python3
"""Generate README.md index of all C files in the repo, classified by folder.

Parses the header comment of each .c file to extract the description and autor,
then writes a README.md organised by folder with a table per folder.
"""

from __future__ import annotations

import re
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[1]
README_PATH = REPO_ROOT / "README.md"

GITHUB_USER = "oriolgds"
GITHUB_REPO = "UB-Programacio"
GITHUB_BRANCH = "main"


def file_github_url(rel_path: Path) -> str:
    """Return the GitHub blob URL for a file."""
    return (
        f"https://github.com/{GITHUB_USER}/{GITHUB_REPO}/"
        f"blob/{GITHUB_BRANCH}/{rel_path.as_posix()}"
    )


def _clean(text: str) -> str:
    """Collapse whitespace and strip leading * / whitespace from a line."""
    text = re.sub(r"^\s*\*\s?", "", text)  # strip leading "* "
    text = re.sub(r"\s+", " ", text).strip()
    return text


def parse_c_file(path: Path) -> dict[str, str]:
    """Return {description, autor} parsed from a .c file header.

    Handles several header styles found in the repo:
      /* Desc
       * Autor: Name
       */
      /* Desc
       Autor: Name
       */
      /* Autor: Name
       * Desc
       */
    Falls back to (sense descripció) / (desconegut).
    """
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return {"description": "(sense descripció)", "autor": "(desconegut)"}

    # Extract the first block comment
    match = re.search(r"/\*(.*?)\*/", text, re.DOTALL)
    if not match:
        return {"description": "(sense descripció)", "autor": "(desconegut)"}

    block = match.group(1)
    lines = [ln for ln in block.splitlines() if ln.strip()]

    autor = "(desconegut)"
    desc_parts: list[str] = []

    for ln in lines:
        cleaned = _clean(ln)
        if not cleaned:
            continue
        # Detect "Autor:" anywhere in the line
        m = re.search(r"Autor\s*:\s*(.+)", cleaned, re.IGNORECASE)
        if m:
            autor = m.group(1).strip()
        else:
            desc_parts.append(cleaned)

    description = " ".join(desc_parts).strip() or "(sense descripció)"
    return {"description": description, "autor": autor}


def folder_label(rel_path: Path) -> str:
    """Human readable label for a folder path."""
    parts = rel_path.parts
    if len(parts) == 1 or rel_path.parent == Path("."):
        return "Arrel"
    return str(rel_path.parent)


def generate_readme() -> str:
    """Build the README.md content."""
    c_files = sorted(REPO_ROOT.rglob("*.c"))

    # Group by folder
    folders: dict[str, list[tuple[Path, dict[str, str]]]] = {}
    for c_file in c_files:
        rel = c_file.relative_to(REPO_ROOT)
        folder = str(rel.parent)
        info = parse_c_file(c_file)
        folders.setdefault(folder, []).append((rel, info))

    lines: list[str] = []
    lines.append("# Índex del Repositori")
    lines.append("")
    lines.append("Aquest README és un índex automàtic de tots els fitxers `.c` del repositori,")
    lines.append("generat per un *GitHub Action* a cada *push*. Els fitxers estan classificats")
    lines.append("per carpeta i mostren la descripció i l'autor extrets del capçalera de cada codi.")
    lines.append("")
    lines.append("## Estructura per carpetes")
    lines.append("")

    for folder in sorted(folders.keys()):
        label = folder if folder != "." else "Arrel"
        lines.append(f"### {label}")
        lines.append("")
        lines.append("| Fitxer | Descripció | Autor |")
        lines.append("|--------|------------|-------|")
        for rel, info in sorted(folders[folder], key=lambda x: x[0].name):
            url = file_github_url(rel)
            lines.append(
                f"| [{rel}]({url}) | {info['description']} | {info['autor']} |"
            )
        lines.append("")

    lines.append("---")
    lines.append("")
    lines.append("*Generat automàticament per [generate_readme.py](scripts/generate_readme.py)*")

    return "\n".join(lines) + "\n"


def main() -> None:
    content = generate_readme()
    README_PATH.write_text(content, encoding="utf-8")
    print(f"README.md generat a {README_PATH}")


if __name__ == "__main__":
    main()
#
# CairoDSL
# Copyright (C) 2026 Damien Warin
#
# SPDX-License-Identifier: GPL-3.0-only
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License
# version 3 only, as published by the Free Software Foundation.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
# See the GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <https://www.gnu.org/licenses/>.
#

import argparse
import json
import os
import re
import sys
import xml.etree.ElementTree as ET


def split_top_level_args(args_str: str) -> list[str]:
    """Découpe les arguments d'une signature en respectant les parenthèses imbriquées."""
    stripped = args_str.strip()
    if not stripped:
        return []
    parts = []
    depth = 0
    start = 0
    for i, ch in enumerate(stripped):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == "," and depth == 0:
            parts.append(stripped[start:i].strip())
            start = i + 1
    parts.append(stripped[start:].strip())
    return parts


def parse_signature(sig: str) -> tuple[str, int, str] | None:
    """Parse 'color(r, g, b, a)' -> ('color', 4, 'color(r, g, b, a)')."""
    m = re.match(r"^\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*\((.*)\)\s*$", sig)
    if not m:
        return None
    name = m.group(1).lower()
    raw_args = m.group(2)
    args = split_top_level_args(raw_args)
    normalized = f"{name}({', '.join(args)})" if args else f"{name}()"
    return name, len(args), normalized


def extract_bison_signatures(symbols: list[str], start_idx: int, token_to_literal: dict[str, str]):
    token = symbols[start_idx]
    if token not in token_to_literal:
        return None
    literal = token_to_literal[token]
    args = []
    depth = 0
    for sym in symbols[start_idx + 1 :]:
        if sym == "'('":
            depth += 1
            if depth > 1:
                args.append(sym)
        elif sym == "')'":
            depth -= 1
            if depth == 0:
                break
            args.append(sym)
        elif depth > 0:
            args.append(sym.strip("'"))
    args_str = "".join(args)
    argc = len(split_top_level_args(args_str))
    # Harmonise l'affichage des virgules pour matcher facilement les surcharges
    pretty_args = ", ".join(split_top_level_args(args_str))
    signature = f"{literal}({pretty_args})"
    return literal, argc, signature


def escape_cpp_string(value: str) -> str:
    return value.replace("\\", "\\\\").replace('"', '\\"')


def main():
    parser = argparse.ArgumentParser(description="Extrait mots-clés et complétions CairoDSL.")
    parser.add_argument("lexer", help="Chemin vers lexer.l")
    parser.add_argument("xml_or_output", help="parser.xml (optionnel) ou output.h")
    parser.add_argument("output", nargs="?", help="output.h (si parser.xml est fourni)")
    parser.add_argument("--extra", "-e", help="Fichier JSON optionnel (signatures + symboles)")
    args = parser.parse_args()

    if args.output is None:
        xml_path = None
        output_path = args.xml_or_output
    else:
        xml_path = args.xml_or_output
        output_path = args.output

    keywords = []
    token_to_literal = {}

    # 1. Lecture du lexer.l
    try:
        with open(args.lexer, "r", encoding="utf-8") as f:
            for line in f:
                match_token = re.search(
                    r'(?:\(\?i:\s*)?"([a-zA-Z_][a-zA-Z0-9_]*)"(?:\s*\))?\s*\{\s*return\s+(\w+);\s*\}',
                    line,
                )
                if match_token:
                    kw, token = match_token.groups()
                    kw_lower = kw.lower()
                    token_to_literal[token] = kw_lower
                    if kw_lower not in keywords:
                        keywords.append(kw_lower)
                else:
                    match_simple = re.search(r'"([a-zA-Z_][a-zA-Z0-9_]*)"', line)
                    if match_simple:
                        kw = match_simple.group(1).lower()
                        if kw not in keywords:
                            keywords.append(kw)
    except Exception as e:
        print(f"Erreur lors de la lecture de {args.lexer}: {e}")
        sys.exit(1)

    # 2. Analyse optionnelle du XML Bison (ordre préservé via dict indexé par (name, argc))
    bison_entries: dict[tuple[str, int], str] = {}
    if xml_path and os.path.exists(xml_path):
        try:
            tree = ET.parse(xml_path)
            root = tree.getroot()
            for rule in root.findall(".//grammar/rules/rule"):
                symbols = [s.text for s in rule.findall("rhs/symbol") if s.text]
                extracted = None
                if len(symbols) > 1 and symbols[0].isupper() and symbols[1] == "'('":
                    extracted = extract_bison_signatures(symbols, 0, token_to_literal)
                elif (
                    len(symbols) > 3
                    and symbols[0].isupper()
                    and symbols[1] == "'='"
                    and symbols[2].isupper()
                    and symbols[3] == "'('"
                ):
                    extracted = extract_bison_signatures(symbols, 2, token_to_literal)

                if extracted:
                    literal, argc, signature = extracted
                    key = (literal, argc)
                    if key not in bison_entries:
                        bison_entries[key] = signature
        except Exception as e:
            print(f"Attention: Impossible de parser le XML Bison {xml_path}: {e}")

    # 3. Source optionnelle (JSON) : surcharges de signatures + paramètres système
    extra_entries_by_key: dict[tuple[str, int], list[str]] = {}
    extra_symbols: list[str] = []

    if args.extra:
        if os.path.exists(args.extra):
            try:
                with open(args.extra, "r", encoding="utf-8") as f:
                    data = json.load(f)

                for raw_sig in data.get("signatures", []):
                    parsed = parse_signature(raw_sig)
                    if parsed:
                        name, argc, normalized = parsed
                        extra_entries_by_key.setdefault((name, argc), []).append(normalized)
                    else:
                        print(f"Attention: signature ignorée dans {args.extra}: {raw_sig!r}")

                for sym in data.get("symbols", []):
                    sym_str = str(sym).strip()
                    if sym_str and sym_str not in extra_symbols:
                        extra_symbols.append(sym_str)
            except Exception as e:
                print(f"Attention: Impossible de lire le fichier extra {args.extra}: {e}")
        else:
            print(f"Info: fichier extra absent ({args.extra}), ignoré.")

    # Fusion selon (name, argc) :
    # - Trouvé dans Bison : 1re occurrence remplace, suivantes ajoutent.
    # - Absent de Bison : toutes ajoutent.
    merged_completions: list[str] = []
    replaced_keys: set[tuple[str, int]] = set()
    overridden_count = 0
    added_sig_count = 0

    for key, sig in bison_entries.items():
        if key in extra_entries_by_key:
            sigs = extra_entries_by_key[key]
            replaced_keys.add(key)
            overridden_count += 1

            first_sig = sigs[0]
            if first_sig not in merged_completions:
                merged_completions.append(first_sig)

            for extra_sig in sigs[1:]:
                if extra_sig not in merged_completions:
                    merged_completions.append(extra_sig)
                    added_sig_count += 1
        else:
            if sig not in merged_completions:
                merged_completions.append(sig)

    for key, sigs in extra_entries_by_key.items():
        if key not in replaced_keys:
            for extra_sig in sigs:
                if extra_sig not in merged_completions:
                    merged_completions.append(extra_sig)
                    added_sig_count += 1

    smart_completions = merged_completions

    # 4. Écriture du header C++
    try:
        with open(output_path, "w", encoding="utf-8") as out:
            out.write("#ifndef CAIRO_DSL_KEYWORDS_H\n")
            out.write("#define CAIRO_DSL_KEYWORDS_H\n")
            out.write("#include <QStringList>\n")
            out.write("#include <QString>\n\n")

            out.write("inline QStringList getCairoDslKeywords() {\n")
            out.write("    return QStringList{\n")
            for kw in keywords:
                out.write(f'        "\\\\b{escape_cpp_string(kw)}\\\\b",\n')
            out.write("    };\n")
            out.write("}\n\n")

            out.write("inline QStringList getCairoSmartCompletions() {\n")
            out.write("    return QStringList{\n")
            for completion in smart_completions:
                out.write(f'        "{escape_cpp_string(completion)}",\n')
            out.write("    };\n")
            out.write("}\n\n")

            out.write("inline QStringList getCairoSystemSymbols() {\n")
            out.write("    return QStringList{\n")
            for sym in extra_symbols:
                out.write(f'        "{escape_cpp_string(sym)}",\n')
            out.write("    };\n")
            out.write("}\n\n")

            out.write("#endif // CAIRO_DSL_KEYWORDS_H\n")

        print(
            f"Génération réussie : {output_path} "
            f"({len(keywords)} mots-clés, {len(smart_completions)} signatures "
            f"[{overridden_count} surchargées, +{added_sig_count}], "
            f"{len(extra_symbols)} symboles système)"
        )
    except Exception as e:
        print(f"Erreur lors de l'écriture de {output_path}: {e}")
        sys.exit(1)


if __name__ == "__main__":
    main()

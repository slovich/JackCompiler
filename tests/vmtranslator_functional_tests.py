#!/usr/bin/env python3
"""Independent Hack CPU emulator checks for VMTranslator Increment 04."""

import subprocess
import sys


def signed16(value):
    value &= 0xFFFF
    return value - 0x10000 if value & 0x8000 else value


def assemble(assembly):
    labels = {}
    instructions = []
    for raw in assembly.splitlines():
        line = raw.strip()
        if not line:
            continue
        if line.startswith("(") and line.endswith(")"):
            labels[line[1:-1]] = len(instructions)
        else:
            instructions.append(line)

    symbols = {"SP": 0, "LCL": 1, "ARG": 2, "THIS": 3, "THAT": 4}
    symbols.update({f"R{i}": i for i in range(16)})
    symbols.update(labels)
    next_variable = 16
    program = []
    for instruction in instructions:
        if instruction.startswith("@"):
            operand = instruction[1:]
            if operand.isdecimal():
                value = int(operand)
            else:
                if operand not in symbols:
                    symbols[operand] = next_variable
                    next_variable += 1
                value = symbols[operand]
            if not 0 <= value <= 32767:
                raise AssertionError(f"A-instruction fora do intervalo: {instruction}")
            program.append(("A", value))
        else:
            # Validar toda a gramática C-instruction antes de executar o programa.
            # A tabela aceita somente os mnemônicos comp canônicos da ISA Hack.
            left, separator, jump = instruction.partition(";")
            if not separator:
                jump = ""
            dest, separator, comp = left.partition("=")
            if not separator:
                dest, comp = "", left
            valid_dest = {"", "M", "D", "MD", "A", "AM", "AD", "AMD"}
            valid_comp = {
                "0", "1", "-1", "D", "A", "M", "!D", "!A", "!M",
                "-D", "-A", "-M", "D+1", "A+1", "M+1", "D-1", "A-1", "M-1",
                "D+A", "D+M", "D-A", "D-M", "A-D", "M-D",
                "D&A", "D&M", "D|A", "D|M",
            }
            valid_jump = {"", "JGT", "JEQ", "JGE", "JLT", "JNE", "JLE", "JMP"}
            if dest not in valid_dest or comp not in valid_comp or jump not in valid_jump:
                raise AssertionError(
                    f"C-instruction Hack inválida na linha {len(program) + 1}: {instruction}"
                )
            program.append(("C", instruction))
    return program, labels


def run(assembly, initial_ram, stop_labels, tracked_label=None, max_steps=5_000_000):
    program, labels = assemble(assembly)
    ram = [0] * 32768
    for address, value in initial_ram.items():
        ram[address] = value & 0xFFFF

    a = d = pc = 0
    captures = {}
    tracked_entries = []

    for step in range(max_steps):
        if pc >= len(program):
            raise AssertionError(f"PC fora do programa: {pc}")

        if tracked_label and pc == labels[tracked_label]:
            tracked_entries.append((ram[1], ram[0], ram[2]))

        for label in stop_labels:
            if pc == labels[label]:
                captures[label] = {
                    "SP": ram[0], "LCL": ram[1], "ARG": ram[2],
                    "THIS": ram[3], "THAT": ram[4], "step": step,
                }
                if len(captures) == len(stop_labels):
                    return ram, captures, tracked_entries

        kind, instruction = program[pc]
        if kind == "A":
            a = instruction
            pc += 1
            continue

        if ";" in instruction:
            left, jump = instruction.split(";", 1)
        else:
            left, jump = instruction, ""
        if "=" in left:
            dest, comp = left.split("=", 1)
        else:
            dest, comp = "", left

        old_a = a
        m = ram[old_a] if 0 <= old_a < len(ram) else 0
        values = {
            "0": 0, "1": 1, "-1": -1,
            "D": d, "A": old_a, "M": m,
            "!D": ~d, "!A": ~old_a, "!M": ~m,
            "-D": -d, "-A": -old_a, "-M": -m,
            "D+1": d + 1, "A+1": old_a + 1, "M+1": m + 1,
            "D-1": d - 1, "A-1": old_a - 1, "M-1": m - 1,
            # Tabela comp da ISA Hack: somente formas canônicas aceitas pelo assembler.
            "D+A": d + old_a,
            "D+M": d + m,
            "D-A": d - old_a, "D-M": d - m, "M-D": m - d,
            "A-D": old_a - d,
            "D&A": d & old_a,
            "D&M": d & m,
            "D|A": d | old_a,
            "D|M": d | m,
        }
        if comp not in values:
            raise AssertionError(f"Computação Hack não suportada: {instruction}")
        result = values[comp] & 0xFFFF
        signed_result = signed16(result)

        if "M" in dest:
            if old_a >= len(ram):
                raise AssertionError(f"Endereço RAM inválido: {old_a}")
            ram[old_a] = result
        if "A" in dest:
            a = result
        if "D" in dest:
            d = result

        jumps = {
            "": False, "JGT": signed_result > 0, "JEQ": signed_result == 0,
            "JGE": signed_result >= 0, "JLT": signed_result < 0,
            "JNE": signed_result != 0, "JLE": signed_result <= 0, "JMP": True,
        }
        if jump not in jumps:
            raise AssertionError(f"Salto Hack não suportado: {instruction}")
        pc = old_a if jumps[jump] else pc + 1

    raise AssertionError("Limite de instruções excedido")


def generate(driver, scenario):
    completed = subprocess.run(
        [driver, scenario], check=True, text=True, capture_output=True
    )
    return completed.stdout


def check_func01(driver):
    assembly = generate(driver, "INC04-FUNC-01")
    initial = {0: 256, 1: 261, 2: 256, 3: 77, 4: 88}
    labels = [
        "Test.main$C0", "Worker.run$C1", "Worker.run$C2",
        "Helper.run$C3", "Worker.run$C4", "Test.main$C5",
    ]
    ram, c, _ = run(assembly, initial, labels)

    assert c["Test.main$C0"]["SP"] == 258
    assert c["Test.main$C0"]["ARG"] == 256
    arg0, lcl0 = c["Test.main$C0"]["ARG"], c["Test.main$C0"]["LCL"]

    assert (c["Worker.run$C1"]["ARG"], c["Worker.run$C1"]["LCL"],
            c["Worker.run$C1"]["SP"]) == (256, 263, 264)
    assert (c["Worker.run$C2"]["ARG"], c["Worker.run$C2"]["LCL"],
            c["Worker.run$C2"]["SP"]) == (256, 263, 265)
    assert (c["Helper.run$C3"]["ARG"], c["Helper.run$C3"]["LCL"],
            c["Helper.run$C3"]["SP"]) == (264, 270, 270)
    assert (c["Worker.run$C4"]["ARG"], c["Worker.run$C4"]["LCL"],
            c["Worker.run$C4"]["SP"], c["Worker.run$C4"]["THIS"],
            c["Worker.run$C4"]["THAT"]) == (256, 263, 265, 1234, 2345)
    assert (c["Test.main$C5"]["ARG"], c["Test.main$C5"]["LCL"],
            c["Test.main$C5"]["SP"], c["Test.main$C5"]["THIS"],
            c["Test.main$C5"]["THAT"]) == (arg0, lcl0, 257, 77, 88)
    assert ram[256] == 23
    print("INC04-FUNC-01: PASS — C0..C5, ARG/LCL/SP, THIS/THAT e resultado 23")


def check_func02(driver):
    assembly = generate(driver, "INC04-FUNC-02")
    initial = {0: 256, 1: 261, 2: 256, 3: 77, 4: 88}
    ram, captures, entries = run(
        assembly, initial, ["Test.main$DONE"], tracked_label="Rec.sum"
    )
    assert ram[256] == 10
    assert captures["Test.main$DONE"]["SP"] == 257
    assert len(entries) == 5, f"esperadas 5 ativações, observadas {len(entries)}"
    assert len({entry[0] for entry in entries}) == 5, "frames LCL não são distintos"
    print("INC04-FUNC-02: PASS — 5 frames simultâneos, retorno LIFO e resultado 10")



def check_bootstrap(driver):
    assembly = generate(driver, "INC05-BOOT-01")
    ram, captures, _ = run(assembly, {}, ["Sys.init"])
    entry = captures["Sys.init"]
    assert (entry["SP"], entry["LCL"], entry["ARG"]) == (261, 261, 256), entry
    print("INC05-BOOT-01: PASS — execução do Assembly transfere controle a Sys.init com SP=261, LCL=261 e ARG=256")



def check_all_arithmetic_commands(driver):
    assembly = generate(driver, "ARITH-CANONICAL")
    ram, captures, _ = run(assembly, {0: 256}, ["GLOBAL$HALT"])
    assert captures["GLOBAL$HALT"]["SP"] == 257
    assert ram[256] == 0xFFFA, f"resultado final inesperado: {ram[256]}"
    print("ARITH-CANONICAL: PASS — add/sub/neg/eq/gt/lt/and/or/not; C-instructions validadas")

def main():
    if len(sys.argv) != 2:
        raise SystemExit("Uso: vmtranslator_functional_tests.py <functional-driver>")
    driver = sys.argv[1]
    check_func01(driver)
    check_func02(driver)
    check_bootstrap(driver)
    check_all_arithmetic_commands(driver)


if __name__ == "__main__":
    main()

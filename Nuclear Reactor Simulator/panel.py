"""Compila e envia aplicações .panel ou missões .reactor para a RAM do Uno."""
from argparse import ArgumentParser
from binascii import crc_hqx
from pathlib import Path
import struct
import sys

import serial

ROOT = Path(__file__).resolve().parent

# Nome, código, valores válidos do argumento e presença de um destino.
OPS = {
    "auto": ("A", range(8), False),
    "target": ("T", range(30, 71, 10), False),
    "fault": ("F", range(1, 5), False),
    "sun": ("S", range(26), False),
    "charges": ("C", range(6), False),
    "bonus": ("B", range(256), False),
    "wait": ("W", range(1, 256), False),
    "ifheat": ("H", range(136), True),
    "ifrisk": ("R", range(101), True),
    "ifdebt": ("D", range(101), True),
    "ifmatch": ("M", None, True),
    "goto": ("J", None, True),
    "scram": ("X", None, False),
    "end": ("E", None, False),
}


REG = tuple(f"r{i}" for i in range(8))
ROW = ("red", "blue", "green", "yellow")
KEY = ("b1", "b2", "b3", "b4", "b5")
INPUT = ("pot1", "pot2", "temp", "light", "keys", "a0", "a1", "a2", "a3", "a4", "a5")
BYTE = range(256)
APP = {
    "read": ("i", REG, INPUT), "set": ("=", REG, BYTE), "copy": ("o", REG, REG),
    "add": ("+", REG, BYTE), "sub": ("-", REG, BYTE), "div": ("/", REG, range(1, 256)),
    "random": ("r", REG, BYTE), "goto": ("J", None, "label"),
    "on": ("k", KEY, "label"), "held": ("h", KEY, "label"),
    "clear": ("c",), "mask": ("m", ROW, range(32)), "bar": ("b", ROW, REG),
    "dot": ("p", ROW, REG), "led": ("l", range(1, 21), range(2)),
    "tone": ("t", range(40, 5101, 20), range(10, 2551, 10)),
    "play": ("f", REG, range(10, 2551, 10)), "mute": ("q",),
    "voltage": ("v", REG), "servo": ("s", REG), "stop": ("x",),
}


def app_op(words, labels, size):
    name, *args = words
    if name == "wait":
        if len(args) != 1 or not 1 <= int(args[0]) <= 65535:
            raise ValueError
        return struct.pack("<BH", ord("w"), int(args[0]))
    if name == "ifge":
        opcode, fields = str(REG.index(args.pop(0))), (BYTE, "label")
    else:
        opcode, *fields = APP[name]
    values = [0, 0]
    for i, field in enumerate(fields):
        if field is None:
            continue
        token = args.pop(0)
        if field == "label":
            values[i] = labels[token]
            if values[i] >= size:
                raise ValueError
        elif isinstance(field, range):
            number = int(token)
            if number not in field:
                raise ValueError
            values[i] = (number - (1 if name == "led" and i == 0 else 0)) // field.step
        else:
            values[i] = field.index(token)
    if args:
        raise ValueError
    return bytes([ord(opcode), *values])


def compile_program(path):
    if path.suffix.lower() not in (".panel", ".reactor"):
        raise ValueError("Seleciona um ficheiro .panel ou .reactor.")
    app = path.suffix.lower() == ".panel"
    code = []
    labels = {}
    for number, line in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        words = line.partition("#")[0].split()
        if not words:
            continue
        if len(words) == 1 and words[0].endswith(":"):
            label = words[0][:-1]
            if not label.isidentifier() or label in labels:
                raise ValueError(f"{path.name}:{number} · etiqueta inválida ou repetida")
            labels[label] = len(code) + int(app)
        else:
            code.append((number, words))
    size = len(code) + int(app)
    if not code or size > 80:
        raise ValueError("Usa 1 a 79 instruções em .panel ou 1 a 80 em .reactor.")
    data = bytearray([size])
    if app:
        data.extend(b"P\0\0")
    for number, words in code:
        error = f"{path.name}:{number} · instrução inválida · {' '.join(words)}"
        if app:
            try:
                data.extend(app_op(words, labels, size))
            except (ValueError, KeyError, IndexError):
                raise ValueError(error) from None
            continue
        if words[0] not in OPS:
            raise ValueError(error)
        op, valid, branch = OPS[words[0]]
        if len(words) != 1 + (valid is not None) + branch:
            raise ValueError(error)
        value = 0
        if valid is not None:
            if not words[1].isdecimal() or int(words[1]) not in valid:
                raise ValueError(error)
            value = int(words[1])
        dest = labels.get(words[-1], -1) if branch else 0
        if not 0 <= dest < len(code):
            raise ValueError(error)
        data.extend((ord(op), value, dest))
    return b"RX" + data + struct.pack("<H", crc_hqx(data, 0xffff))


def send(usb, packet):
    usb.timeout = 4
    try:
        if usb.readline().strip() != b"REACTOR1":
            raise ValueError("O Uno não confirmou o firmware do reator. Verifica a porta e a instalação.")
        usb.write(packet)
        if not usb.read_until(b"LOADED\r\n", 512).endswith(b"LOADED\r\n"):
            raise ValueError("O Uno não confirmou o programa. Volta a ligar no menu inicial.")
    finally:
        usb.timeout = 0


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("program", type=Path)
    parser.add_argument("--port")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    try:
        packet = compile_program(args.program)
        print(f"{3 * packet[2]} bytes de programa")
        if not args.check:
            port = args.port
            if not port:
                sys.path.insert(0, str(ROOT.parent / ".vscode"))
                import uno
                port = uno.detect()
            with serial.Serial(port, 115200, timeout=4, write_timeout=3) as usb:
                send(usb, packet)
            print("Aplicação em RAM." if packet[3] == ord("P") else "Missão em RAM. Ajusta os comandos e prime B5.")
    except (OSError, ValueError, serial.SerialException) as exc:
        sys.exit(str(exc))

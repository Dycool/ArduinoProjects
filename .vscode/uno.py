"""Uno R3 workspace commands. RAM runs require pyserial."""
import binascii
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
FQBN = "arduino:avr:uno"
CLI = shutil.which("arduino-cli") or r"C:\Program Files\Arduino CLI\arduino-cli.exe"
HEXAGON = ROOT / "LED Hexagon"
INTERPRETER = HEXAGON / "Interpreter.ino"

# Operands are inclusive ranges. Pins are physical Uno pin numbers.
MS = (0, 65535)
DURATION = (1, 65535)
LED = (3, 9)
HZ = (31, 65535)
COMMANDS = {
    "led": ("L", LED, (0, 1)),
    "wait": ("W", MS),
    "press": ("P", MS),
    "release": ("U", MS),
    "spin": ("S", DURATION),
    "face": ("F", (1, 6)),
    "roll": ("R", DURATION, DURATION),
    "tone": ("T", HZ, DURATION),
    "note": ("N", LED, HZ, DURATION),
    "jump": ("J", (1, 200)),
}


def compile_program(file):
    lines = []
    for number, line in enumerate(file.read_text(encoding="utf-8-sig").splitlines(), 1):
        words = line.partition("#")[0].split()
        if words:
            lines.append((number, words))
    if not 1 <= len(lines) <= 200:
        raise ValueError("Expected 1 to 200 Hexagon instructions.")
    data = bytearray()
    for number, (name, *args) in lines:
        error = f"{file.name}:{number}: invalid instruction: {name} {' '.join(args)}"
        if name not in COMMANDS:
            raise ValueError(error)
        op, *ranges = COMMANDS[name]
        if len(args) != len(ranges) or not all(arg.isdecimal() for arg in args):
            raise ValueError(error)
        values = list(map(int, args))
        if any(not low <= v <= high for v, (low, high) in zip(values, ranges)):
            raise ValueError(error)
        if name == "jump" and values[0] > len(lines):
            raise ValueError(error)
        if name == "roll" and values[1] < values[0]:
            raise ValueError(error)
        if name in ("face", "jump"):
            values[0] -= 1
        pin = values.pop(0) if name in ("led", "note") else 0
        a, b = (values + [0, 0])[:2]
        data.extend(struct.pack("<BBHH", ord(op), pin, a, b))
    return data


def send_program(port, data, validate=False):
    try:
        import serial
    except ImportError:
        raise ValueError("Install USB support with python -m pip install pyserial") from None
    action = b"V" if validate else b"G"
    header = struct.pack("<cBH", action, len(data) // 6, binascii.crc_hqx(data, 0xffff))
    with serial.Serial(port, 9600, timeout=4, write_timeout=4) as usb:
        if usb.readline().strip() != b"HEX1":
            raise ValueError("Expected the LED Hexagon interpreter. Check the board and installation.")
        usb.write(header + data)
        if usb.readline().strip() != b"OK":
            raise ValueError("Uno did not confirm the RAM program.")


def run(*args, capture=False):
    return subprocess.run([CLI, *args], check=True, stdout=subprocess.PIPE if capture else None)


def select_port(devices):
    ports = sorted({
        item["port"]["address"]
        for item in devices
        if item["port"].get("protocol") == "serial"
        and any(b.get("fqbn") == FQBN for b in item.get("matching_boards") or [])
    })
    if not ports:
        raise ValueError("No Uno R3 detected. Check USB and run Uno: List boards.")
    if len(ports) != 1:
        raise ValueError("Multiple Unos: " + ", ".join(ports) + ". Connect only the target board.")
    return ports[0]


def detect():
    devices = json.loads(run("board", "list", "--json", capture=True).stdout)
    port = select_port(devices.get("detected_ports") or [])
    print("Arduino Uno R3 on", port)
    return port


def main(mode, path=None):
    if mode == "list":
        run("board", "list")
        return
    if mode == "monitor":
        print("Serial monitor at 9600 baud. Close with Ctrl+C before uploading.")
        run("monitor", "--port", detect(), "--config", "baudrate=9600")
        return
    if mode not in ("build", "check", "upload", "install", "run", "validate"):
        raise ValueError("Expected run, validate, install, build, check, upload, monitor or list.")
    print("[1] Checking the active sketch")
    file = Path(path or os.environ.get("UNO_SKETCH", "")).resolve()
    if mode == "install":
        file = INTERPRETER
    if mode == "upload" and file.is_relative_to(HEXAGON):
        raise ValueError("Use run for Hexagon RAM programs or install for the interpreter.")
    if mode in ("run", "validate") or file.suffix.lower() == ".hexagon":
        if (not file.is_relative_to(HEXAGON) or file == INTERPRETER
                or file.suffix.lower() not in (".ino", ".hexagon") or not file.is_file()):
            raise ValueError("Select a program under LED Hexagon.")
        file = file.with_suffix(".hexagon")
        data = compile_program(file)
        print(file.relative_to(ROOT), len(data), "bytes")
        if mode in ("run", "validate"):
            send_program(detect(), data, mode == "validate")
            print("Validated on Uno." if mode == "validate" else "Running in RAM.")
        elif mode == "check":
            detect()
        return
    if not (file.is_file() and file.is_relative_to(ROOT) and file.suffix.lower() == ".ino"
            and (file == INTERPRETER or file.stem == file.parent.name)):
        raise ValueError("Open the main .ino file in ArduinoProjects and try again.")
    print(file.relative_to(ROOT))
    with tempfile.TemporaryDirectory(prefix="uno-") as temp:
        sketch = file.parent
        if file == INTERPRETER:
            sketch = Path(temp) / file.stem
            sketch.mkdir()
            shutil.copyfile(file, sketch / file.name)
        build = Path(temp) / "build"
        print("[2] Compiling for", FQBN, "and checking memory usage")
        run("compile", "--fqbn", FQBN, "--warnings", "all", "--build-path", build, sketch)
        if mode == "build":
            print("Build successful. Board unchanged.")
            return
        print("[3] Detecting USB board")
        port = detect()
        if mode == "check":
            print("Check successful. Nothing uploaded.")
            return
        print("[4] Writing flash, then reading it back for verification")
        run("upload", "--fqbn", FQBN, "--port", port, "--input-dir", build,
            "--verify", "--verbose", sketch)
        print("[5] Verified.", file.name, "is starting on", port)


if __name__ == "__main__":
    try:
        if len(sys.argv) > 3:
            raise ValueError("Usage: uno.py MODE [FILE]")
        main(*sys.argv[1:] or ["check"])
    except subprocess.CalledProcessError as error:
        print("Arduino CLI failed. See the first error above. If the port is busy, close Serial Monitor.")
        sys.exit(error.returncode)
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    except KeyboardInterrupt:
        print("Stopped.")


"""Painel local do Nuclear Reactor Simulator. Requer Python 3 e pyserial."""
from collections import deque
import struct
import time
import tkinter as tk
from tkinter import filedialog, ttk
from pathlib import Path

import serial
from serial.tools import list_ports
import panel

PACKET = struct.Struct("<28B2H2I5H")
MODES = ("Preparação", "Ensaio de LEDs", "Arranque", "Em serviço", "A arrefecer", "Fusão", "Resultados", "Aplicação")
REASONS = ("", "SCRAM manual", "Perda da rede", "Fusão do núcleo")
LEVELS = ("Iniciação", "Operador", "Veterano")
COLORS = ("#ff786d", "#55bfff", "#50deb2", "#ffc665")
BG, PANEL, INK, SOFT = "#09141e", "#112433", "#eff6fc", "#a4bfce"


def crc8(payload):
    crc = 0
    for value in payload:
        crc ^= value
        for _ in range(8):
            crc = ((crc << 1) ^ (7 if crc & 128 else 0)) & 255
    return crc


def packets(buffer):
    while len(buffer) >= 53:
        start = buffer.find(b"\xa5\x5a")
        if start < 0:
            del buffer[:-1]
            return
        del buffer[:start]
        if len(buffer) < 53:
            return
        if crc8(buffer[2:52]) != buffer[52]:
            del buffer[0]
            continue
        data = PACKET.unpack(buffer[2:52])
        del buffer[:53]
        if data[0] < len(MODES) and data[1] < len(REASONS) and data[2] < len(LEVELS):
            yield data


class Dashboard:
    def __init__(self, root):
        self.root = root
        root.title("Nuclear Reactor Simulator   /   Sala de controlo")
        root.geometry("1060x740")
        root.minsize(890, 650)
        root.configure(bg=BG)
        self.usb = None
        self.buffer = bytearray()
        self.history = deque(maxlen=300)
        self.last = 0
        self.mode = None
        self.mission = None
        top = tk.Frame(root, bg=BG)
        top.pack(fill="x", padx=24, pady=18)
        tk.Label(top, text="Nuclear Reactor Simulator", bg=BG, fg=INK,
                 font=("Segoe UI", 18, "bold")).pack(side="left")
        self.connect = ttk.Button(top, text="Ligar", command=self.toggle)
        self.connect.pack(side="right", padx=(8, 0))
        self.ports = ttk.Combobox(top, state="readonly", width=11, postcommand=self.scan)
        self.ports.pack(side="right")
        self.choose = ttk.Button(top, text="Abrir em RAM…", command=self.pick)
        self.choose.pack(side="right", padx=8)
        self.default = ttk.Button(top, text="Jogo base", command=lambda: self.select(None))
        self.default.pack(side="right")
        ttk.Button(top, text="Como jogar", command=self.tutorial).pack(side="right", padx=6)
        root.bind("<F1>", lambda _: self.tutorial())
        self.scan()
        self.canvas = tk.Canvas(root, bg=BG, highlightthickness=0)
        self.canvas.pack(fill="both", expand=True, padx=24, pady=(0, 20))
        root.protocol("WM_DELETE_WINDOW", self.close)
        self.canvas.bind("<Configure>", lambda _: self.render())
        self.message = "Seleciona a porta do Uno antes de iniciar a partida. A ligação USB reinicia a placa."
        self.tick()

    def tutorial(self):
        if hasattr(self, "help_window") and self.help_window.winfo_exists():
            self.help_window.lift()
            return
        win = self.help_window = tk.Toplevel(self.root)
        win.title("Como jogar · F1")
        win.geometry("590x610")
        win.bind("<Escape>", lambda _: win.destroy())
        scroll = ttk.Scrollbar(win)
        scroll.pack(side="right", fill="y")
        body = tk.Text(win, bg=BG, fg=INK, font=("Segoe UI", 11), wrap="word",
                       padx=22, pady=16, relief="flat", yscrollcommand=scroll.set)
        body.pack(fill="both", expand=True)
        scroll.configure(command=body.yview)
        body.tag_configure("title", foreground=COLORS[2], font=("Segoe UI", 16, "bold"))
        body.tag_configure("section", foreground=COLORS[1], font=("Segoe UI", 13, "bold"), spacing3=6)
        for line in Path(__file__).with_name("ComoJogar.md").read_text(encoding="utf8").splitlines():
            tag = "section" if line.startswith("##") else "title" if line.startswith("#") else "body"
            body.insert("end", line.lstrip("# ") + chr(10), tag)
        body.configure(state="disabled")

    def pick(self):
        name = filedialog.askopenfilename(initialdir=panel.ROOT,
                                          filetypes=[("Programa", "*.reactor *.panel")])
        if name:
            self.select(Path(name))

    def select(self, path):
        self.mission = path
        name = path.name if path else "Jogo base"
        self.message = f"{name} · Ao ligar, o Uno reinicia. Inicia o jogo depois da ligação."
        self.render()

    def scan(self):
        devices = sorted(port.device for port in list_ports.comports())
        self.ports["values"] = devices
        if self.ports.get() not in devices:
            self.ports.set(devices[0] if len(devices) == 1 else "")

    def toggle(self):
        if self.usb:
            self.disconnect("Ligação encerrada.")
        elif self.ports.get():
            try:
                packet = panel.compile_program(self.mission) if self.mission else None
                self.usb = serial.Serial(self.ports.get(), 115200, timeout=0, write_timeout=3)
                if packet:
                    panel.send(self.usb, packet)
                self.connect.configure(text="Desligar")
                self.ports.configure(state="disabled")
                self.choose.configure(state="disabled")
                self.default.configure(state="disabled")
                self.message = "A aguardar telemetria do reator…"
                self.buffer.clear()
                self.history.clear()
                self.last = time.monotonic()
            except (OSError, ValueError, serial.SerialException) as exc:
                self.disconnect(str(exc))
        self.render()

    def disconnect(self, message):
        if self.usb:
            self.usb.close()
            self.usb = None
        self.connect.configure(text="Ligar")
        self.ports.configure(state="readonly")
        self.choose.configure(state="normal")
        self.default.configure(state="normal")
        self.message = (self.mission.name + " · " if self.mission else "") + message
        self.mode = None

    def close(self):
        self.disconnect("")
        self.root.destroy()

    def tick(self):
        if self.usb:
            try:
                self.buffer.extend(self.usb.read(4096))
                for data in packets(self.buffer):
                    if data[0] in (0, 2) and self.mode != data[0]:
                        self.history.clear()
                    self.mode = data[0]
                    self.data = data
                    self.history.append(data[6:10])
                    self.last = time.monotonic()
                    self.render()
                if time.monotonic() - self.last > 4:
                    self.disconnect("Sem telemetria. Confirma a porta e o firmware do reator.")
                    self.render()
            except (OSError, serial.SerialException) as exc:
                self.disconnect(str(exc))
                self.render()
        self.root.after(70, self.tick)

    def render(self):
        c = self.canvas
        c.delete("all")
        width, height = c.winfo_width(), c.winfo_height()
        if width < 100:
            return

        def label(x, y, text, size=11, color=INK, bold=False):
            c.create_text(x, y, anchor="nw", text=text, fill=color,
                          font=("Segoe UI", size, "bold" if bold else "normal"))

        if self.mode is None:
            c.create_text(16, 20, anchor="nw", width=width-36, text=self.message,
                          font=("Segoe UI", 13), fill=SOFT)
            return
        d = self.data
        compact = bool(d[24] & 32)
        real = bool(d[24] & 128)
        adc = "ADC     " + "       ".join(f"A{i}   {v:4}" for i, v in zip((0,2,3,1,4) if compact else range(5), d[32:35 if compact and not real else 37]))
        if compact:
            adc += "     ·     A3 teclado     ·     B1 " + ("premido" if d[24] & 64 else "solto") + ("     ·     A1 luz / A4 TMP36" if real else "     ·     Ambiente e luz simulados")
        if self.mode == 7:
            title = self.mission.stem if self.mission else "Aplicação"
            label(0, 0, f"{title}   /   RAM", 17, COLORS[2], True)
            for i, mask in enumerate(d[12:16]):
                for j in range(5):
                    x = j * (width / 5)
                    y = 70 + i * 64
                    c.create_rectangle(x, y, x + width / 5 - 12, y + 46,
                                       fill=COLORS[i] if mask & (1 << j) else PANEL, outline="")
            label(0, 360, "     ".join(f"r{i} = {v}" for i, v in enumerate(d[4:12])), 12)
            label(0, 415, adc, 11, SOFT)
            label(0, 490, "Mantém B1 premido 3 s para voltar ao reator.", 12)
            return
        seconds = d[30]
        label(0, 0, f"{MODES[d[0]]}    /    {LEVELS[d[2]]}    /    {seconds//60:02}:{seconds%60:02}", 13, COLORS[2], True)
        label(width-410, 0, f"{d[31]} kWh      {d[28]} pontos      Recorde  {d[29]}", 12)
        names = ("Núcleo", "Caudal", "Produção", "Pressão")
        units = ("°C", "%", "MW", "u")
        span = width / 4
        for i, value in enumerate(d[6:10]):
            x = i * span
            c.create_rectangle(x, 44, x+span-7, 152, fill=PANEL, outline="")
            label(x+14, 54, names[i], 11, SOFT)
            label(x+14, 80, f"{value} {units[i]}", 22, COLORS[i], True)
            c.create_rectangle(x+14, 136, x+14+(span-35)*min(value/160, 1), 141,
                               fill=COLORS[i], outline="")
        top, bottom = 194, height - 220
        label(0, 163, "Últimos 60 s   /   valores nas unidades acima", 10, SOFT)
        for value in range(0, 161, 40):
            y = bottom - (bottom-top)*value/160
            c.create_line(42, y, width, y, fill="#233d4d")
            label(0, y-9, value, 9, SOFT)
        if len(self.history) > 1:
            for i, color in enumerate(COLORS):
                points = []
                for j, sample in enumerate(reversed(self.history)):
                    points.extend((width-2-j*(width-45)/299, bottom-(bottom-top)*min(160,sample[i])/160))
                c.create_line(*points, fill=color, width=2)
        y = bottom + 18
        deadline = f"{d[26]} s" if d[26] else "missão"
        label(0, y, f"Pedido   {d[10]} ± {10-d[3]} MW    ·    {deadline}", 13, COLORS[2] if d[24]&4 else INK, True)
        label(width*0.43, y, f"Risco {d[11]}%     Danos {d[12]}%     Dívida {d[13]}%", 12,
              COLORS[0] if max(d[11:14]) >= 70 else INK)
        label(0, y+37, f"Potência {d[4]}%     Bomba {d[5]}%     Esforço {d[25]}%     Reservas {d[15]}     Purga em {d[16]/10:.1f} s")
        label(0, y+67, f"Ambiente {d[23]} °C     Luz {d[22]}%     Sol {d[18]/10:.1f} s     Frio extra {d[17]/10:.1f} s     Reparação {d[21]/10:.1f} s")
        alerts = []
        if d[24] & 16:
            alerts.append("RAM")
        if d[14]:
            hint = "B4 para identificar" if compact else "medir TP"
            alerts.append(f"Avarias {bin(d[14]).count('1')} · {hint}")
        if d[19]:
            alerts.append(f"Oficina · opção {d[20]}")
        if d[24] & 1:
            alerts.append("TMP36 fora de gama")
        if (real or not compact) and d[0] == 3 and not d[24] & 2:
            alerts.append("Luz sem calibração")
        if d[1]:
            alerts.append(REASONS[d[1]])
        label(0, y+104, "    /    ".join(alerts) or "Sem avisos", 12, COLORS[3] if alerts else COLORS[2], True)
        label(0, y+148, adc, 11, SOFT)


if __name__ == "__main__":
    window = tk.Tk()
    import sys
    app = Dashboard(window)
    if len(sys.argv) == 3 and sys.argv[1] == "--port":
        app.ports.set(sys.argv[2])
        app.toggle()
    window.mainloop()

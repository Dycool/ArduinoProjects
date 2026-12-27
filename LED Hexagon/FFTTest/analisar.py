"""FFT local do buzzer. O áudio fica em memória."""
from datetime import datetime
import numpy as np


def analisar(audio, fs):
    n = round(0.8 * fs)
    passo = round(0.1 * fs)
    janela = np.hanning(n)
    freq = np.fft.rfftfreq(n, 1 / fs)
    banda = (freq >= 970) & (freq <= 1030)

    def espectro(trecho, fator=1):
        dados = (trecho - trecho.mean()) * janela
        amp = 2 * np.abs(np.fft.rfft(dados, n * fator)) / janela.sum()
        return 20 * np.log10(np.maximum(amp, 1e-14))

    trechos = [audio[i:i+n] for i in range(0, len(audio)-n+1, passo)]
    niveis = [espectro(x)[banda].max() for x in trechos]
    ligado = int(np.argmax(niveis))
    # Escolher uma janela de referência separada do tom.
    candidatos = [i for i in range(len(trechos)) if abs(i-ligado)*passo >= 2*fs]
    if not candidatos:
        raise ValueError("Gravação demasiado curta.")
    desligado = min(candidatos, key=lambda i: niveis[i])
    if niveis[ligado] - niveis[desligado] < 10:
        raise ValueError("Tom indistinto. Verifica o microfone e repete o teste.")

    picos = espectro(trechos[ligado], 16)
    eixo = np.fft.rfftfreq(n * 16, 1 / fs)
    for h in (1, 3, 5, 7, 9):
        indices = np.flatnonzero(abs(eixo - h*1000) <= h*20)
        if indices.size:
            i = indices[picos[indices].argmax()]
            print(f"{h}  {eixo[i]:8.1f} Hz  {picos[i]:6.1f} dBFS")
    return np.column_stack((freq, espectro(trechos[ligado]), espectro(trechos[desligado])))


if __name__ == "__main__":
    import sounddevice as sd
    import sys
    from pathlib import Path

    pasta = Path(__file__).resolve().parent
    sys.path.insert(0, str(pasta.parents[1] / ".vscode"))
    import uno

    mic = sd.query_devices(kind="input")
    fs = int(mic["default_samplerate"])
    print("Microfone", mic["name"])
    programa = uno.compile_program(pasta / "FFTTest.hexagon")
    porta = uno.detect()
    input("Carrega em Enter para gravar 7 s e iniciar o teste em RAM.")
    audio = sd.rec(7*fs, samplerate=fs, channels=1, dtype="float32")
    try:
        uno.send_program(porta, programa)
        sd.wait()
    finally:
        sd.stop()
    dados = analisar(audio[:, 0], fs)
    nome = datetime.now().strftime("FFT-%Y%m%d-%H%M%S.csv")
    with open(nome, "x", encoding="utf-8-sig") as ficheiro:
        print("Frequência (Hz);Ligado (dBFS);Desligado (dBFS)", file=ficheiro)
        for f, on, off in dados:
            print(f"{f:.2f};{on:.3f};{off:.3f}".replace(".", ","), file=ficheiro)
    print(nome)


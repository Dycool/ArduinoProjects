# FFT do piezo

[FFTTest.hexagon](FFTTest.hexagon) espera 1,8 s depois do arranque e toca 1000 Hz durante 2 s. O programa não usa o botão.

## Medição anterior

No Razer Seiren V3 Mini a 48 kHz, a fundamental ficou perto de 998,3 Hz e o pico mais forte em 2995,1 Hz. Os níveis em dBFS referem-se à gravação digital.

![FFT do buzzer](resultados/FFT-buzzer.png)

[Espectro completo em CSV](resultados/FFT-buzzer.csv)

## Nova medição

1. Liga o Uno com o [intérprete instalado](../README.md) e fecha o monitor série.
2. Num terminal aberto nesta pasta, instala as dependências com `python -m pip install numpy sounddevice pyserial`.
3. Executa `python analisar.py`. Confirma o microfone indicado e prime Enter para iniciar a gravação e enviar o teste para a RAM.
4. O script capta sete segundos em memória, mostra os picos e cria um CSV com a data e a hora na pasta atual. A gravação não é guardada.

Para voltar ao dado, executa [Dice.hexagon](../Dice/Dice.hexagon) em RAM.

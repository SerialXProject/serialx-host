<div align="center">
  <img src="banner.png" alt="SerialX Icon" width="100%">

  # SerialX Host

  [![SerialX Host](https://img.shields.io/badge/SerialX_Host-v1.2.0-blue)](https://serialxproject.github.io/serialx-docs)
  ![C++](https://img.shields.io/badge/C++-11-00599C?logo=cplusplus&logoColor=white)
  ![Arduino](https://img.shields.io/badge/Arduino-Serial-00979D?logo=arduino&logoColor=white)
  ![Net](https://img.shields.io/badge/Net-TCP-00599C)

  Una libreria Arduino **leggera e veloce** per debug remoto, controllo e test di dispositivi embedded via porta seriale.
</div>

---

**SerialX Host** permette di leggere/scrivere variabili e richiamare funzioni tramite comandi testuali senza dover ricompilare il codice.

Oltre all'utilizzo tramite porte seriali virtualizzate e Arduino emulato, la libreria supporta anche la comunicazione di rete tramite il nuovo protocollo **TCP/Net**, espandendone l'uso ai programmi C++ Desktop in modo nativo (non più *Arduino-Only*).

**Documentazione completa:** [SerialX Docs](https://serialxproject.github.io/serialx-docs)

## Installazione

**PowerShell — Solo Arduino IDE:**

```powershell
.\install-arduino-library.ps1
```

Questo script serve esclusivamente per installare la libreria in **Arduino IDE** (non per l'integrazione in progetti C++ Desktop). Per altri metodi di installazione, consulta la [documentazione completa](https://serialxproject.github.io/serialx-docs).

## Configurazione

Modifica il file `src/config.h` per personalizzare:

- Limiti di variabili e funzioni
- Disabilitazione delle funzionalità (batch, JSON, timestamp, logging)
- Ottimizzazioni della memoria

Per i dettagli completi sulle singole opzioni, fai riferimento alla documentazione ufficiale.

## Quick Start

### Setup Minimo (Esempio Arduino)

```cpp
#include "SerialXShell.h"

int counter = 0;
SerialXShell shell(9600, 10, 5);

void reset() {
    counter = 0;
}

int getTemp() {
    return 5;
}

void setup() {
    shell.startCommunication();
    shell.addVariable(new SerialVariable("counter", counter, true));
    shell.addVirtualVariable(new SerialVirtualVariable("temp", getTemp));
    shell.addFunction(new SerialFunction("reset", reset));
}

void loop() {
    shell.shellLoop();
}
```

#### Autenticazione (Opzionale)

È possibile proteggere la sessione passando una chiave nel costruttore:

```cpp
SerialXShell shell(9600, 10, 5, "myKey");  // Con password
```

Prima di inviare altri comandi da seriale, esegui:

```text
akey myKey
```

### Comandi per interfacciarsi (Seriale o Net/Tcp)

I comandi appartengono al linguaggio **SerialX_JIT** (consulta la [documentazione](https://serialxproject.github.io/serialx-docs/languages/serialx_jit/syntax/) per l'uso completo e la lista dei comandi):

```text
h                    # Help - Lista variabili
gb led               # Leggi bool
gi counter           # Leggi int
sb led 1             # Scrivi bool
r reset              # Esegui funzione
```

> **Suggerimento:** per comunicare in modo più semplice è consigliato usare la [shell apposita](https://github.com/serialxproject/serialx-shell).

## Problemi Comuni

> **Importante — La variabile non si aggiorna:** assicurati che la variabile sia dichiarata come **globale** e non locale all'interno di `setup()`.
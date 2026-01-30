# CommonAssignmentAvlSearch

## Descrizione del Progetto

Questo progetto implementa e confronta le performance di algoritmi di ricerca su **alberi AVL** utilizzando diverse tecnologie di **High Performance Computing (HPC)**. L'obiettivo è analizzare l'efficienza di tre approcci di parallelizzazione:

- **Sequential**: Implementazione sequenziale classica (baseline)
- **MPI + OpenMP**: Parallelizzazione ibrida con Message Passing Interface e OpenMP
- **CUDA + OpenMP**: Parallelizzazione su GPU utilizzando CUDA e OpenMP

Il progetto compila ciascuna implementazione con diversi livelli di ottimizzazione del compilatore (O0, O1, O2, O3) e supporta sia chiavi intere che floating-point. Esegue test automatici, raccoglie metriche di performance e genera grafici e tabelle comparative per valutare speedup e scalabilità.

## Prerequisiti

Prima di eseguire il progetto, assicurati di avere installato:

* **MPICH** - Implementazione MPI per la parallelizzazione distribuita
* **Python 3** - Per gli script di automazione e analisi
* **OpenMP** - Per la parallelizzazione multi-thread
* **CUDA** - Per l'esecuzione su GPU NVIDIA

### Installazione Dipendenze Python

Il progetto richiede le librerie Python `matplotlib` e `pandas` per generare grafici e tabelle. Per installarle:

```bash
pip install matplotlib pandas
```

Oppure usa il comando Makefile:

```bash
make download_dependencies
```

## Come Eseguire il Progetto

### 1. Preparazione Ambiente

Naviga nella cartella contenente il Makefile:

### 2. Pulizia (Opzionale)

Per rimuovere build precedenti e risultati:

```bash
make clean
```

### 3. Compilazione

Compila tutti i codici sorgente con diversi livelli di ottimizzazione (O0, O1, O2, O3) per entrambi i tipi di chiavi (int e float):

```bash
make all
```

Questo comando:
- Crea le directory necessarie (`Build`, `Log`, `Result`, ecc.)
- Genera i file di dati per i test
- Compila le implementazioni **Sequential**, **MPI+OpenMP** e **CUDA+OpenMP**
- Produce eseguibili con 4 livelli di ottimizzazione per ciascuna implementazione

### 4. Esecuzione Test e Generazione Risultati

Esegui i benchmark, raccogli le metriche di performance e genera grafici e tabelle:

```bash
make test
```

Questo comando esegue automaticamente:
- Test di ricerca su alberi AVL con diverse dimensioni
- Misurazioni dei tempi di esecuzione per ogni implementazione
- Generazione di grafici comparativi
- Creazione di tabelle con i risultati

## Struttura dei Risultati

Dopo l'esecuzione, i risultati saranno organizzati come segue:

- **`Log/`** - File di log con output degli algoritmi ed eventuali errori
- **`Result/Data/`** - Tempi di esecuzione medi, organizzati per livello di ottimizzazione
- **`Result/RawData/`** - Dati grezzi delle singole esecuzioni
- **`Result/Table/`** - Tabelle riassuntive in formato testuale
- **`Result/Plots/`** - Grafici comparativi delle performance

## Comandi Makefile Disponibili

| Comando | Descrizione |
|---------|-------------|
| `make all` | Compila tutti i codici con tutti i livelli di ottimizzazione |
| `make test` | Esegue i test e genera risultati, grafici e tabelle |
| `make clean` | Rimuove build e risultati precedenti |
| `make download_dependencies` | Installa le dipendenze Python necessarie |
| `make analyze` | Analizza i dati grezzi e genera tabelle (senza rieseguire i test) |


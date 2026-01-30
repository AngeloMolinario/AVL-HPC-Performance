import pandas as pd
import matplotlib.pyplot as plt
from matplotlib.ticker import FormatStrFormatter
import os

def leggi_file_csv(file_path):
    # Leggi il file CSV con l'intestazione specificata
    intestazione = ["MODE", "MPI", "OMP", "BLOCK", "TOTAL", "CREATION", "SEARCH", "COMMUNICATION", "LINEARIZATION"]
    df = pd.read_csv(file_path, header=None, delimiter=';', names=intestazione)    
    return df

def aggiungi_colonna_speed_up(df):
    '''
        Funzione che aggiunge le colonne di speed up al dataframe
    '''
    sequential_mode = ['B_SEQUENTIAL','E_SEQUENTIAL']
    for mode in sequential_mode:
        sequential_search = df.loc[df['MODE']==mode,'SEARCH'].values[0]
        #Speed up considerando la linearizzazione
        df[f'SPEED_UP_L_{mode[0]}'] = sequential_search / (df['SEARCH']+df['LINEARIZATION']+df['COMMUNICATION'])
        #Speed up non considerando la linearizzazione
        df[f'SPEED_UP_NL_{mode[0]}'] = sequential_search / (df['SEARCH']+df['COMMUNICATION'])                
    
    df.loc[df['MODE'].isin(sequential_mode),[f'SPEED_UP_L_{mode[0]}' for mode in sequential_mode]] = 1        
    df.loc[df['MODE'].isin(sequential_mode),[f'SPEED_UP_NL_{mode[0]}' for mode in sequential_mode]] = 1           
    pd.options.display.float_format = '{:.6f}'.format
    return df

def create_table(filepath):    
    # Creazione della tabella con matplotlib
    fig, ax = plt.subplots(figsize=(20, 10))
    ax.axis('tight')
    ax.axis('off')
    dati_tabella = leggi_file_csv(filepath)
    dati_tabella = aggiungi_colonna_speed_up(dati_tabella)
    # Creazione della tabella utilizzando la funzione table di matplotlib
    tabella = ax.table(cellText=dati_tabella.values, colLabels=dati_tabella.columns, loc='center', cellLoc='center', cellColours=None)

    # Modifica dello stile della tabella
    tabella.auto_set_font_size(False)
    tabella.set_fontsize(8)
    
    tabella.auto_set_column_width(col=list(range(len(dati_tabella.columns))))

    size = os.path.split(filepath)[1].split('_')[1].split('.')[0]
    ax.set_title(size+" Nodes", fontweight ="bold")     
    # Mostra la tabella
    
    # Salva la tabella come immagine
    x,filename = os.path.split(filepath)
    filename = os.path.join(x.replace("Data","Table"),filename.split(".")[0]+'.png')
    print(filename)
    plt.savefig(filename, dpi=800)
    print(f"Saved table to {filename}")

def get_csv_file_list(directory, files=[]):    
    '''
        Funzione che prende i file nella cartella directory
    '''
    for file in os.listdir(directory):
        file = os.path.join(directory,file)
        if(not os.path.isfile(file)):            
            get_csv_file_list(file, files)
        else:
            files.append(file)
    return files
    
    
base_dir = "./Result/Data"
files = get_csv_file_list(base_dir)
for i in files:    
    print(i)
    create_table(i)


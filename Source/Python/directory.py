import os
import sys
import shutil

def remove_all_directories():
    '''
        This function removes all files and directories contained in the dir array
        
        @param dir: array of directories to remove
    '''    
    dirs = [
        "./Log",
        "./Build",
        "./Result",
        "./Data"
    ]
    for dir in dirs:
        if(os.path.exists(dir)):
            try:
                shutil.rmtree(dir)
                print(f"La cartella '{dir}' e tutti i suoi contenuti sono stati rimossi con successo.")
            except OSError as e:
                print(f"Errore durante la rimozione della cartella '{dir}': {e}")
    
def create_all_directoris():
    '''
        Function that creates all directories needed
    '''    
    dir_list = [
        "./Build",
        "./Build/object",
        "./Log",
        "./Data",
        "./Result" ,     
        "./Result/RawData",
        "./Result/Data",
        "./Result/Table"
    ]    
    for i in range(0,4):
        dir_list.append(f"./Result/RawData/opt{i}")
        dir_list.append(f"./Result/RawData/opt{i}/int")
        dir_list.append(f"./Result/RawData/opt{i}/float")
        dir_list.append(f"./Result/Data/opt{i}")
        dir_list.append(f"./Result/Data/opt{i}/int")
        dir_list.append(f"./Result/Data/opt{i}/float")
        dir_list.append(f"./Result/Table/opt{i}")
        dir_list.append(f"./Result/Table/opt{i}/int")
        dir_list.append(f"./Result/Table/opt{i}/float")

    for dir in dir_list:
        if(not os.path.exists(dir)):
            print(f"Done creating {dir}")
            os.mkdir(dir)
        else:        
            print(f"{dir} already exists")


if __name__ == "__main__":
    mode = int(sys.argv[1])
    if(mode == 0):
        create_all_directoris()
    elif(mode == 1):
        remove_all_directories()
    else:
        print("Error: Unknown mode")    
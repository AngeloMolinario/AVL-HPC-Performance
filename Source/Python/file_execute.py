import subprocess
import sys
import os

def execute(command):
    try:
        os.system(command)       
    except subprocess.CalledProcessError as e:
        print(f"Errore durante l'esecuzione del comando '{command}': {e}")

def get_program_list(filter_program):
    directory = "./Build"
    program_list = []
    for i in os.listdir(directory):
        if('object'not in i):
            for item in filter_program:
                if item.upper() in i.upper():
                    program_list.append(os.path.join(directory,i))
    return program_list

def execute_mpi(filename,max_rank, max_thread, dataToFind, it_string):
    '''
        This function create the command string for the execution of the MPI program and
        execute it. There will be an execution for each possible combination of max_thread and max_rank
        
        @param filename : name of the MPI execution file
        @param max_rank : maximun numeber of mpi process 
        @param max_thread : maximun numeber of openMP thread
        @param dataToFind : Data to find in the tree        
    '''
    tmp = filename.split('_')
    opt = tmp[len(tmp)-1][1]    
    for inputFile in os.listdir("./Data"):        
        inputFile = os.path.join("./Data",inputFile)
        for mpi in range(1, max_rank+1):
            for omp in  max_thread:
                command = f"mpiexec -n {mpi} {filename} {omp} {dataToFind} {inputFile} {opt}"
                print(it_string+command)
                execute(command)

def execute_cuda(filename, max_thread, block_array, dataToFind, it_string):
    '''
        This function create the command string for the execution of the CURA_OMP program and
        execute it.
        
        @param filename : name of the MPI execution file        
        @param max_thread : maximun numeber of openMP thread
        @param dataToFind : Data to find in the tree        
    '''
    
    tmp = filename.split('_')
    opt = tmp[len(tmp)-1][1]    
    for inputFile in os.listdir("./Data"):
        for block in block_array.split(" "):
            for omp in  max_thread:                
                files = os.path.join("./Data",inputFile)            
                command = f"{filename} {block} {omp} {dataToFind} {files} {opt}"
                print(it_string+command)
                execute(command)

def execute_sequential(filename, dataToFind, it_string):
    '''
        This function create the command string for the execution of the sequential program and
        execute it.
        
        @param filename : name of the MPI execution file
        @param max_rank : maximun numeber of mpi process 
        @param max_thread : maximun numeber of openMP thread
        @param dataToFind : Data to find in the tree        
    '''
    tmp = filename.split('_')
    opt = tmp[len(tmp)-1][1]    
    for inputFile in os.listdir("./Data"):        
        files = os.path.join("./Data",inputFile)            
        command = f"{filename} {files} {dataToFind} {opt}"
        print(it_string+command)
        subprocess.run(command, check=True)


if __name__ == "__main__":
    argv = sys.argv
    max_mpi = int(argv[1])
    max_thread = int(argv[2])
    omp = []
    for i in range(1, max_thread):
        if(2**i <= max_thread):
            omp.append(2**i)
    blocks = argv[3]
    dataToFind = str(argv[4])
    it = int(argv[5])
    filter_program = argv[6].lower().split(" ") # To execute only cuda on colab
    
    program = get_program_list(filter_program)
    for i in range(0,it):
        for item in program:            
            if 'cuda' in item.lower():
                execute_cuda(item,omp, blocks, dataToFind, f"{i} di {it} : ")
            elif 'sequential' in item.lower():
                execute_sequential(item, dataToFind, f"{i} di {it} : ")
            elif 'mpi' in item.lower():
                execute_mpi(item,max_mpi,omp, dataToFind, f"{i} di {it} : ")
            else:
                print("Unknown option")
                break        
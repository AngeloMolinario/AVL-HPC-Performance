import os
import sys
import statistics

def write_data_to_file(filepath, data):
    ''' 
        This function writes a string to the specified filepath.
        The string is created dinamically from the data in input and has the following format:
        
        MODALITY;MPI;OMP:BLOCK;TOTAL_TIME;CREATION_TIME;SEARCH_TIME;COMMUNICATION_TIME;LINEARIZATION_TIME
        
        where MPI is the numbero of MPI process, OMP is the number of OpenMP process and BLOCK is the block size
        used for the GPGPU computation
        
        @param filepath: path to write the analyzed data
        @param data: dictionary containing the data
    '''
    string = []
    print(filepath)
    with open(filepath, 'w') as file:
        for mod in data.keys():
            if "SEQUENTIAL" in mod:
                s = f'{mod};0;0;0;'
                for key in data[mod].keys():
                    s+=f'{data[mod][key]:.9f};'                      
                string.append(s)
            else:                                        
                for key in data[mod].keys():                    
                    for omp in data[mod][key].keys():
                        s= f'{mod};{key};{omp};0;'
                        for time in data[mod][key][omp].keys():
                            s+=f'{data[mod][key][omp][time]:.9f};'                                        
                        string.append(s)
        for i in string:
            file.write(i[:-1]+"\n")
            
def get_map_from_fields(fields, time_map={}):
    '''
        This function creates an empty array for each key if time_map isn't initialized
        otherwise the function appends at the correct location the time from the fields array.

        @param fields: array containing the time
        @param time_map: dictionary containing the other data
        
        @return dictionary containing an array of time for each different time
    '''
    keys = ['total_time','creation_time','search_time','communication_time','linearization_time']    
    if len(time_map)==0 :        
        for i in keys :
            time_map[i]=[]
        
    time_map[keys[0]].append(float(fields[0]))
    time_map[keys[1]].append(float(fields[1]))
    time_map[keys[2]].append(float(fields[2]))
    time_map[keys[3]].append(float(fields[3]))
    time_map[keys[4]].append(float(fields[4]))
    
    return time_map

def read_raw_data(filepath):
    ''' 
        This function reads raw data from a file and inserts it into a dictionary,
        dividing it based on the mode, the number of MPI threads, OMP threads, and the block size.

        @param filepath : path to the file containing the raw data        
        @return {} : dictionary containing the raw data
    '''
    data = {}
    with open(filepath, 'r') as file:
        lines = file.readlines()
        for line in lines:
            line = line.strip()
            fields = line.split(";")
            modality = fields[0].upper()
            mpi = int(fields[1])
            omp = int(fields[2])
            block = int(fields[3])
            data_fields =   fields[4:]            
            
            if "SEQUENTIAL" in modality:          
                data.setdefault(modality,dict())
                data[modality] = get_map_from_fields(data_fields,data[modality])
                       
            elif("MPI_OMP" in modality):
                data.setdefault('MPI_OMP',dict())
                data["MPI_OMP"].setdefault(mpi,dict())                
                data["MPI_OMP"][mpi].setdefault(omp,dict())                                                   
                data[modality][mpi][omp]=get_map_from_fields(data_fields,data[modality][mpi][omp])
            elif "CUDA_OMP" in modality:
                data.setdefault('CUDA_OMP',dict())
                data["CUDA_OMP"].setdefault(block,dict())                
                data["CUDA_OMP"][block].setdefault(omp,dict())                                                   
                data[modality][block][omp]=get_map_from_fields(data_fields,data[modality][block][omp])                
            else:
                print("Unknown modality")                        
    return data

def compute_mean(array, standard_deviation_threashold=2):
    '''
        This function calculates the average value of the elements in an array, 
        excluding values that deviate too much from the standard deviation.
        
        @param array : array of data
        @param soglia_deviazione_standard : threashold for standard deviation
        
    '''
    if len(array) == 0:
        return 0.0
    
    mean = statistics.mean(array)
    standard_deviation = statistics.stdev(array)
    
    filterd_value = [value for value in array if abs(value - mean) <= standard_deviation_threashold * standard_deviation]        
    return statistics.mean(filterd_value)
        
def analyze_raw_data(data):
    '''        
        This function takes a raw data map as input and calculates the mean
        for each time array within the data, excluding any values that differ 
        significantly from each other. 
        
        @param data : map that contains the raw data
        @return : dict containing the average time instead of an array of times        
    '''
    
    # if the dict data is empty than we don't have data to analyze
    if len(data) == 0:
        return
    
    """
        There can be four modes:
        
            - B_Sequential -> Sequential time for binary search
            - E_Sequential -> Sequential time for exstausive search
            - MPI_OMP (field 1: number of MPI threads - field 2: number of OpenMP threads)
            - CUDA_OMP (field 1: block size - field 2: number of OpenMP threads)
            
        The sequential mode has some missing fields compared to the other two; 
        therefore, it is considered separately. The other two modes have the same
        number of fields but differ in the meaning of the fields.
    """
    for mod in data.keys():
        if  "SEQUENTIAL" in mod:
            for key in data[mod].keys():
                data[mod][key] = compute_mean(data[mod][key])                    
        else:                        
            for key in data[mod].keys():
                for omp in data[mod][key].keys():
                    for time in data[mod][key][omp].keys():
                        data[mod][key][omp][time] = compute_mean(data[mod][key][omp][time])
    
    return data                        
                
def list_files(directory):
    '''
        Function that get all the path to files in the given directory and its subdirectories
        
        @param directory: Root directory
        @return a list of all filepaths in the given directory and its subdirectories
    '''
    lista_files = []

    for root, dirs, files in os.walk(directory):
        for file in files:
            percorso_file = os.path.join(root, file)
            lista_files.append(percorso_file)

    return lista_files


result_directory = './Result'
raw_data_directory = os.path.join(result_directory,"RawData")

for i in list_files(raw_data_directory):
    print(i)
    
for filepath in list_files(raw_data_directory):
    analyze_data_directory = filepath.replace("RawData", "Data")
    data = {}    
    data = read_raw_data(filepath)
    compute_data = analyze_raw_data(data)
    write_data_to_file(analyze_data_directory,compute_data)
        
        
        

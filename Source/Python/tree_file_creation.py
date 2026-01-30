import os
import sys



if __name__ == '__main__':
    Data_directory = ".//Data"    
    for size in sys.argv[1].split(' '):
        tree_size = int(size)            
        out_file = os.path.join(Data_directory,f"{tree_size}_tree.txt")             
        if(not os.path.exists(out_file)):
            with open(out_file, 'w') as file:
                for i in range(0, tree_size):
                    file.write(str(i)+" "+str(i)+"\n")
            print(f"{tree_size} lines write to {out_file}")
        else:
            print(f"{out_file} already exists")

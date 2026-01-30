all:  make_dir create_data compile0_int compile1_int compile2_int compile3_int compile0_float compile1_float compile2_float compile3_float
test: test2


MAX_MPI_PROCESS = 4
MAX_OMP_THREAD = 16
CUDA_BLOCKS ="128 256 512 1024"    
DATA_TO_CREATE = "262144 2194303"
ITERAZIONI = 6
NVCC_FLAG = -Xcompiler -fopenmp -lm -arch=sm_75
MPI_FLAG = -fopenmp -lm
PROGRAM = "CUDA_OMP SEQUENTIAL MPI_OMP" #used to run a single type of program
DATA_TO_FIND = "12312" #Change this to a value that is present in the tree

test1:
	@python3 ./Source/Python/file_execute.py $(MAX_MPI_PROCESS) $(MAX_OMP_THREAD) $(CUDA_BLOCKS) -1 $(ITERAZIONI) $(PROGRAM)

test2:
	@python3 ./Source/Python/file_execute.py $(MAX_MPI_PROCESS) $(MAX_OMP_THREAD) $(CUDA_BLOCKS) $(DATA_TO_FIND) $(ITERAZIONI) $(PROGRAM)

analyze:
	@python3 ./Source/Python/raw_data_analyze.py
	@python3 ./Source/Python/create_table.py

make_dir:
	@python3 ./Source/Python/directory.py 0

clean:
	@python3 ./Source/Python/directory.py 1 

create_data:	
	@python3 ./Source/Python/tree_file_creation.py $(DATA_TO_CREATE)

download_dependencies:
	pip install pandas
	pip install matplotlib

compile0_int:	
	gcc -c ./Source/TData.c -O0 -o ./Build/object/TData.o	
	gcc -c ./Source/TNode.c -O0 -o ./Build/object/TNode.o 
	gcc -c ./Source/AvlTree.c -O0 -o ./Build/object/AvlTree.o 
	gcc -c ./Source/sequential.c -O0 -o ./Build/object/sequential.o 	
	mpicc -c ./Source/mpi_omp.c -O1 -o ./Build/object/mpi_omp.o $(MPI_FLAG) 
	nvcc -c ./Source/cuda_omp.cu -O0  -o ./Build/object/cuda_omp.o $(NVCC_FLAG)

	mpicc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/mpi_omp.o -o ./Build/mpi_omp_o0 $(MPI_FLAG) 
	gcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/sequential.o -o ./Build/sequential_o0	
	nvcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/cuda_omp.o -o ./Build/cuda_omp_o0 $(NVCC_FLAG)


compile1_int:    
	gcc -c ./Source/TData.c -O1 -o ./Build/object/TData.o    
	gcc -c ./Source/TNode.c -O1 -o ./Build/object/TNode.o 
	gcc -c ./Source/AvlTree.c -O1 -o ./Build/object/AvlTree.o 
	gcc -c ./Source/sequential.c -O1 -o ./Build/object/sequential.o    
	mpicc -c ./Source/mpi_omp.c -O1 -o ./Build/object/mpi_omp.o $(MPI_FLAG) 
	nvcc -c ./Source/cuda_omp.cu -O1  -o ./Build/object/cuda_omp.o $(NVCC_FLAG)	
	mpicc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/mpi_omp.o -o ./Build/mpi_omp_o1 $(MPI_FLAG) 
	gcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/sequential.o -o ./Build/sequential_o1    
	nvcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/cuda_omp.o -o ./Build/cuda_omp_o1 $(NVCC_FLAG)

compile2_int:    
	gcc -c ./Source/TData.c -O2 -o ./Build/object/TData.o    
	gcc -c ./Source/TNode.c -O2 -o ./Build/object/TNode.o 
	gcc -c ./Source/AvlTree.c -O2 -o ./Build/object/AvlTree.o 
	gcc -c ./Source/sequential.c -O2 -o ./Build/object/sequential.o    
	mpicc -c ./Source/mpi_omp.c -O2 -o ./Build/object/mpi_omp.o $(MPI_FLAG)
	nvcc -c ./Source/cuda_omp.cu -O2  -o ./Build/object/cuda_omp.o $(NVCC_FLAG)
	mpicc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/mpi_omp.o -o ./Build/mpi_omp_o2 $(MPI_FLAG) 
	gcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/sequential.o -o ./Build/sequential_o2    
	nvcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/cuda_omp.o -o ./Build/cuda_omp_o2 $(NVCC_FLAG)

compile3_int:    
	gcc -c ./Source/TData.c -O3 -o ./Build/object/TData.o    
	gcc -c ./Source/TNode.c -O3 -o ./Build/object/TNode.o 
	gcc -c ./Source/AvlTree.c -O3 -o ./Build/object/AvlTree.o 
	gcc -c ./Source/sequential.c -O3 -o ./Build/object/sequential.o    
	mpicc -c ./Source/mpi_omp.c -O3 -o ./Build/object/mpi_omp.o $(MPI_FLAG) 
	nvcc -c ./Source/cuda_omp.cu -O3  -o ./Build/object/cuda_omp.o $(NVCC_FLAG)

	mpicc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/mpi_omp.o -o ./Build/mpi_omp_o3 $(MPI_FLAG) 
	gcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/sequential.o -o ./Build/sequential_o3    
	nvcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/cuda_omp.o -o ./Build/cuda_omp_o3 $(NVCC_FLAG)

compile0_float:	
	gcc -c ./Source/TData.c -O0 -o ./Build/object/TData.o	-DFLOAT_KEY
	gcc -c ./Source/TNode.c -O0 -o ./Build/object/TNode.o 
	gcc -c ./Source/AvlTree.c -O0 -o ./Build/object/AvlTree.o 
	gcc -c ./Source/sequential.c -O0 -o ./Build/object/sequential.o 	-DFLOAT_KEY
	mpicc -c ./Source/mpi_omp.c -O1 -o ./Build/object/mpi_omp.o $(MPI_FLAG) -DFLOAT_KEY
	nvcc -c ./Source/cuda_omp.cu -O0  -o ./Build/object/cuda_omp.o $(NVCC_FLAG) -DFLOAT_KEY	
	mpicc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/mpi_omp.o -o ./Build/mpi_ompf_o0 $(MPI_FLAG) 
	gcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/sequential.o -o ./Build/sequentialf_o0	
	nvcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/cuda_omp.o -o ./Build/cuda_ompf_o0 $(NVCC_FLAG)

compile1_float:    
	gcc -c ./Source/TData.c -O1 -o ./Build/object/TData.o -DFLOAT_KEY    
	gcc -c ./Source/TNode.c -O1 -o ./Build/object/TNode.o 
	gcc -c ./Source/AvlTree.c -O1 -o ./Build/object/AvlTree.o 
	gcc -c ./Source/sequential.c -O1 -o ./Build/object/sequential.o -DFLOAT_KEY    
	mpicc -c ./Source/mpi_omp.c -O1 -o ./Build/object/mpi_omp.o $(MPI_FLAG) -DFLOAT_KEY
	nvcc -c ./Source/cuda_omp.cu -O1  -o ./Build/object/cuda_omp.o $(NVCC_FLAG) -DFLOAT_KEY

	mpicc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/mpi_omp.o -o ./Build/mpi_ompf_o1 $(MPI_FLAG) 
	gcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/sequential.o -o ./Build/sequentialf_o1    
	nvcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/cuda_omp.o -o ./Build/cuda_ompf_o1 $(NVCC_FLAG)

compile2_float:    
	gcc -c ./Source/TData.c -O2 -o ./Build/object/TData.o -DFLOAT_KEY    
	gcc -c ./Source/TNode.c -O2 -o ./Build/object/TNode.o 
	gcc -c ./Source/AvlTree.c -O2 -o ./Build/object/AvlTree.o 
	gcc -c ./Source/sequential.c -O2 -o ./Build/object/sequential.o -DFLOAT_KEY    
	mpicc -c ./Source/mpi_omp.c -O2 -o ./Build/object/mpi_omp.o $(MPI_FLAG) -DFLOAT_KEY
	nvcc -c ./Source/cuda_omp.cu -O2  -o ./Build/object/cuda_omp.o $(NVCC_FLAG) -DFLOAT_KEY	
	mpicc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/mpi_omp.o -o ./Build/mpi_ompf_o2 $(MPI_FLAG) 
	gcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/sequential.o -o ./Build/sequentialf_o2    
	nvcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/cuda_omp.o -o ./Build/cuda_ompf_o2 $(NVCC_FLAG)

compile3_float:    
	gcc -c ./Source/TData.c -O3 -o ./Build/object/TData.o -DFLOAT_KEY    
	gcc -c ./Source/TNode.c -O3 -o ./Build/object/TNode.o 
	gcc -c ./Source/AvlTree.c -O3 -o ./Build/object/AvlTree.o 
	gcc -c ./Source/sequential.c -O3 -o ./Build/object/sequential.o -DFLOAT_KEY    
	mpicc -c ./Source/mpi_omp.c -O3 -o ./Build/object/mpi_omp.o $(MPI_FLAG) -DFLOAT_KEY
	nvcc -c ./Source/cuda_omp.cu -O3  -o ./Build/object/cuda_omp.o $(NVCC_FLAG) -DFLOAT_KEY

	mpicc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/mpi_omp.o -o ./Build/mpi_ompf_o3 $(MPI_FLAG) 
	gcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/sequential.o -o ./Build/sequentialf_o3    
	nvcc ./Build/object/AvlTree.o ./Build/object/TNode.o ./Build/object/TData.o ./Build/object/cuda_omp.o -o ./Build/cuda_ompf_o3 $(NVCC_FLAG)
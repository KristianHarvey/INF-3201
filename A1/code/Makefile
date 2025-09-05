
CC=gcc
MPICC=$(shell which mpicc)
MPIRUN=$(shell which mpirun)

all: mainSequential mainMPI

mainSequential: mainSequential.c lock.o
	$(CC) $^ -o $@
	
mainMPI: mainMPI2.c lock.o
	$(MPICC) $^ -o $@
	
run: mainMPI hostfile
	$(MPIRUN) --hostfile hostfile -np 10 ./mainMPI 3 # Launch 10 MPI processes on nodes from hostfile to brut force the lock with a sequence of 3 numbers


run_local: mainMPI 
	$(MPIRUN) -np 4 ./mainMPI 3 # Launch 4 MPI processes locally to brut force the lock with a sequence of 3 numbers

clean:
	@rm mainSequential mainMPI

.PHONY: clean

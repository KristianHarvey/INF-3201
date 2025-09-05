#include <stdlib.h>
#include <stdio.h>
#include <mpi.h>
#include <time.h>
#include "lock.h"

void index_to_combination(long long idx, int* comb, int seqLength) {
    for(int i = seqLength - 1; i >= 0; i--) {
        comb[i] = idx % 100;
        idx /= 100;
    }
}

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		printf("Wrong usage: %s <lock_sequence_length>\n", argv[0]);
		exit(1);
	}
	int seqLength = atoi(argv[1]);
	lock_init(seqLength);
	int combination[seqLength];
	for (int i = 0; i < seqLength; i++)
	{
		combination[i] = 0;
	}

	int world_rank, world_size;
	MPI_Init(NULL, NULL);
	MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
	MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    long long total = 1;

    for(int i = 0; i < seqLength; i++) {
        total *= 100;
    }
    long long chunk = total / world_size;
    long long start = chunk * world_rank;
    long long end = (world_rank == world_size - 1) ? total : chunk * (world_rank + 1);
    printf("World rank %d: chunk %lu, start %lu, end %lu\n", world_rank, chunk, start, end);
    
    int found = 0;
    int success = 0;

    for(long long idx = start; idx < end && !found; idx++) {
        index_to_combination(idx, combination, seqLength);
        for(int i = 0; i < seqLength; i++) {
            lock_put(combination[i]);
        }
        success = lock_open();
        if(success) {
            found = 1;

        }
    }
    
    if(success) {
        MPI_Send(&success, 1, MPI_INT, 0, 99, MPI_COMM_WORLD);
        MPI_Send(combination, seqLength, MPI_INT, 0, 100, MPI_COMM_WORLD);
    }
    else {
        int fail = 0;
        MPI_Send(&fail, 1, MPI_INT, 0, 99, MPI_COMM_WORLD);
    }


	if (world_rank == 0)
	{
		int success;
		int winning_combination[seqLength];
		int solution_found = success;
		MPI_Status status;

		for(int i = 0; i < world_size; i++) {
            int proc_success;
			MPI_Recv(&proc_success, 1, MPI_INT, MPI_ANY_SOURCE, 99, MPI_COMM_WORLD, &status);
			if(proc_success) {
				MPI_Recv(winning_combination, seqLength, MPI_INT, status.MPI_SOURCE, 100, MPI_COMM_WORLD, &status);
				if(!solution_found) {
					printf("Solution found by process %d: ", status.MPI_SOURCE);
					for (int i = 0; i < seqLength; i++)
					{
						printf("%d ", winning_combination[i]);
					}
					printf("\n");
					fflush(stdout);
                    solution_found = 1;
				}
			}
			else {
				printf("Rank %d could not find the right combination\n", status.MPI_SOURCE);
			}
		}
	}
	// if (!world_rank)
	// {
	// 	printf("PID%d, %d\n", world_rank, lock_open());
	// }
	// else if (world_rank == 1)
	// {
	// 	printf("PID%d, %d\n", world_rank, lock_open());
	// }
	// else if (world_rank == 2)
	// {
	// 	printf("PID%d, %d\n", world_rank, lock_open());
	// }
	// else if (world_rank == 3)
	// {
	// 	printf("PID%d, %d\n", world_rank, lock_open());
	// }

	MPI_Finalize();
	return 0;
}
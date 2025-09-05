#include <stdlib.h>
#include <stdio.h>
#include <mpi.h>
#include "lock.h"

typedef struct Node
{
	int rank;
	int *combination;

} Node;

int try_combinations(int world_rank, int world_size, int *combination, int seqLength, int position, volatile int *found) 
{
	if(*found) return 0;


	int start, end;
	if(position == 0) {
		start = (100 * world_rank) / world_size;
		end = (100 * (world_rank + 1)) / world_size;
		printf("World rank %d is assigned position range %d -> %d\n", world_rank, start, end);
	} else {
		start = 0;
		end = 100;
	}

	if(position == seqLength) {
		// printf("World rank %d trying combination:");
		// for(int i = 0; i < seqLength; i++) {
		// 	printf("%d ", combination[i]);
		// }
		// printf("\n");
		// fflush(stdout);
		for(int i = 0; i < seqLength; i++) {
			lock_put(combination[i]);
		}
		int success = lock_open();
		if(success == 1) {
			MPI_Send(&success, 1, MPI_INT, 0, 99, MPI_COMM_WORLD);
			MPI_Send(combination, seqLength, MPI_INT, 0, 100, MPI_COMM_WORLD);
			return 1;
		} 
		return 0;
	}

	for(int num = start; num < end; num++) {
		if(*found) return 0;
		combination[position] = num;
		if(try_combinations(world_rank, world_size, combination, seqLength, position + 1, found)) {
			return 1;
		}
	}
	return 0;
}

int main(int argc, char **argv)
{
	volatile int found = 0;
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

	MPI_Bcast((void*)&found, 1, MPI_INT, 0, MPI_COMM_WORLD);
	int found_local = try_combinations(world_rank, world_size, combination, seqLength, 0, &found);
	if(!found_local) {
		int fail = 0;
		MPI_Send(&fail, 1, MPI_INT, 0, 99, MPI_COMM_WORLD);
	}
	if (world_rank == 0)
	{
		int success;
		int winning_combination[seqLength];
		int solution_found = 0;
		MPI_Status status;

		for(int i = 0; i < world_size; i++) {
			MPI_Recv(&success, 1, MPI_INT, MPI_ANY_SOURCE, 99, MPI_COMM_WORLD, &status);
			if(success == 1) {
				MPI_Recv(winning_combination, seqLength, MPI_INT, status.MPI_SOURCE, 100, MPI_COMM_WORLD, &status);
				if(!solution_found) {
					solution_found = 1;
					found = 1;
					MPI_Bcast((void*)&found, 1, MPI_INT, 0, MPI_COMM_WORLD);
					printf("Solution found by process %d: ", status.MPI_SOURCE);
					for (int i = 0; i < seqLength; i++)
					{
						printf("%d ", winning_combination[i]);
					}
					printf("\n");
					fflush(stdout);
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

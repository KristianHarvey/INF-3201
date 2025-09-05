#include <stdio.h>
#include <stdlib.h>
#include "lock.h"

void print_combination(int *combination, int seqLength)
{
	for (int i = 0; i < seqLength; i++)
	{
		printf("%d", combination[i]);
	}
	printf("\n");
}

int try_combinations(int *combination, int seqLength, int position)
{
	if (position == seqLength)
	{
		for (int pos = 0; pos < seqLength; pos++)
		{
			lock_put(combination[pos]);
		}

		if (lock_open())
		{
			printf("Wow it works!\n");
			print_combination(combination, seqLength);
			return 1;
		}
		return 0;
	}

	for (int num = 0; num < 100; num++)
	{
		combination[position] = num;

		if (try_combinations(combination, seqLength, position + 1))
		{
			return 1;
		}
	}
	return 0;
}

int main(int argc, char *argv[])
{

	// Check arguments
	if (argc != 2)
	{
		printf("Wrong usage: %s <lock_sequence_length>\n", argv[0]);
		return 1;
	}
	int seqLength = atoi(argv[1]);

	// Try to open the lock with a sequence of length 1
	lock_init(seqLength);

	int combination[seqLength];
	if (!try_combinations(combination, seqLength, 0))
	{
		printf("No solution found!\n");
	}

	// lock_put(4);
	// if (!lock_open())
	// 	printf("Unfortunately, it did not work..\n");
	// else
	// 	printf("Wow it works!\n");

	return 0;
}

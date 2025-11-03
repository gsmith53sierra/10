#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fileutil.h"

// DIRECTIONS
// Choose whether you are doing the 2D array or
// the array of arrays.
// For the 2D array,
//    implement loadFile2D, substringSearch2D, and free2D.
// For the array of arrays, 
//    implement loadFileAA, substringSearchAA, and freeAA.

#define INITIAL_CAPACITY 10

// Load the text file from the given filename.
// Return a pointer to the array of strings.
// Sets the value of size to be the number of valid
// entries in the array (not the total array length).
char ** loadFileAA(char *filename, int *size)
{
	FILE *in = fopen(filename, "r");
	if (!in)
	{
	    perror("Can't open file");
	    exit(1);
	}
	
	// allocate space for a few strings to start
	char **arr = malloc(INITIAL_CAPACITY * sizeof(char *));
	if (!arr)
	{
		perror("malloc failed");
		exit(1);
	}

	char buffer[COLS];
	int capacity = INITIAL_CAPACITY;
	*size = 0;

	// read each line and store it in the array
	while (fgets(buffer, COLS, in))
	{
		// remove newline at the end if present
		char *nl = strchr(buffer, '\n');
		if (nl) *nl = '\0';

		// if we run out of space, double the size of the array
		if (*size >= capacity)
		{
			capacity *= 2;
			arr = realloc(arr, capacity * sizeof(char *));
			if (!arr)
			{
				perror("realloc failed");
				exit(1);
			}
		}

		// allocate memory for the string and copy it
		arr[*size] = malloc(strlen(buffer) + 1);
		if (!arr[*size])
		{
			perror("malloc failed");
			exit(1);
		}
		strcpy(arr[*size], buffer);
		(*size)++;
	}

	fclose(in);
	return arr;
}

// Search the array for the target string.
// Return the found string or NULL if not found.
char * substringSearchAA(char *target, char **lines, int size)
{
	for (int i = 0; i < size; i++)
	{
		// strstr checks if target is part of the line
		if (strstr(lines[i], target))
			return lines[i];
	}
	return NULL;
}

// Free the memory used by the array
void freeAA(char ** arr, int size)
{
	for (int i = 0; i < size; i++)
	{
		free(arr[i]);
	}
	free(arr);
}

// 2D array version (not used for this assignment, but implemented anyway)
char (*loadFile2D(char *filename, int *size))[COLS]
{
	FILE *in = fopen(filename, "r");
	if (!in)
	{
	    perror("Can't open file");
	    exit(1);
	}
	
	int capacity = INITIAL_CAPACITY;
	char (*arr)[COLS] = malloc(capacity * sizeof(*arr));
	if (!arr)
	{
		perror("malloc failed");
		exit(1);
	}

	char buffer[COLS];
	*size = 0;

	while (fgets(buffer, COLS, in))
	{
		char *nl = strchr(buffer, '\n');
		if (nl) *nl = '\0';

		if (*size >= capacity)
		{
			capacity *= 2;
			arr = realloc(arr, capacity * sizeof(*arr));
			if (!arr)
			{
				perror("realloc failed");
				exit(1);
			}
		}

		strcpy(arr[*size], buffer);
		(*size)++;
	}

	fclose(in);
	return arr;
}

char * substringSearch2D(char *target, char (*lines)[COLS], int size)
{
	for (int i = 0; i < size; i++)
	{
		if (strstr(lines[i], target))
			return lines[i];
	}
	return NULL;
}

void free2D(char (*arr)[COLS])
{
	free(arr);
}

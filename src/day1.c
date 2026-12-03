#include <stdio.h>
#include <stdlib.h>

#include "file_parser.h"
#include "unique_linked_list.h"

int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		return -1;
	}	

	FILE *fp = open_days_input(argv[1]);
	if (fp == NULL)
	{
		return -2;
	}

 //	char *contents = NULL;
//	char *tmp = read_entire_input(fp, &contents);

//	printf("%s", contents);	

	
//	char *line = NULL;
//	char *tmp = read_input_line(fp, &line);
//	printf("%s", line);
//	tmp = read_input_line(fp, &line);
//	printf("%s", line);
//	tmp = read_input_line(fp, &line);
//	printf("%s", line);

	char *line[] = {{}};
	
	read_and_split_input_line(fp, ',', &line);

	int token_count = sizeof(line)/sizeof(line[0]);
	for (int i = 0; i < token_count; ++i)
	{
		printf("%s\n", line[i]);
		free(line[i]);
	}

//	free(contents);
	close_input_file(fp);
	return 0;
}

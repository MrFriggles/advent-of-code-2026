#include <stdio.h>


static FILE *fp = NULL;


FILE* open_days_input(char *input_file)
{
	if (input_file == NULL)
	{
		return (FILE *)NULL;
	}
	
	fp = fopen(input_file, "r");
	
	return fp;
}

char *read_entire_input(FILE *input, char **contents)
{
	if (input == NULL || contents == NULL)
	{
		return (char *)NULL;
	}

	fseek(fp, 0L, SEEK_END);
	size_t file_size = ftell(fp);
	rewind(fp);

	if (*contents == NULL)
	{
		*contents = (char *)malloc(file_size);
	}
	size_t bytes_read = fread(*contents, file_size, sizeof(char), fp);
	if (bytes_read < file_size)
	{
		//TODO: Attempt to finish the job if EAGAIN, otherwise return an error.
	}

	return *contents;
}

char *read_input_line(FILE *input, char** line)
{
	if (input == NULL)
	{
		return (char *)NULL;
	}

	char c;
	if (feof(fp))
	{
		rewind(fp);
	}

	size_t curpos = ftell(fp);
	//Read one byte at a time until a newline has been reached
	size_t bytes_read = fread(&c, 1, sizeof(char), fp);
	// TODO: Error check bytes_read 
	// TODO: Only deals with files with UNIX new lines (Windows uses "\r\n").
	if (c == '\n')
	{
		size_t eol_pos = ftell(fp);
		if (*line == NULL)
		{
			size_t line_length = eol_pos - curpos;
			*line = (char *)malloc(line_length);
			bytes_read = fread(*line, line_length, sizeof(char), fp);
			//TODO: Error check bytes_read
		}
	}
}

char** read_and_split_input_line(FILE *input, char *delimiter, char **line[])
{
	if (input == NULL)
	{
		return (char **)NULL;
	}	
	
	
	
}

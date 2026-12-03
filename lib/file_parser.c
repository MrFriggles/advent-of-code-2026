#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Keep a local pointer to the input file
static FILE *fp = NULL;


FILE* open_days_input(char *input_file)
{
	if (input_file == NULL)
	{
		return (FILE *)NULL;
	}
	
	// Only ever need to read the file.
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

	rewind(fp);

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
	size_t bytes_read;
	while (c != '\n')
	{
		//Read one byte at a time until a newline has been reached
		bytes_read = fread(&c, 1, sizeof(char), fp);
		// TODO: Error check bytes_read 
		// TODO: Only deals with files with UNIX new lines (Windows uses "\r\n").
	}

	size_t eol_pos = ftell(fp);
	size_t line_length = eol_pos - curpos;
	if (*line == NULL)
	{
		// Use realloc() instead of malloc() incase caller is reusing previously malloc()'d variables.
		*line = (char *)realloc(*line, line_length);
		//TODO: Error check bytes_read
	}

	fseek(fp, curpos, SEEK_SET);

	bytes_read = fread(*line, line_length, sizeof(char), fp);

	return *line;
}

char** read_and_split_input_line(FILE *input, char delimiter, char **line[])
{
	if (input == NULL)
	{
		return (char **)NULL;
	}	

	// Count amount of delimeters, make a 2d array based on those
	char *cur_line = NULL;
	char *tmp = read_input_line(fp, &cur_line);
	unsigned int token_count = 1;
	for (char c = *tmp; c != '\n'; c = *tmp++)
	{
		if (c == delimiter)
		{
			token_count++;
		}
	}

	char *tokens[(const unsigned int)token_count];
	
	// Rewind tmp
	tmp = cur_line;	

	// Now fill the array full of the tokens excluding the delimiter
	unsigned int i = 0;
	for (char c = *tmp; c != '\n'; c = *tmp++)
	{
		if (c == delimiter)
		{
			size_t token_len = tmp - cur_line + 1;
			tokens[i] = (char *)malloc(token_len);
			strncpy(tokens[i], tmp, token_len);
			tokens[i][token_len] = '\0';
		}
	}

	*line = tokens;

	// XXX: Placeholder	return statement.
	return NULL;
}


void close_input_file(FILE *fp)
{
	if (fp != NULL)
	{
		fclose(fp);
	}
}

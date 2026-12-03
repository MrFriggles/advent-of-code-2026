#ifndef _FILE_PARSER_H
#define _FILE_PARSER_H

FILE *open_days_input(char *);
char *read_entire_input(FILE *, char **);
char *read_input_line(FILE *, char **);
char *read_and_split_input_line(FILE *, char, char *(*)[]);
void close_input_file(FILE *);


#endif

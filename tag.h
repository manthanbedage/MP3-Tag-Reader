#ifndef TAG_H
#define TAG_H

#include"enums.h"
#include<stdio.h>
typedef struct structure
{
    char*file_name;
    FILE *file_pointer;
    char*version;
    char *ptr[6];
    //edit
    char *tag_found;
    char new_change[100];
    FILE* new_file_pointer;
} INFOFILE;

Status cheak_operation(int argc, char *argv[]);

Status read_and_validate(char *argv[], INFOFILE *infofile);//read and validate

Status read_the_data(INFOFILE *infofile);//reading the data

Status open_files(INFOFILE *infofile);//for open the files

Status fetach_the_version(INFOFILE *infofile);//fetching the version

Status fetch_the_info(INFOFILE *infofile); // for fetching the information

Status read_size_from_file(INFOFILE *infofile);//
// Status fetch_the_title(INFOFILE* infofile)//fetch the title

Status read_and_validate_edit(char *argv[], INFOFILE *infofile);
// Read and validate for te edit

Status Edit_the_newchange(INFOFILE *infofile);
//Storing the new Data in new file

Status open_files_edit(INFOFILE *infofile); // opens files for edit

Status change_the_Data(INFOFILE *infofile); // changing the new data

Status get_the_size(int size);//getting the size

int change_size_big(int size);

int print_tag(char tag[]);
#endif
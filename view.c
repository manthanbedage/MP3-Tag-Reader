
#include "tag.h"
#include "enums.h"
#include <string.h>
#include<stdlib.h>
char file_name[20];
Status cheak_operation(int argc, char *argv[])
{
    if (strcmp(argv[1], "-v") == 0)
    {
        return view;
    }
    if (strcmp(argv[1], "-e") == 0)
    {
        return edit;
    }
    if(strcmp(argv[1],"-help")==0)
    {
        printf("------------------------Help------------------------\n");
        printf("1. -v ->To view mp3 file coontents\n");
        printf("2. -e ->to edit mp3 file contents\n ");
        printf("\t2.1.-t -> to edit song title\n\t2.2.-a ->to edit artist name\n");
        printf("\t2.3.-A -> to edit song title\n\t2.4.-y ->to edit artist name\n");
        printf("\t2.5.-m -> to edit song title\n\t2.6.-c ->to edit artist name\n");
        printf("------------------------------------------------------");
        return help;
    }

    else
    {
        return Not_match;
    }

}
Status read_and_validate(char *argv[], INFOFILE *infofile)
{
    if(argv[2]==NULL)
    {
        printf("ERROR,Please Provide MP3 File");
        return e_failure;
    }
    if (!strcmp(strstr(argv[2], "."), ".mp3"))
    {
        infofile->file_name = argv[2];
        return e_success;
    }
    else
    {
        printf("ERROR,File is not a mp3 file");
       return e_failure;
    }
   
}
Status read_the_data(INFOFILE *infofile)
{
    if (open_files(infofile) == e_failure) // calling the open file function
    {
        return e_failure;
    }
    fetach_the_version(infofile); // fetch the version
    fseek(infofile->file_pointer, 10, SEEK_SET);
    fetch_the_info(infofile); // fetch the information

    return e_success;
}
Status open_files(INFOFILE *infofile) // for open files
{
   // printf("%s\n", infofile->file_name);
    infofile->file_pointer = fopen(infofile->file_name, "r");
    if (infofile->file_pointer == NULL)
    {
        printf("FILE IS NOT OPEN");
        return e_failure;
    }
}
Status fetach_the_version(INFOFILE *infofile) // for to fetch the version
{
    ftell(infofile->file_pointer);
    char buffer[4];
    fread(buffer, 1, 3, infofile->file_pointer);
    if (strcmp(buffer, "ID3"))
    {
        printf("ERROR,The file is Not a mp3 file");
        return 0;
    }
    
    infofile->version = buffer;
   //  printf("%s", infofile->version);
    fseek(infofile->file_pointer, 10, SEEK_SET);

    printf("--------------------SELECTED VIEW DETAILS-----------------------\n");
   
    printf("----------------------------------------------------------------\n");
    printf("              MP3 TAG READER AND EDITOR FOR IDV3          \n");
   
    printf("----------------------------------------------------------------\n");
    

    //  fread(buffer,4,1,infofile->file_pointer);
    //  printf("%s\n", buffer);
}
Status fetch_the_info(INFOFILE *infofile)
{
    // char *Tag[6] = {"TITLE", "ARTIST", "ALBUMB", "YEAR", "MUSIC", "COMMENT"};
    //  char *arr[6] = {"TIT2", "TPE1", "TALB", "TYER", "TCON", "COMM"};
    
    for (int i = 0; i < 6; i++)
    {
        char buffer_tag[5];
        fread(buffer_tag, 1, 4, infofile->file_pointer);
        buffer_tag[4] = '\0';
        print_tag(buffer_tag);
        int num = read_size_from_file(infofile);
        fseek(infofile->file_pointer, 3, SEEK_CUR);
        int m = ftell(infofile->file_pointer);
        char buffer_data[num];
        int i = 0;

        while (i < num - 1)
        {
            fread(&buffer_data[i], 1, 1, infofile->file_pointer);
            if (buffer_data[i] == '\0')
                buffer_data[i] = ' ';

            i++;
        }
        buffer_data[num - 1] = '\0';
       printf("%s\n", buffer_data);
    }
    printf("-------------------------------------------------------------------\n");
    

}
Status read_size_from_file(INFOFILE *infofile)
{
    int num;
    fread(&num, 1, 4, infofile->file_pointer);
    char *ptr = (char *)&num;
    for (int i = 0; i < 2; i++)
    {
        char temp = ptr[i];
        ptr[i] = ptr[3 - i];
        ptr[3 - i] = temp;
    }
    return num ;
}
int print_tag(char tag[])
{ 
if(strcmp(tag,"TIT2")==0)
{
    printf("Title\t:");
}
else if(strcmp(tag,"TPE1")==0)
{
    printf("ARTIST\t:");
}
else if(strcmp(tag,"TALB")==0)
{
    printf("ALBUMB\t:");
}
else if(strcmp(tag,"TYER")==0)
{
    printf("YEAR\t:");
}
else if(strcmp(tag,"TCON")==0)
{
    printf("MUSIC\t:");
}
else if(strcmp(tag,"COMM")==0)
{
    printf("COMMENT\t:");
}

}

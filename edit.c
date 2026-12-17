#include <stdio.h>
#include "tag.h"
#include "enums.h"
#include <string.h>
#include <unistd.h>
Status read_and_validate_edit(char *argv[], INFOFILE *infofile)
{
    char *arr[6] = {"-t", "-a", "-A", "-y", "-m", "-c"}; // cheaking all the conditions
    int flag = 0, i;
    for (i = 0; i < 6; i++)
    {
        if (strcmp(argv[2], arr[i]) == 0)
        {
            flag = 1;
            break;
        }
    }
    if (flag != 1)
    {
        printf("You are Not giving a correct option for change\n");
        return e_failure;
    }
    char *tag[6] = {"TIT2", "TPE1", "TALB", "TYER", "TCON", "TCOM"}; // Storing the Tag also;
    infofile->tag_found = tag[i];                                    // stroing the TAG in structure

    strcpy(infofile->new_change, argv[3]);
    if (argv[4] != NULL)
    {
        char *ptr = strstr(argv[4], ".mp3");
        if (ptr == NULL)
        {
            printf("Its Not a Mp3 file\n");
            return e_failure;
        }
        if (strcmp(strstr(argv[4], ".mp3"), ".mp3") == 0)
        {
            infofile->file_name = argv[4];
            return e_success;
        }
        else
        {
            printf("Its Not a MP3 File\n");
            return e_failure;
        }
    }
    else
    {
        printf("Please provide a MP3 File\n");
        return e_failure;
    }
}
Status Edit_the_newchange(INFOFILE *infofile)
{

    if (open_files_edit(infofile) == e_failure)
        return e_failure;

    char buffer[10];
    fread(buffer, 10, 1, infofile->file_pointer);
    fwrite(buffer, 10, 1, infofile->new_file_pointer);

    for (int i = 0; i < 6; i++)
    {

        char buffer[5];
        fread(buffer, 1, 4, infofile->file_pointer);
        buffer[4] = '\0';
        int size;
        fread(&size, 1, 4, infofile->file_pointer);
        int ret = get_the_size(size); // size of the data old file
        // printf("%s", infofile->new_change);
        if (strcmp(buffer, infofile->tag_found) == 0)
        {
            int new_size = strlen(infofile->new_change) + 1; // size of new data which we are storing
                                                             // printf("%ld\n", ftell(infofile->new_file_pointer));
            int size_1 = change_size_big(new_size);
            fwrite(buffer, 1, 4, infofile->new_file_pointer);
            fwrite(&size_1, 1, 4, infofile->new_file_pointer);

            char flag_buffer[3];
            fread(flag_buffer, 1, 3, infofile->file_pointer);
            fwrite(flag_buffer, 1, 3, infofile->new_file_pointer);
            fwrite(infofile->new_change, 1, new_size-1, infofile->new_file_pointer);
            fseek(infofile->file_pointer, ret, SEEK_CUR);
            char buff_remain;

            while(fread(&buff_remain,1,1,infofile->file_pointer)>0)
            {
                fwrite(&buff_remain, 1, 1, infofile->new_file_pointer);
            }
            return e_success;
        }

        fwrite(buffer, 1, 4, infofile->new_file_pointer);
        fwrite(&size, 1, 4, infofile->new_file_pointer);

        char flag_buffer[3];
        fread(flag_buffer, 1, 3, infofile->file_pointer);
        fwrite(flag_buffer, 1, 3, infofile->new_file_pointer);

        char buff_data[ret];
        fread(buff_data, 1, ret, infofile->file_pointer);
        fwrite(buff_data, 1, ret, infofile->new_file_pointer);
    }
}
Status open_files_edit(INFOFILE *infofile) // for open files
{
    // printf("%s", infofile->file_name);
    infofile->file_pointer = fopen(infofile->file_name, "r");
    if (infofile->file_pointer == NULL)
    {
        printf("FILE IS NOT OPEN1");
        return e_failure;
    }
    infofile->new_file_pointer = fopen("New.mp3", "w");
    if (infofile->file_pointer == NULL)
    {
        printf("FILE IS NOT OPEN2");
        return e_failure;
    }
}
// Status change_the_Data(INFOFILE* infofile)
// {
//     int num;
//     fread(&num, 1, 4, infofile->file_pointer);
//     printf("%d", num);
// }
Status get_the_size(int size)
{
    char *ptr = (char *)&size;
    for (int i = 0; i < 2; i++)
    {
        int temp = ptr[i];
        ptr[i] = ptr[3 - i];
        ptr[3 - i] = temp;
    }
    return size-1;
}
int change_size_big(int size)
{
    char *ptr = (char *)&size;
    for (int i = 0; i < 2; i++)
    {
        char temp = ptr[i];
        ptr[i] = ptr[3 - i];
        ptr[3 - i] = temp;
    }
    return size;
}

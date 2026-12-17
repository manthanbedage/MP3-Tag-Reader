
/*Name : Manthan BEdage
Project Name: MP3 Tag Reader
Description : Reads and Display ID3 tag information from an MP3 file.
Date : 10/09/2026
*/
#include"enums.h"

#include"tag.h"

int main(int argc,char*argv[])
{
    INFOFILE infofile;
    Status i = cheak_operation(argc, argv);
    // printf("%d", i);
    if (i == view)
    {
        if(read_and_validate(argv, &infofile)==e_success)
        {
          if(read_the_data(&infofile)==e_failure)
              {
                  printf("Not data Read Succesfully\n");
                  return 0;
              }
              printf("----------------------DETAILS DISPLAYED SUCCESFULLY----------------\n");
              fclose(infofile.file_pointer);
        }
        else{
            return 0;
        }
    }
    if(i==edit)
    {
         if(read_and_validate_edit(argv,&infofile)==e_success)
         {
            if(Edit_the_newchange(&infofile)==e_failure){
                 printf("Not Done SUccesfully");  fclose(infofile.new_file_pointer);
             return 0;}
             else{
                 rename("New.mp3", "sample.mp3");
                 remove("New.mp3");
                 printf("INFO:Edited Succesfully");
             }
         }
         else printf("Not Mtach");
    }
    if(i==help)
        return 0;
    if (i == Not_match)
    {
        printf("Not matching Parameters");
        return 0;
    }
}
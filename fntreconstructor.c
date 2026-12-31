#include "fntreconstructor.h"
#include "format.h"
#include "exitcode.h"

void show_intro();
void command_line_help();
void show_error(const char *message);
void check_name(const char *name,const char *message,const int code);
FILE *open_input_file(const char *name);
FILE *create_output_file(const char *name);
void close_output_file(FILE *output);
void read_data(void *data,const size_t length,FILE *input);
void write_data(const void *data,const size_t length,FILE *output);
void go_offset(FILE *target,const unsigned long int offset);
char *get_memory(const size_t length);
void check_signature(const char *signature);
unsigned long int get_file_size(FILE *target);
void data_dump(FILE *input,FILE *output,const size_t length);
void fast_data_dump(FILE *input,FILE *output,const size_t length);
void write_output_file(FILE *input,const char *name,const size_t length);
size_t get_name_without_extension_length(const char *source);
char *get_name_without_extension(const char *name);
char *get_name(const char *name,const char *extension);
FNT read_fnt_head(FILE *input);
void write_head(const FNT *head,FILE *output);
FNT prepare_head();
void decompile_font(const char *fnt_file_name);
void compile_font(const char *pcx_name,const char *text_file,const char *fnt_file);

int main(int argc, char *argv[])
{
 show_intro();
 switch (argc)
 {
  case 1:
  command_line_help();
  exit(COMMAND_LINE_ARGUMENTS_ERROR);
  case 2:
  puts("Extracting font data...");
  decompile_font(argv[1]);
  puts("The work has been finished");
  break;
  case 3:
  show_error("You don't give the font file name");
  exit(COMMAND_LINE_ARGUMENTS_ERROR);
  break;
  case 4:
  puts("Creating a font file. Please wait...");
  compile_font(argv[1],argv[2],argv[3]);
  puts("The work has been finished");
  break;
  default:
  show_error("You gave too many command-line arguments");
  exit(COMMAND_LINE_ARGUMENTS_ERROR);
  break;
 }
 return 0;
}

void show_intro()
{
 putchar('\n');
 puts("FNT RECONSTRUCTOR 1.1");
 puts("Mugen font tool by Popov Evgeniy Alekseyevich, 2011-2026 years");
 puts("This program is distributed under the GNU GENERAL PUBLIC LICENSE (version 2 or later) terms");
 putchar('\n');
}

void command_line_help()
{
 puts("You give the wrong command-line arguments!");
 puts("The command-line argument for decompiling a font: a font file");
 puts("The command-line arguments for compiling a font: a graphic file, a text file, and the font file");
}

void show_error(const char *message)
{
 fputc('\n',stderr);
 fputs(message,stderr);
 fputc('\n',stderr);
}

void check_name(const char *name,const char *message,const int code)
{
 size_t length=0;
 if (name!=NULL)
 {
  length=strlen(name);
 }
 if (length==0)
 {
  show_error(message);
  exit(code);
 }

}

FILE *open_input_file(const char *name)
{
 FILE *target=NULL;
 check_name(name,"The input file name is empty",EMPTY_SOURCE_NAME_ERROR);
 target=fopen(name,"rb");
 if (target==NULL)
 {
  show_error("Can't open the input file");
  exit(OPEN_FILE_ERROR);
 }
 return target;
}

FILE *create_output_file(const char *name)
{
 FILE *target=NULL;
 check_name(name,"The output file name is empty",EMPTY_TARGET_NAME_ERROR);
 target=fopen(name,"wb");
 if (target==NULL)
 {
  show_error("Can't create the output file");
  exit(CREATE_FILE_ERROR);
 }
 return target;
}

void close_output_file(FILE *output)
{
 if (fclose(output)!=0)
 {
  show_error("Can't close the output file correctly");
  exit(CLOSE_FILE_ERROR);
 }

}

void read_data(void *data,const size_t length,FILE *input)
{
 if (fread(data,sizeof(char),length,input)<length)
 {
  show_error("Can't read data!");
  exit(READ_DATA_ERROR);
 }

}

void write_data(const void *data,const size_t length,FILE *output)
{
 if (fwrite(data,sizeof(char),length,output)<length)
 {
  show_error("Can't write data!");
  exit(WRITE_DATA_ERROR);
 }

}

void go_offset(FILE *target,const unsigned long int offset)
{
 if (file_seek(target,offset,SEEK_SET)!=0)
 {
  show_error("Can't jump to the target offset");
  exit(SET_FILE_POSITION_ERROR);
 }

}

char *get_memory(const size_t length)
{
 char *memory=NULL;
 memory=(char*)calloc(length,sizeof(char));
 if (memory==NULL)
 {
  show_error("Can't allocate memory");
  exit(MEMORY_ALLOCATION_ERROR);
 }
 return memory;
}

void check_signature(const char *signature)
{
 if (strncmp(signature,"ElecbyteFnt",12)!=0)
 {
  show_error("The invalid format");
  exit(INVALID_FORMAT_ERROR);
 }

}

unsigned long int get_file_size(FILE *target)
{
 long long int length=-1;
 if (file_seek(target,0,SEEK_END)!=0)
 {
  show_error("Can't get the file size!");
  exit(GET_FILE_SIZE_ERROR);
 }
 length=file_tell(target);
 if (length==-1)
 {
  show_error("Can't get the file size!");
  exit(GET_FILE_SIZE_ERROR);
 }
 if (file_seek(target,0,SEEK_SET)!=0)
 {
  show_error("Can't rewind the file!");
  exit(REWIND_FILE_ERROR);
 }
 if (length>INT_MAX)
 {
  show_error("The file is too big");
  exit(BIG_FILE_ERROR);
 }
 return length;
}

void data_dump(FILE *input,FILE *output,const size_t length)
{
 char *buffer=NULL;
 size_t current=0;
 size_t elapsed=0;
 size_t block=4096;
 buffer=get_memory(block);
 for (current=0;current<length;current+=block)
 {
  elapsed=length-current;
  if (elapsed<block)
  {
   block=elapsed;
  }
  read_data(buffer,block,input);
  write_data(buffer,block,output);
 }
 free(buffer);
}

void fast_data_dump(FILE *input,FILE *output,const size_t length)
{
 char *buffer=NULL;
 buffer=(char*)malloc(length);
 if (buffer==NULL)
 {
  data_dump(input,output,length);
 }
 else
 {
  read_data(buffer,length,input);
  write_data(buffer,length,output);
  free(buffer);
 }

}

void write_output_file(FILE *input,const char *name,const size_t length)
{
 FILE *output=NULL;
 output=create_output_file(name);
 fast_data_dump(input,output,length);
 close_output_file(output);
}

size_t get_name_without_extension_length(const char *source)
{
 size_t index=0;
 size_t position=0;
 size_t length=0;
 if (source!=NULL)
 {
  length=strlen(source);
 }
 for (index=length;index>0;--index)
 {
  position=index-1;
  if ((source[position]==DIRECTORY_SEPARATOR)||(source[position]==UNIX_DIRECTORY_SEPARATOR))
  {
   break;
  }
  if (source[position]=='.')
  {
   if (position>0)
   {
    if ((source[position-1]!=DIRECTORY_SEPARATOR) && (source[position-1]!='.'))
    {
     if (source[position-1]!=UNIX_DIRECTORY_SEPARATOR)
     {
      length=position;
      break;
     }

    }

   }

  }

 }
 return length;
}

char *get_name_without_extension(const char *name)
{
 char *result=NULL;
 size_t length=0;
 length=get_name_without_extension_length(name);
 if (length>0)
 {
  result=get_memory(length+1);
  strncpy(result,name,length);
 }
 return result;
}

char *get_name(const char *name,const char *extension)
{
  char *result=NULL;
  char *name_without_extension=NULL;
  size_t name_length=0;
  size_t extension_length=0;
  name_without_extension=get_name_without_extension(name);
  if (name_without_extension!=NULL)
  {
   name_length=strlen(name_without_extension);
  }
  if (extension!=NULL)
  {
   extension_length=strlen(extension);
  }
  if ((name_length>0) && (extension_length>0))
  {
   result=get_memory(name_length+extension_length+1);
   strncpy(result,name_without_extension,name_length);
   strncat(result,extension,extension_length);
  }
  free(name_without_extension);
  return result;
}

FNT read_fnt_head(FILE *input)
{
 FNT fnt;
 read_data(&fnt,sizeof(FNT),input);
 check_signature(fnt.signature);
 return fnt;
}

void write_head(const FNT *head,FILE *output)
{
 write_data(head,sizeof(FNT),output);
}

FNT prepare_head()
{
 FNT head;
 memset(&head,0,sizeof(FNT));
 strncpy(head.signature,"ElecbyteFnt",12);
 head.signature[11]=0;
 head.version[0]=0;
 head.version[1]=1;
 head.version[2]=0;
 head.version[3]=0;
 head.pcx_offset=sizeof(FNT);
 head.pcx_size=0;
 head.text_offset=0;
 head.text_size=0;
 strncpy(head.comment,"This font was made by FNT RECONSTRUCTOR",39);
 head.comment[39]=0;
 return head;
}

void decompile_font(const char *fnt_file_name)
{
 FILE *fnt_file=NULL;
 char *output_file_name=NULL;
 FNT fnt;
 fnt_file=open_input_file(fnt_file_name);
 fnt=read_fnt_head(fnt_file);
 go_offset(fnt_file,fnt.pcx_offset);
 output_file_name=get_name(fnt_file_name,".pcx");
 write_output_file(fnt_file,output_file_name,(size_t)fnt.pcx_size);
 free(output_file_name);
 go_offset(fnt_file,fnt.text_offset);
 output_file_name=get_name(fnt_file_name,".txt");
 write_output_file(fnt_file,output_file_name,(size_t)fnt.text_size);
 fclose(fnt_file);
 free(output_file_name);
}

void compile_font(const char *pcx_name,const char *text_file,const char *fnt_file)
{
 FILE *pcx=NULL;
 FILE *text=NULL;
 FILE *font=NULL;
 FNT head;
 head=prepare_head();
 pcx=open_input_file(pcx_name);
 text=open_input_file(text_file);
 font=create_output_file(fnt_file);
 head.pcx_size=get_file_size(pcx);
 head.text_size=get_file_size(text);
 head.text_offset=head.pcx_offset+head.pcx_size;
 write_head(&head,font);
 fast_data_dump(pcx,font,(size_t)head.pcx_size);
 fast_data_dump(text,font,(size_t)head.text_size);
 fclose(pcx);
 fclose(text);
 close_output_file(font);
}
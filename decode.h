
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 5
#define MAX_MAGIC_SIZE 5
#define MAX_FILE_NAME_LENGTH 50

typedef struct
{
    char src_image_fname[MAX_FILE_NAME_LENGTH];
    FILE *fptr_src_image;
    char image_data[MAX_IMAGE_BUF_SIZE];

    int Magic_String_length;
    char Magic_String[MAX_MAGIC_SIZE];

    char output_fname[MAX_FILE_NAME_LENGTH];
    FILE *fptr_output;
    char extn_secret_file[MAX_FILE_SUFFIX];
    int extn_secret_file_length;
    char output_data[MAX_IMAGE_BUF_SIZE];
    int size_secret_file;

} DecodeInfo;

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status open_files_decode(DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status check_magic_string(DecodeInfo *decInfo);
Status decoding_lsb_to_size(int *data, char *buffer);
Status decoding_lsb_to_byte(char *data, char *buffer);
Status decode_file(DecodeInfo *decInfo);
Status check_extn_file(DecodeInfo *decInfo);

#endif

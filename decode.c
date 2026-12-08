#include <stdio.h>
#include <string.h>
#include "types.h"
#include "decode.h"

#define IMAGE_HEADER_SIZE 54

/* Validate input filenames and prepare files for decoding */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (argv[2] == NULL)
    {
        printf("Error: Please provide a source BMP filename.\n");
        return e_failure;
    }

    int len = strlen(argv[2]);

    if (len < 5 || len >= MAX_FILE_NAME_LENGTH ||
        strcmp(argv[2] + len - 4, ".bmp") != 0)
    {
        printf("Error: Source file must have a .bmp extension.\n");
        return e_failure;
    }

    strcpy(decInfo->src_image_fname, argv[2]);

    if (argv[3] == NULL)
    {
        strcpy(decInfo->output_fname, "output.txt");
    }
    else
    {
        len = strlen(argv[3]);

        if (len < 4 || len >= MAX_FILE_NAME_LENGTH ||
            strcmp(argv[3] + len - 4, ".txt") != 0)
        {
            printf("Error: Output file must have a .txt extension.\n");
            return e_failure;
        }

        strcpy(decInfo->output_fname, argv[3]);
    }

    return open_files_decode(decInfo);
}

/* Open the source image and output text file */
Status open_files_decode(DecodeInfo *decInfo)
{
    decInfo->fptr_src_image =
        fopen(decInfo->src_image_fname, "rb");

    if (decInfo->fptr_src_image == NULL)
    {
        perror("Unable to open source image");
        return e_failure;
    }

    decInfo->fptr_output =
        fopen(decInfo->output_fname, "w");

    if (decInfo->fptr_output == NULL)
    {
        perror("Unable to open output file");
        fclose(decInfo->fptr_src_image);
        decInfo->fptr_src_image = NULL;
        return e_failure;
    }

    printf("Files opened successfully.\n");
    return e_success;
}

/* Perform the complete decoding process */
Status do_decoding(DecodeInfo *decInfo)
{
    if (check_magic_string(decInfo) == e_failure)
    {
        printf("Error: Magic string verification failed.\n");
        return e_failure;
    }

    if (check_extn_file(decInfo) == e_failure)
    {
        printf("Error: Secret file extension verification failed.\n");
        return e_failure;
    }

    if (decode_file(decInfo) == e_failure)
    {
        printf("Error: Unable to decode the secret file.\n");
        return e_failure;
    }

    printf("Decoding completed successfully.\n");
    return e_success;
}

/* Extract and verify the magic string */
Status check_magic_string(DecodeInfo *decInfo)
{
    char buffer[32];

    if (fseek(decInfo->fptr_src_image,
              IMAGE_HEADER_SIZE, SEEK_SET) != 0)
    {
        return e_failure;
    }

    if (fread(buffer, 1, 32, decInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }

    decoding_lsb_to_size(&decInfo->Magic_String_length, buffer);

    if (decInfo->Magic_String_length < 1 ||
        decInfo->Magic_String_length >= MAX_MAGIC_SIZE)
    {
        return e_failure;
    }

    for (int i = 0; i < decInfo->Magic_String_length; i++)
    {
        if (fread(decInfo->image_data, 1, 8,
                  decInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        decoding_lsb_to_byte(
            &decInfo->Magic_String[i], decInfo->image_data);
    }

    decInfo->Magic_String[decInfo->Magic_String_length] = '\0';

    char input_magic[MAX_MAGIC_SIZE];

    printf("Enter the magic string: ");

    if (scanf("%4s", input_magic) != 1)
    {
        return e_failure;
    }

    if (strcmp(decInfo->Magic_String, input_magic) == 0)
    {
        printf("Magic string verified successfully.\n");
        return e_success;
    }

    return e_failure;
}

/* Reconstruct a 32-bit value from the LSBs of 32 bytes */
Status decoding_lsb_to_size(int *data, char *buffer)
{
    unsigned int value = 0;

    for (int i = 0; i < 32; i++)
    {
        value = (value << 1) |
                ((unsigned char)buffer[i] & 1U);
    }

    *data = (int)value;
    return e_success;
}

/* Reconstruct one character from the LSBs of eight bytes */
Status decoding_lsb_to_byte(char *data, char *buffer)
{
    unsigned char value = 0;

    for (int i = 0; i < 8; i++)
    {
        value = (unsigned char)((value << 1) |
                ((unsigned char)buffer[i] & 1U));
    }

    *data = (char)value;
    return e_success;
}

/* Extract and verify the hidden file extension */
Status check_extn_file(DecodeInfo *decInfo)
{
    char buffer[32];

    if (fread(buffer, 1, 32, decInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }

    decoding_lsb_to_size(
        &decInfo->extn_secret_file_length, buffer);

    int ext_len = decInfo->extn_secret_file_length;

    if (ext_len < 1 || ext_len >= MAX_FILE_SUFFIX)
    {
        return e_failure;
    }

    for (int i = 0; i < ext_len; i++)
    {
        if (fread(decInfo->image_data, 1, 8,
                  decInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        decoding_lsb_to_byte(
            &decInfo->extn_secret_file[i], decInfo->image_data);
    }

    decInfo->extn_secret_file[ext_len] = '\0';

    int output_len = strlen(decInfo->output_fname);

    if (output_len < ext_len ||
        strcmp(decInfo->extn_secret_file,
               decInfo->output_fname + output_len - ext_len) != 0)
    {
        return e_failure;
    }

    printf("Secret file extension verified successfully.\n");
    return e_success;
}

/* Decode the hidden file contents and write them to the output */
Status decode_file(DecodeInfo *decInfo)
{
    char buffer[32];

    if (fread(buffer, 1, 32, decInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }

    decoding_lsb_to_size(&decInfo->size_secret_file, buffer);

    if (decInfo->size_secret_file < 0)
    {
        return e_failure;
    }

    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        char ch;

        if (fread(decInfo->output_data, 1, 8,
                  decInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        decoding_lsb_to_byte(&ch, decInfo->output_data);

        if (fputc((unsigned char)ch, decInfo->fptr_output) == EOF)
        {
            return e_failure;
        }
    }

    printf("Secret file decoded successfully.\n");
    return e_success;
}

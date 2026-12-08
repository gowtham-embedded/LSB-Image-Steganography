#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(int), 1, fptr_image);
    printf("Width: %u pixels\n", width);

    fread(&height, sizeof(int), 1, fptr_image);
    printf("Height: %u pixels\n", height);

    printf("Image size retrieved successfully.\n");

    return width * height * 3;
}

Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image =
        fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {
        perror("Unable to open source image");
        return e_failure;
    }

    encInfo->fptr_secret =
        fopen(encInfo->secret_fname, "r");

    if (encInfo->fptr_secret == NULL)
    {
        perror("Unable to open secret file");
        fclose(encInfo->fptr_src_image);
        return e_failure;
    }

    encInfo->fptr_stego_image =
        fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        perror("Unable to open output image");
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
        return e_failure;
    }

    printf("All required files opened successfully.\n");

    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (argv[2] == NULL || argv[3] == NULL)
    {
        printf("Error: Please provide the source BMP and secret TXT files.\n");
        return e_failure;
    }

    int len = strlen(argv[2]);

    if (len < 4 || strcmp(argv[2] + len - 4, ".bmp") != 0)
    {
        printf("Error: Source image must have a .bmp extension.\n");
        return e_failure;
    }

    len = strlen(argv[3]);

    if (len < 4 || strcmp(argv[3] + len - 4, ".txt") != 0)
    {
        printf("Error: Secret file must have a .txt extension.\n");
        return e_failure;
    }

    strcpy(encInfo->extn_secret_file, ".txt");
    strcpy(encInfo->src_image_fname, argv[2]);
    strcpy(encInfo->secret_fname, argv[3]);

    if (argv[4] == NULL)
    {
        strcpy(encInfo->stego_image_fname, "stego.bmp");
    }
    else
    {
        len = strlen(argv[4]);

        if (len < 4 || strcmp(argv[4] + len - 4, ".bmp") != 0)
        {
            printf("Error: Output file must have a .bmp extension.\n");
            return e_failure;
        }

        strcpy(encInfo->stego_image_fname, argv[4]);
    }

    printf("Encoding arguments validated successfully.\n");

    return open_files(encInfo);
}

Status do_encoding(EncodeInfo *encInfo)
{
    printf("Enter the Magic String: ");

    if (scanf("%4s", encInfo->Magic_String) != 1)
    {
        return e_failure;
    }

    Status state = check_capacity(encInfo);

    if (state == e_failure)
    {
        return e_failure;
    }

    copy_bmp_header(encInfo->fptr_src_image,
                    encInfo->fptr_stego_image);

    encode_magic_string(encInfo);
    encode_secret_file_extn_size(encInfo);
    encode_secret_file_extn(encInfo);
    encode_secret_file_size(encInfo);
    encode_secret_file_data(encInfo);

    copy_remaining_img_data(encInfo->fptr_src_image,
                            encInfo->fptr_stego_image);

    printf("Encoding process completed successfully.\n");

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity =
        get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file =
        get_file_size(encInfo->fptr_secret);

    int len_magic_string = strlen(encInfo->Magic_String);
    int len_file_extn = strlen(encInfo->extn_secret_file);

    uint total_size =
        (encInfo->size_secret_file + 4 + len_file_extn +
         4 + len_magic_string + 4) * 8;

    if (encInfo->image_capacity >= total_size)
    {
        printf("Image has sufficient capacity for encoding.\n");
        return e_success;
    }

    printf("Error: Image has insufficient capacity for encoding.\n");

    return e_failure;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);

    uint size = ftell(fptr);

    printf("Secret file size retrieved successfully.\n");

    return size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);

    char buffer[54];

    fread(buffer, 1, 54, fptr_src_image);
    fwrite(buffer, 1, 54, fptr_dest_image);

    printf("BMP header copied successfully.\n");

    return e_success;
}

Status encode_magic_string(EncodeInfo *encInfo)
{
    int len = strlen(encInfo->Magic_String);

    encode_size_to_lsb(len,
                       encInfo->fptr_src_image,
                       encInfo->fptr_stego_image);

    for (int i = 0; i < len; i++)
    {
        fread(encInfo->image_data, 1, 8,
              encInfo->fptr_src_image);

        encode_byte_to_lsb(encInfo->Magic_String[i],
                           encInfo->image_data);

        fwrite(encInfo->image_data, 1, 8,
               encInfo->fptr_stego_image);
    }

    printf("Magic string encoded successfully.\n");

    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        image_buffer[i] = image_buffer[i] & ~1;

        int bit = (data & (1 << (7 - i))) >> (7 - i);

        image_buffer[i] = image_buffer[i] | bit;
    }

    return e_success;
}

Status encode_size_to_lsb(int size,
                          FILE *fptr_src_image,
                          FILE *fptr_stego_image)
{
    char buffer[32];

    fread(buffer, 1, 32, fptr_src_image);

    for (int i = 0; i < 32; i++)
    {
        buffer[i] = buffer[i] & ~1;

        int bit = (size & (1U << (31 - i))) >> (31 - i);

        buffer[i] |= bit;
    }

    fwrite(buffer, 1, 32, fptr_stego_image);

    return e_success;
}

Status encode_secret_file_extn_size(EncodeInfo *encInfo)
{
    int len = strlen(encInfo->extn_secret_file);

    encode_size_to_lsb(len,
                       encInfo->fptr_src_image,
                       encInfo->fptr_stego_image);

    printf("Secret file extension size encoded successfully.\n");

    return e_success;
}

Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    int len = strlen(encInfo->extn_secret_file);

    for (int i = 0; i < len; i++)
    {
        fread(encInfo->image_data, 1, 8,
              encInfo->fptr_src_image);

        encode_byte_to_lsb(encInfo->extn_secret_file[i],
                           encInfo->image_data);

        fwrite(encInfo->image_data, 1, 8,
               encInfo->fptr_stego_image);
    }

    printf("Secret file extension encoded successfully.\n");

    return e_success;
}

Status encode_secret_file_size(EncodeInfo *encInfo)
{
    encode_size_to_lsb(encInfo->size_secret_file,
                       encInfo->fptr_src_image,
                       encInfo->fptr_stego_image);

    printf("Secret file size encoded successfully.\n");

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);

    char ch;

    for (int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(encInfo->image_data, 1, 8,
              encInfo->fptr_src_image);

        ch = fgetc(encInfo->fptr_secret);

        encode_byte_to_lsb(ch, encInfo->image_data);

        fwrite(encInfo->image_data, 1, 8,
               encInfo->fptr_stego_image);
    }

    printf("Secret file data encoded successfully.\n");

    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer[100];
    size_t n;

    while ((n = fread(buffer, 1, sizeof(buffer), fptr_src)) > 0)
    {
        fwrite(buffer, 1, n, fptr_dest);
    }

    printf("Remaining image data copied successfully.\n");

    return e_success;
}
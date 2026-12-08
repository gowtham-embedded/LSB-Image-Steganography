
#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    DecodeInfo decInfo;
    EncodeInfo encInfo;
    Status state;

    if (argc < 3)
    {
        printf("Error: Insufficient arguments.\n");
        return e_failure;
    }

    OperationType operation = check_operation_type(argv);

    if (operation == e_encode)
    {
        if (argc < 4)
        {
            printf("Error: Insufficient arguments for encoding.\n");
            return e_failure;
        }

        state = read_and_validate_encode_args(argv, &encInfo);

        if (state == e_success)
        {
            state = do_encoding(&encInfo);

            if (state == e_success)
            {
                printf("Encoding completed successfully.\n");
                return 0;
            }
        }

        printf("Error: Encoding failed.\n");
    }
    else if (operation == e_decode)
    {
        state = read_and_validate_decode_args(argv, &decInfo);

        if (state == e_success)
        {
            state = do_decoding(&decInfo);

            if (state == e_success)
            {
                printf("Decoding completed successfully.\n");

                char ch;

                rewind(decInfo.fptr_output);

                printf("Secret Message:\n");

                while ((ch = fgetc(decInfo.fptr_output)) != EOF)
                {
                    putchar(ch);
                }

                printf("\n");

                return 0;
            }
        }

        printf("Error: Decoding failed.\n");
    }
    else
    {
        printf("Error: Please enter a valid operation type.\n");
        return e_failure;
    }

    return e_failure;
}

OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        printf("Encode operation started.\n");
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        printf("Decode operation started.\n");
        return e_decode;
    }
    else
    {
        printf("Error: Unsupported operation type.\n");
        return e_unsupported;
    }
}

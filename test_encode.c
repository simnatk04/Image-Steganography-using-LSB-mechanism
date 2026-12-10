#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char **argv)
{
    if(argc < 2)
    {
        printf("Insufficient arguments.\n");
        return e_failure;
    }
    
    if(check_operation_type(argv) == e_encode)
    {
        if(argc < 4)
        {
            printf("Insufficient no. of arguments.\n");
            return e_failure;
        }
       
        printf("We choose encoding.\n");
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("Read and validate successful.\n");
            if(do_encoding(&encInfo) == e_success)
            {
                printf("Encoding is successfully completed.\n");
            }
            else
            {
                printf("Encoding is unsuccessfull.\n");
                return e_failure;
            }
        }
        else
        {
            printf("Read and validate unsuccessful.\n"); 
            return e_failure;
        } 
    }

    else if(check_operation_type(argv) == e_decode)
    {
        if(argc < 3)
        {
            printf("Insufficient no. of arguments.\n");
            return e_failure;
        }

        printf("We choose decoding.\n");
        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("Read and validate successful.\n");
            if(do_decoding(&decInfo) == e_success)
            {
                printf("Decoding is succesfully completed.\n");
            }
            else
            {
                printf("decoding is unsuccessfull.\n");
                return e_failure;
            }
        }
        else
        {
            printf("Read and validate unsuccessful.\n"); 
            return e_failure;
        } 

    }

    else
    {
        printf("Unsupported, pass correct arguments.\n");
        return e_failure;
    }

    return e_success;
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-e") == 0)
        return e_encode;

    else if(strcmp(argv[1], "-d") == 0)
        return e_decode;

    else
        return e_unsupported;
}
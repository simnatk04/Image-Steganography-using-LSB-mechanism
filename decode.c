#include <stdio.h>
#include <string.h>

#include "decode.h"
#include "common.h"
#include "types.h"


/*------------------- VALIDATION -------------------*/

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2], ".bmp") != NULL)
    {
        printf("Stego file is correct.\n");
        decInfo->stego_image_fname = argv[2];
    }

    else
    {
        printf("Stego file is incorrect.\n");
        return e_failure;
    }

    return e_success;
}

/*--------------------------DECODE FUNCTION-------------------------------*/

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo) == e_failure)
        return e_failure;
    if(decode_magic_string(decInfo) == e_failure)
        return e_failure;
    if(decode_size_of_extn(decInfo) == e_failure)
        return e_failure;
    if(decode_secret_file_extn(decInfo) == e_failure)
        return e_failure;
    if(decode_secret_file_size(decInfo) == e_failure)
        return e_failure;
    if(open_output_file(decInfo) == e_failure)
        return e_failure;
    if(decode_secret_file_data(decInfo) == e_failure)
        return e_failure;

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    return e_success;
}


/*------------------- OPEN STEGO IMAGE -------------------*/

Status open_decode_files(DecodeInfo *decInfo)
{
    if((decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r"))!= NULL)
    {
        printf("Stego file opened successfully.\n");
    }

    else
    {
        printf("Stego file opening is unsuccessfull.\n");
        return e_failure;
    }
    /* Skip the 54-byte BMP header */
    if (fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
        return e_failure;

    return e_success;
}

/*--------------------DECODING MAGIC STRING-----------------------*/

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[strlen(MAGIC_STRING)+ 1];

    for(int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        if(decode_byte_from_lsb(decInfo->fptr_stego_image, &magic_string[i]) == e_failure)
            return e_failure;
    }
    magic_string[strlen(MAGIC_STRING)] = '\0';
    if(strcmp(magic_string, MAGIC_STRING) != 0)
    {
        return e_failure;
    }
    printf("Magic string is decoded successfully.\n");
    // printf("%s\n", magic_string);
    return e_success;
}

Status decode_byte_from_lsb(FILE *fptr_stego_image,unsigned char *data)
{
    unsigned char image_byte;
    unsigned char ch = 0;

    for(int i = 0; i < 8; i++)
    {
        if(fread(&image_byte, 1, 1, fptr_stego_image) != 1)
        {
            return e_failure;
        }
        unsigned char get = image_byte & 1;
        ch = ch | (get << i);
    }
    *data = ch;
    return e_success;
}

/*---------------DECODE SIZE OF SECRET FILE EXTENSION--------*/

Status decode_int_from_lsb(DecodeInfo *decInfo, unsigned int *data)
{
    unsigned int size = 0;
    unsigned char image_byte;
    unsigned char get;

    for(int i = 0 ; i < 32; i++)
    {
        if(fread(&image_byte, 1, 1, decInfo->fptr_stego_image) != 1)
            return e_failure;

        get = image_byte & 1;
        size = size | ((unsigned int)get << i);
    }

    *data = size;

    return e_success;
}

Status decode_size_of_extn(DecodeInfo *decInfo)
{
    unsigned int size;
    if(decode_int_from_lsb(decInfo, &size) == e_failure)
    {
        printf("Decoding of size of secret file extension is unsuccessful.\n");
        return e_failure;
    }

    decInfo->size_extn = size;
    printf("Decoding of size of secret file extension is successful.\n");
    // printf("%d\n",decInfo->size_extn);

    return e_success;
}

/*------------------DECODING EXTENSION OF SECRET FILE---------------------*/
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    unsigned char data[decInfo->size_extn + 1];

    for(int i = 0; i < decInfo->size_extn; i++)
    {
        if(decode_byte_from_lsb(decInfo->fptr_stego_image, &data[i]) == e_failure)
        {
            printf("Decoding of secret file extension is unsuccessful.\n");
            return e_failure;
        }
    }

    data[decInfo->size_extn] = '\0';

    strcpy(decInfo->extn_secret_file, data);
    printf("Decoding of secret file extension is successful.\n");
    // printf("%s\n", decInfo->extn_secret_file);

    return e_success;
}

/*------------------DECODING SIZE OF SECRET FILE-----------------*/

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    unsigned int size;
    if(decode_int_from_lsb(decInfo, &size) == e_failure)
    {
        printf("Decoding of size of secret file is unsuccessful.\n");
        return e_failure;
    }

    decInfo->size_secret_file = size;
    printf("Decoding of size of secret file extension is successful.\n");
    // printf("%d\n",decInfo->size_secret_file);

    return e_success;
}

/*-----------------OPENING OUTPUT FILE-----------------*/

Status open_output_file(DecodeInfo *decInfo)
{
    strcpy(decInfo->output_fname, "output");
    strcat(decInfo->output_fname, decInfo->extn_secret_file);

    if((decInfo->fptr_output = fopen(decInfo->output_fname, "wb")) == NULL)
    {    
        perror("fopen output");
        return e_failure;
    }

    printf("Output file opened successfully.\n");

    return e_success;
}


/*---------------DECODING SECRET FILE DATA-------------*/

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    unsigned char data;
    
    for(int i = 0; i < decInfo->size_secret_file; i++)
    {
        if(decode_byte_from_lsb(decInfo->fptr_stego_image, &data) == e_failure)
        {
            printf("Secret data decoding is unsuccessfull.\n");
            return e_failure;
        }

        if(fwrite(&data, 1, 1, decInfo->fptr_output) != 1)
        {
            printf("Failed to write byte %u\n", i);
            return e_failure;
        }
    }

    printf("Secret data decoded successfully.\n");
    return e_success;
}


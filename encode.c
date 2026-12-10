#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/*--------------------------VALIDATION-----------------------------------*/

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2], ".bmp") != NULL)
    {
        printf("Source file is correct.\n");
        encInfo->src_image_fname = argv[2];
    }

    else
    {
        printf("Source file is incorrect.\n");
        return e_failure;
    }


    char *extn = strrchr(argv[3], '.');

    if(extn != NULL && extn != argv[3] && extn[1] != '\0')
    {
        printf("Secret file is correct.\n");
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, extn);
    }

    else
    {
        printf("Secret file is incorrect.\n");
        return e_failure;
    }

    if(argv[4] != NULL && strstr(argv[4], ".bmp") != NULL)
    {
        printf("Stego file is correct.\n");
        encInfo->stego_image_fname = argv[4];
    }

    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

/*-----------------------------------ENCODING FUNCTION-----------------------------------*/

Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_failure)
        return e_failure;
    if(check_capacity(encInfo) == e_failure)
        return e_failure;
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
        return e_failure;
    if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
        return e_failure;
    if(encode_size_of_extn(encInfo) == e_failure)
        return e_failure;
    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
        return e_failure;
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
        return e_failure;
    if(encode_secret_file_data(encInfo) == e_failure)
        return e_failure;
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_success;
}

/*--------------------------------------OPENING FILES------------------------------------*/

Status open_files(EncodeInfo *encInfo)
{
    if((encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r")) != NULL)
    {
        printf("Source file opened successfully.\n");
    }

    else
    {
        printf("Source file opening is unsuccessfull.\n");
        return e_failure;
    }

    if((encInfo->fptr_secret = fopen(encInfo->secret_fname, "r")) != NULL)
    {
        printf("Secret file opened successfully.\n");
    }

    else
    {
        printf("Secret file opening is unsuccessfull.\n");
        return e_failure;
    }

    if((encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w")) != NULL)
    {
        printf("Stego file opened successfully.\n");
    }

    else
    {
        printf("Stego file opening is unsuccessfull.\n");
        return e_failure;
    }

    return e_success;
}

/*-----------------------------SIZE CALCULATION------------------------------------------*/

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    if(encInfo->image_capacity >= (strlen(MAGIC_STRING) + 4 + strlen(encInfo->extn_secret_file) + 4 + encInfo->size_secret_file)*8)
    {
        printf("Image has sufficient capacity.\n");
    }

    else
    {
        printf("Image does not have sufficient capacity.\n");
        return e_failure;
    }

    return e_success;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    fseek(fptr_image, 18, SEEK_SET);
    fread(&width, 4, 1, fptr_image);
    fread(&height, 4, 1, fptr_image);

    return width*height*3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

/*----------------------------------COPYING BMP HEADER---------------------------------------*/

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];
    rewind(fptr_src_image);
    fread(arr, 1, 54, fptr_src_image);
    fwrite(arr, 1, 54, fptr_dest_image);
    return e_success;
}

/*------------------------------------ENCODING MAGIC STRING-------------------------------------*/

Status encode_byte_to_lsb(char data, char *arr)
{
    for(int i = 0 ; i < 8; i++)
    {
       unsigned char get = ((unsigned char)data>>i) & 1;
       arr[i] = arr[i] & (~1);
       arr[i] = arr[i] | get;
    }
    return e_success;
}

void encode_string_to_image(const char *str, int size, EncodeInfo *encInfo)
{
    char arr[8];

    for(int i = 0; i < size; i++)
    {
        fread(arr, 1, 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(str[i], arr);
        fwrite(arr, 1, 8, encInfo->fptr_stego_image);
    }
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    encode_string_to_image(magic_string, strlen(magic_string), encInfo);
    return e_success;
}



/*---------------------ENCODING SIZE OF SECRET FILE EXTENSION-----*/

void encode_int_to_lsb(int data, char *arr)
{
    for(int i = 0 ; i < 32; i++)
    {
        unsigned char get = ((unsigned int)data>>i) & 1;
        arr[i] = arr[i] & (~1);
        arr[i] = arr[i] | get;
    }
}

Status encode_size_of_extn(EncodeInfo *encInfo)
{
    char arr[32];

    fread(arr, 1, 32, encInfo->fptr_src_image);
    encode_int_to_lsb(strlen(encInfo->extn_secret_file), arr);
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    return e_success;
}

/*----------------------------ENCODING SECRET FILE EXTENSION-------------------------------*/

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    encode_string_to_image(file_extn, strlen(encInfo->extn_secret_file), encInfo);
    return e_success;
}

/*----------------------------ENCODING SIZE OF SECRET FILE--------------------------------*/

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 1, 32, encInfo->fptr_src_image);
    encode_int_to_lsb(file_size, arr);
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    return e_success;
}


/*----------------------------ENCODING SECRET FILE DATA----------------------------------*/

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);
    for(int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(encInfo->secret_data, 1, 1, encInfo->fptr_secret);
        encode_string_to_image(encInfo->secret_data, 1, encInfo);
    }
    return e_success;
}

/*-------------------------------------COPY REMAINING DATA TO STEGO------------------*/

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;
    while((ch=fgetc(fptr_src))!=EOF)
    {
        fputc(ch, fptr_dest);
    }
    return e_success;
}
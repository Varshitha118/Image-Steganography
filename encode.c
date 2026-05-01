#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <stdlib.h>
#include <string.h>

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
//
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (argv[2] != NULL && strstr(argv[2], ".bmp") != NULL)//check source file is .bmp or not
    {
        encInfo->src_image_fname = argv[2];

        if (argv[3] != NULL && strstr(argv[3], ".") != NULL)//check secret file has . or not
        {
            encInfo->secret_fname = argv[3];

            if (argv[4] != NULL)//check if stego image is provided 
            {
                if (strstr(argv[4], ".bmp") != NULL)//check stego file is .bmp or not
                {
                    encInfo->stego_image_fname = argv[4];
                }
                else
                {
                    return e_failure;//if not .bmp return 
                }
            }
            else
            {
                encInfo->stego_image_fname = "stego.bmp";//default file name
            }
            return e_success;
        }
    }
    return e_failure;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");//opens source file in binary read mode
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");//opens secret file in binary read mode
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");//opens stego file in binary wtite mode
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);//moving file pointer to last 
    uint size = ftell(fptr);//by moving file pointer to last find the size of file
    rewind(fptr);//rewind the file pointer to begining 
    return size;
}
Status check_capacity(EncodeInfo *encInfo)//to check if image can hold the secret file
{
    //get the capacity of image and size of the secret file
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if((encInfo->image_capacity-54) > (strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file )*8)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)//to copt 54 bytes bmp header
{
    fseek(fptr_src_image,0, SEEK_SET);
    char arr[54];
    fread(arr,54,1,fptr_src_image);
    fwrite(arr,54,1,fptr_dest_image);
    return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer)//to encode byte of data into lsb of image pixel
{
    for(int i = 0; i < 8; i++)
    {
        image_buffer[i] = image_buffer[i]&(~1);
        char get = (data & 1<<i)>>i;
        image_buffer[i] = image_buffer[i] | get;
    }
    return e_success;
}

Status encode_string_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char arr[8];
    for(int i = 0; i < size; i++)
    {
        fread(arr, 8, 1, fptr_src_image);
        encode_byte_to_lsb(data[i], arr);
        fwrite(arr, 8, 1, fptr_stego_image);
    }
    return e_success;
}
Status encode_integer_to_lsb(int data, char *image_buffer)//to encode integer into lsb of image pixel
{
    for(int i = 0; i < 32; i++)   
    {
        image_buffer[i] = image_buffer[i]&(~1);//clear the lsb
        char get = (data & 1<<i)>>i;//extract bit from integer
        image_buffer[i] = image_buffer[i] | get;//to set lsb to extracted bit
    }
   return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)//to encode the magic string into image
{
    encode_string_to_image(MAGIC_STRING, strlen(MAGIC_STRING), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}
Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)//to encode size of secret file extn into image
{
    char arr[32];
    int size = strlen(file_extn);

    fread(arr,32,1,encInfo->fptr_src_image);
    encode_integer_to_lsb(size,arr);
    fwrite(arr,32,1,encInfo->fptr_stego_image);

    return e_success;
}
Status encode_secret_file_extn(EncodeInfo *encInfo)//to encode secret file extn into image
{
    encode_string_to_image(encInfo->extn_secret_file,strlen(encInfo->extn_secret_file),encInfo->fptr_src_image,encInfo->fptr_stego_image);

    return e_success;
}
Status encode_secret_file_size(EncodeInfo *encInfo)//to encode size of secret file data into image
{
    char arr[32];

    fread(arr, 32, 1, encInfo->fptr_src_image);
    encode_integer_to_lsb(encInfo->size_secret_file, arr);
    fwrite(arr, 32, 1, encInfo->fptr_stego_image);

    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)//to encode secret file data into image
{
    rewind(encInfo->fptr_secret);

    char data_str[encInfo->size_secret_file];

    fread(data_str, encInfo->size_secret_file, 1, encInfo->fptr_secret);

    encode_string_to_image(data_str,encInfo->size_secret_file,encInfo->fptr_src_image,encInfo->fptr_stego_image);

    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)//to copy remaining data after encoding
{
    char arr;
    while(fread(&arr,1,1,fptr_src) == 1)
    {
    fwrite(&arr, 1, 1,fptr_dest);
    }
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_failure)
    {
        return e_failure;
    }
    printf("opened file successfully\n");

    if(check_capacity(encInfo) == e_failure)
    {
        return e_failure;
    }
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)  == e_failure)
    {
        return e_failure;
    }
    printf("bmp header copied successfully\n");

    if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        return e_failure;
    }
    printf("magic string encoded successfully\n");

    if(encode_secret_file_extn_size(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        return e_failure;
    }
    printf("secret file extn size encoded successfully\n");

    if(encode_secret_file_extn(encInfo) == e_failure)
    {
        return e_failure;
    }
    printf("secret file extn encoded successfully\n");

    if(encode_secret_file_size(encInfo) == e_failure)
    {
        return e_failure;
    }
    printf("secret file data size encoded successfully\n");
    
    if(encode_secret_file_data(encInfo) == e_failure)
    {
        return e_failure;
    }
    printf("secret file data encoded successfully\n");

    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    printf("remaining_img_data copied successfully\n");

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_stego_image);
    fclose(encInfo->fptr_secret);

    return e_success;
}
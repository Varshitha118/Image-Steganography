#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

OperationType check_operation_type(char *argv[])// Function to check whether user selected encode or decode operation
{
    if (strcmp(argv[1], "-e") == 0)// If user entered -e, return encode operation
        return e_encode;
    else if (strcmp(argv[1], "-d") == 0) // If user entered -d, return decode operation
        return e_decode;
    else
        return e_unsupported;// If option is not both -e nor -d, return unsupported
}

int main(int argc, char *argv[])
{
     // Check if minimum number of arguments are provided
    if (argc < 2)
    {
        printf("Use: ./a.out -e/-d <files>\n");
        return 0;
    }

     //to Determine the operation type based on user input
    OperationType res = check_operation_type(argv);

    // If encoding is selected
    if (res == e_encode)
    {
        printf("selected encoding\n");// Display encoding message
        EncodeInfo encInfo;// Create structure variable for encoding

        if (read_and_validate_encode_args(argv, &encInfo) == e_success) // to Validate encoding arguments
        {
            if (do_encoding(&encInfo) == e_success)//Perform encoding process
            {
                printf("Encoding successful\n");
            }
        }
    }
    else if (res == e_decode)    // If decoding is selected
    {
        printf("selected decoding\n");// Display decoding message
        DecodeInfo decInfo;// Create structure variable for decoding

        if (read_and_validate_decode_args(argv, &decInfo) == e_success)// to Validate decoding arguments
        {
            if (do_decoding(&decInfo) == e_success)//Perform decoding process
            {
                printf("Decoding successful\n");
            }
        }
    }
    else
    {
        printf("Invalid option\n"); //if not both encoding and decoding
    }

    return 0;
}



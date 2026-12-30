#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ISO_SECTOR_SIZE 2048
#define DISCARDED_ENDING_BYTES 288
#define DISCARDED_HEADER_BYTES 16

// global variables
FILE *fp_cue = NULL;
FILE *fp_bin = NULL;
FILE *fp_op = NULL;

// function declarations
int uninitialise(void);


int main(int argc, char* argv[])
{

    if (argc < 3)
    {
        printf("Please specify both BIN and CUE files to convert to ISO\n");
        return 1;
    }

    char* path_cue = NULL;
    char* path_bin = NULL;
    char* path_op = NULL;
    char line [300];

    int i = 1;
    while(i != 3)
    {
        if (strstr(argv[i], ".cue") || strstr(argv[i], ".CUE"))
        {
            printf(".CUE file found: %s\n\n", argv[i]);
            path_cue = argv[i];
        }
        else if (strstr(argv[i], ".bin") || strstr(argv[i], ".BIN"))
        {
            printf(".BIN file found: %s\n\n", argv[i]);
            path_bin = argv[i];
        }
        else
        {
            printf("Unsupported file type - only BIN and CUE files supported (for now)\n");
            printf("ERROR: %s\n", argv[i]);
            return 1;
        }

        i++;
    }

    if (path_cue == NULL)
    {
        printf("CUE file could not be read\n");
        return 1;
    }

    if (path_bin == NULL)
    {
        printf("BIN file could not be read\n");
        return 1;
    }
    
    errno_t cue_err = fopen_s(&fp_cue, path_cue, "r");
    errno_t bin_err = fopen_s(&fp_bin, path_bin, "rb");

    if(cue_err)
    {
        printf("Error reading CUE file\n");
        return 1;
    }

    if(bin_err)
    {
        printf("Error reading BIN file\n");
        return 1;
    }

    // Print CUE contents
    // printf("contents of the CUE file:\n%s\n\n", fp_cue);

    int track_num = 0;
    char mode[6];
    int sector_size = 0;

    char* tokens = NULL;
    // char* sub_tok = NULL;
    char* next = NULL;
    // char* sub_next = NULL;

    for (int j = 0; j < 5; j++)
    {
        mode[j] = 'a'; // giving mode a default value
    }

    mode[5] = '\0';

    printf("Reading contents of the CUE file...\n\n");
    while (fgets(line, sizeof(line), fp_cue) != NULL) 
    {
        printf("%s\n", line);

        if (strstr(line, "TRACK"))
        {
            tokens = strtok_s(line, "/ ", &next);

            if (tokens == NULL)
            {
                printf("CUE file contents could not be read\n");
                return 1;
            }

            tokens = strtok_s(NULL, "/ ", &next);

            if (tokens == NULL)
            {
                printf("CUE file contents could not be read\n");
                return 1;
            }


            track_num = atoi(tokens);

            tokens = strtok_s(NULL, "/ ", &next);

            if (tokens == NULL)
            {
                printf("CUE file contents could not be read\n");
                return 1;
            }

            strcpy_s(mode,6,tokens);

            tokens = strtok_s(NULL, "/ ", &next);

            if (tokens == NULL)
            {
                printf("CUE file contents could not be read\n");
                return 1;
            }

            sector_size = atoi(tokens);
        }

    }

    printf("track_num: %d\nmode: %s\nsector_size: %d\n", track_num, mode, sector_size);

    if (strcmp(mode,"MODE1") != 0 || sector_size != 2352)
    {
        printf("Unsupported or corrupted file detected\n");
        return -1;
    }

    if (sector_size == 0)
    {
        printf("Unsupported or corrupted file detected\n");
        return -1;
    }

    printf("Finding size of the BIN file...\n\n");
    fseek(fp_bin, 0, SEEK_END);

    long bin_size = ftell(fp_bin);

    if (bin_size == 0)
    {
        printf("Binary has a size of 0!\n");
        return -1;
    }

    // return cursor to beginningof bin file
    fseek(fp_bin, 0, SEEK_SET);

    printf("BIN file size: %ld\n", bin_size);

    // check if BIN file size is divisiible by 2352

    if (bin_size % sector_size == 0)
    {
        printf("BIN size is divisible by %d!: %ld\n\n", sector_size,bin_size/sector_size);
    }
    else
    {
        printf("BIN size not divisible by %d, something is wrong\n", sector_size);
        return -1;  
    }

    // read first sector

    unsigned char buffer[2352];

    // create output file

    errno_t op_err = fopen_s(&fp_op, "output.iso", "wb");

    if(op_err)
    {
        printf("Error creating output ISO file\n");
        return 1;
    }
    else
    {
        printf("output file created\n");
    }

    printf("Writing output.iso...");


    for (int j = 0; j < bin_size/sector_size; j++)
    {
        fseek(fp_bin, DISCARDED_HEADER_BYTES, SEEK_CUR); // start from 16th byte, ignore 16 byte header

        int sec_byte_count = fread(buffer, 1, ISO_SECTOR_SIZE, fp_bin); // read 2048 bytes, ignore last 2352-20488 bytes

        if (sec_byte_count != ISO_SECTOR_SIZE)
        {
            printf("Incorrect sector byte count\n");
            return -1;
        }

        int bytes_written = fwrite(buffer, 1,ISO_SECTOR_SIZE,fp_op);

        if (bytes_written != ISO_SECTOR_SIZE)
        {
            printf("Incorrect number of bytes written,aborting...\n");

            return -1;
        }

        fseek(fp_bin, DISCARDED_ENDING_BYTES, SEEK_CUR); // skip 288 bytes and move to the next sector

    }

    printf("Done!\n");

    fclose (fp_op);

    fp_op = NULL;

    printf("Verifying output file...\n");

    op_err = fopen_s(&fp_op, "output.iso", "rb");

    if(op_err)
    {
        printf("Error opening output ISO file\n");
        return 1;
    }
    else
    {
        printf("output file opened\n");
    }


    fseek(fp_op, 16*ISO_SECTOR_SIZE+1, SEEK_SET);

    unsigned char buff[5];

    fread(buff, 1, 5, fp_op);

    // printf("%s\n", buff);

    int res = memcmp(buff, "CD001", 5);

    if (res != 0)
    {
        printf("File verification failed\n");
        return -1;
    }
    else
    {
        printf("File verified succesfully\n");
    }

    
    // cleanup
    uninitialise();

    return 0;
}

int uninitialise()
{
    if (fp_op)
    {
        fclose (fp_op);

        fp_op = NULL;
    }
    if (fp_cue)
    {
        fclose(fp_cue);

        fp_cue = NULL;
    }

    if (fp_bin)
    {
        fclose(fp_bin);

        fp_bin = NULL;
    }

    return 0;
}

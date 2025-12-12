#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        return 1;
    }

    FILE *card_raw = fopen(argv[1], "r");
    if (card_raw == NULL)
    {
        return 1;
    }

    uint8_t buffer[512];
    bool found_jpeg = false;
    int counter = 0;
    FILE *img = NULL;
    char file_name[8];

    // main core logic here is
    //So the logic is:

/*  Block 1: New JPEG header -> start writing -> file 000.jpg
    Block 2: No new header -> continue writing into 000.jpg
    Block 3: No new header -> continue writing into 000.jpg
    Block 4: New JPEG header -> close 000.jpg, start 001.jpg
    Block 5: No new header -> write into 001.jpg

    … and so on.
*/

    while (fread(buffer, 1, 512, card_raw))
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            found_jpeg = true;
        }

        if (found_jpeg == true)
        {
            if (counter != 0)
            {
                fclose(img);
            }
            sprintf(file_name, "%03i.jpg", counter); // THIS IS CREATING A FILE LIKE 000.JPG , OO1.JPG
            img = fopen(file_name, "w"); // OPENING THAT CREATED FILE
            fwrite(buffer, 1, 512, img); // WRITING ALL THE DATA IN IT 
            found_jpeg = false;
            counter++;
        }
        else if (counter != 0)
        {
            fwrite(buffer, 1, 512, img);
        }
    }
    fclose(img);
    fclose(card_raw);
}

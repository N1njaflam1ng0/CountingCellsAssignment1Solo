//To compile (win): gcc cbmp.c main.c -o main.exe -std=c99
//To run (win): main.exe example.bmp example_inv.bmp

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "cbmp.h"

#define true 1
#define false 0

//Function to invert pixels of an image (negative)
void invert(unsigned char input_image[BMP_WIDTH][BMP_HEIGHT][BMP_CHANNELS],
            unsigned char output_image[BMP_WIDTH][BMP_HEIGHT][BMP_CHANNELS]) {
    for (int x = 0; x < BMP_WIDTH; x++) {
        for (int y = 0; y < BMP_HEIGHT; y++) {
            for (int c = 0; c < BMP_CHANNELS; c++) {
                output_image[x][y][c] = 255 - input_image[x][y][c];
            }
        }
    }
}

void convertToGrayScale(unsigned char input_image[BMP_WIDTH][BMP_HEIGHT][BMP_CHANNELS],
                        unsigned char output_image[BMP_WIDTH][BMP_HEIGHT]) {
    for (int x = 0; x < BMP_WIDTH; x++) {
        for (int y = 0; y < BMP_HEIGHT; y++) {
                output_image[x][y] = (input_image[x][y][0] + input_image[x][y][1] + input_image[x][y][2]) / 3;
        }
    }
}

void binaryThreshold(unsigned char inputImage[BMP_WIDTH][BMP_HEIGHT]) {
    for (int x = 0; x < BMP_WIDTH; x++) {
        for (int y = 0; y < BMP_HEIGHT; y++) {
            if (inputImage[x][y] <= 90) { // Binary threshold
                inputImage[x][y] = 0;
            } else {
                inputImage[x][y] = 255;
            }
        }
    }
    //Remove outer frame
    for (int x = 0; x < BMP_WIDTH; ++x) {
        for (int y = 0; y < BMP_HEIGHT; ++y) {
            inputImage[x][0] = 0;
            inputImage[x][1] = 0;
            inputImage[x][BMP_HEIGHT - 1] = 0;
            inputImage[x][BMP_HEIGHT - 2] = 0;
            inputImage[0][y] = 0;
            inputImage[1][y] = 0;
            inputImage[BMP_WIDTH - 1][y] = 0;
            inputImage[BMP_WIDTH - 2][y] = 0;
        }
    }
}

void copy(unsigned char input_image[BMP_WIDTH][BMP_HEIGHT], unsigned char output_image[BMP_WIDTH][BMP_HEIGHT]) {
    for (int x = 0; x < BMP_WIDTH; x++) {
        for (int y = 0; y < BMP_HEIGHT; y++) {
                output_image[x][y] = input_image[x][y];
        }
    }
}

void copyFull(unsigned char input_image[BMP_WIDTH][BMP_HEIGHT][BMP_CHANNELS], unsigned char output_image[BMP_WIDTH][BMP_HEIGHT][BMP_CHANNELS]) {
    for (int x = 0; x < BMP_WIDTH; x++) {
        for (int y = 0; y < BMP_HEIGHT; y++) {
            for (int c = 0; c < BMP_CHANNELS; ++c) {
                output_image[x][y][c] = input_image[x][y][c];
            }
        }
    }
}

int shouldPixelErode(unsigned char Image[BMP_WIDTH][BMP_HEIGHT], const int x, const int y) {
    const int structering_Map[3][3] = {
        {0, 1, 0},
        {1, 1, 1},
        {0, 1, 0}
    };


    // Checks all neighbors
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // If an element is '1' check the color

            if (structering_Map[i + 1][j + 1] == 1) {
                const int neightbor_x = x + i;
                const int neightbor_y = y + j;

                if (Image[neightbor_x][neightbor_y] == 0) {
                    return true;
                }
            }
        }
    }
    return false;
}

int erodeImage(unsigned char inputImage[BMP_WIDTH][BMP_HEIGHT], unsigned char temp[BMP_WIDTH][BMP_HEIGHT]) {
    int pixelsEroded = 0;

    for (int x = 0; x < BMP_WIDTH; x++) {
        for (int y = 0; y < BMP_HEIGHT; y++) {
             if (temp[x][y] == 255) {
                if (shouldPixelErode(temp, x, y) == true) {
                    inputImage[x][y] = 0;
                    pixelsEroded += 1;
                }
            }
        }
    }
    return pixelsEroded;
}

char checkForCell (unsigned char inputImage[BMP_WIDTH][BMP_HEIGHT], const int x, const int y) {
    for (int i = -6; i < 6; ++i) {
        if (inputImage[x + i][y - 6] || inputImage[x + i][y + 6]) {
            return false;
        }
        if (inputImage[x - 6][y + i] || inputImage[x + 6][y + i]) {
            return false;
        }
    }
    for (int i = -7; i < 7; ++i) {
        if (inputImage[x + i][y - 7] || inputImage[x + i][y + 7]) {
            return false;
        }
        if (inputImage[x - 7][y + i] || inputImage[x + 7][y + i]) {
            return false;
        }
    }
    return true;
}

int detectCells(unsigned char inputImage[BMP_WIDTH][BMP_HEIGHT], unsigned char locations[BMP_WIDTH][BMP_HEIGHT]) {
    int cellsDetected = 0;
    for (int x = 0; x < BMP_WIDTH; x++) {
        for (int y = 0; y < BMP_HEIGHT; y++) {
            if (inputImage[x][y]) {
                if (checkForCell(inputImage, x ,y) == true) {
                    cellsDetected++;
                    locations[x][y] = 1;
                    for (int i = -8; i < 8; i++) {
                        for (int j = -8; j < 8; j++) {
                            inputImage[x + i][y + j] = 0;
                        }
                    }
                }
            }
        }
    }
    return cellsDetected;
}

void createFinalImage (unsigned char finalImage[BMP_WIDTH][BMP_HEIGHT][BMP_CHANNELS], unsigned char locations[BMP_WIDTH][BMP_HEIGHT]) {

    for (int x = 0; x < BMP_WIDTH; ++x) {
        for (int y = 0; y < BMP_HEIGHT; ++y) {
            if (locations[x][y]) {
                for (int i = -10; i < 10; ++i) {
                    // Draw on x-axis
                    finalImage[x + i][y][0] = 255;
                    finalImage[x + i][y + 1][0] = 255;
                    finalImage[x + i][y - 1][0] = 255;
                    finalImage[x + i][y][1] = 0;
                    finalImage[x + i][y + 1][1] = 0;
                    finalImage[x + i][y - 1][1] = 0;
                    finalImage[x + i][y][2] = 0;
                    finalImage[x + i][y + 1][2] = 0;
                    finalImage[x + i][y - 1][2] = 0;

                    // Draw on y-axis
                    finalImage[x][y + i][0] = 255;
                    finalImage[x + 1][y + i][0] = 255;
                    finalImage[x - 1][y + i][0] = 255;
                    finalImage[x][y + i][1] = 0;
                    finalImage[x + 1][y + i][1] = 0;
                    finalImage[x - 1][y + i][1] = 0;
                    finalImage[x][y + i][2] = 0;
                    finalImage[x + 1][y + i][2] = 0;
                    finalImage[x - 1][y + i][2] = 0;
                }
            }
        }
    }
}

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGHT][BMP_CHANNELS];
unsigned char output_image[BMP_WIDTH][BMP_HEIGHT];
unsigned char copyImage[BMP_WIDTH][BMP_HEIGHT];
unsigned char finalImage[BMP_WIDTH][BMP_HEIGHT][BMP_CHANNELS];
unsigned int cellCount = 0;
unsigned char cellLocations[BMP_WIDTH][BMP_HEIGHT];
clock_t end, start;
double cpuTimeUsed;

//Main function
int main(int argc, char **argv) {
    //argc counts how may arguments are passed
    //argv[0] is a string with the name of the program
    //argv[1] is the first command line argument (input image)
    //argv[2] is the second command line argument (output image)

    //Checking that 2 arguments are passed
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <output file path> <output file path>\n", argv[0]);
        exit(1);
    }

    printf("Example program - 02132 - A1\n");

    //Load image from a file
    read_bitmap(argv[1], input_image);

    start = clock();
    //Run inversion
    // invert(input_image,output_image);


    //Converting to a gray scale
    convertToGrayScale(input_image, output_image);

    //Using a threshold to set the image to black and white only
    binaryThreshold(output_image);

    copy(output_image, copyImage);

    while (erodeImage(output_image, copyImage)) {
        copy(output_image, copyImage);
        cellCount += detectCells(output_image, cellLocations);
    }

    printf("Cells found: %d\n", cellCount);

    copyFull(input_image, finalImage);

    createFinalImage(finalImage, cellLocations);

    end = clock();
    cpuTimeUsed = end - start;
    printf("Time used: %f \n", (cpuTimeUsed * 1000.0 / CLOCKS_PER_SEC));
    //Save image to file
    write_bitmap(finalImage, argv[2]);

    printf("Done!\n");
    return 0;
}

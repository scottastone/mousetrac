/*
mousetrack - A simple program to track mouse cursor position on macOS.
Copyright (C) 2024 Scott Stone

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

To run this program:
1. Ensure you have the necessary permissions to access the mouse location on macOS.
2. Compile the program using a C compiler with the ApplicationServices framework linked. For example:
   gcc -o mousetrack main.c -framework ApplicationServices
3. Run the compiled program from the terminal:
   ./mousetrack
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <ApplicationServices/ApplicationServices.h>

static void parse_arguments(int argc, char *argv[], const char **filename, float *hertz)
{
    if (argc > 1)
    {
        *filename = argv[1]; // Use the first argument as the filename
    }
    if (argc > 2)
    {
        *hertz = atof(argv[2]); // Use the second argument as the hertz rate
    }
}

static inline void sane_sleep_hz(float hertz)
{
    if (hertz <= 0)
    {
        fprintf(stderr, "Error: Hertz must be greater than 0.\n");
        exit(1);
    }
    int milliseconds = (int)(1000.0f / hertz);
    usleep(milliseconds * 1000); // usleep takes microseconds
}

static CGPoint get_cursor_position()
{
    CGEventRef event = CGEventCreate(NULL);
    CGPoint cursor = CGEventGetLocation(event);
    CFRelease(event);
    return cursor;
}

static void add_header_if_empty(FILE *file_pointer)
{
    fseek(file_pointer, 0, SEEK_END);
    long file_size = ftell(file_pointer);
    if (file_size == 0)
    {
        fprintf(file_pointer, "timestamp, x, y\n");
    }
}

int main(int argc, char *argv[])
{
    const char *filename = "mpos.csv";
    float hertz = 100.0f;
    parse_arguments(argc, argv, &filename, &hertz);

    // Open file for appending
    FILE *file_pointer;
    file_pointer = fopen(filename, "a");
    if (file_pointer == NULL)
    {
        perror("Error opening file"); // perror prints a descriptive error
        exit(1);                      // Exit if we can't open the file
    }

    // Write CSV header if file is empty
    add_header_if_empty(file_pointer);

    struct timespec ts;
    for (;;)
    {
        CGPoint cursor = get_cursor_position();

        clock_gettime(CLOCK_MONOTONIC, &ts);
        fprintf(file_pointer, "%ld.%09ld, %.2f, %.2f\n", ts.tv_sec, ts.tv_nsec, cursor.x, cursor.y);
        printf("ts: %ld.%09ld, X: %.2f, Y: %.2f\n", ts.tv_sec, ts.tv_nsec, cursor.x, cursor.y);
        fflush(file_pointer);  // Ensure data is written to file
        sane_sleep_hz(100.0f); // Sleep to limit the frequency of position checks
    }
    return 0;
}